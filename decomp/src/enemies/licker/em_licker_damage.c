/* enemies/licker/em_licker_damage.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define LICKER_GRAVITY_DROP             0x48
#define LICKER_GRAVITY_FALL             0x30
#define LICKER_DROP_FLIP_Y_OFS          0xA8C
#define LICKER_WALL_FALL_Y_OFS          0x4F5
#define LICKER_CEIL_FALL_Y_OFS          0x546
#define LICKER_WALL_PUSH_OFF            0x258
#define LICKER_SPAWN_CLEAR_CEIL         0xBFFF
#define LICKER_SPAWN_CLEAR_VENT         0x0FFF
#define LICKER_ANIM_STEP_FAST           0x0100
#define LICKER_ANIM_STEP_QUARTER        0x0400
#define LICKER_ANIM_STEP_REV            0x00010100
#define LICKER_ANIM_ID_TWITCH           0x0B
#define LICKER_ANIM_ID_VENT_EMERGE      0x0E
#define LICKER_ANIM_ID_DETACH           0x12
#define LICKER_ANIM_ID_LAND             0x13
#define LICKER_ANIM_ID_DIE_FRONT        0x1C
#define LICKER_ANIM_ID_DIE_BACK         0x1D
#define LICKER_ANIM_BLEND_15            0x0F
#define LICKER_ANIM_CMD_GETUP_BACK      0x05000F00
#define LICKER_ANIM_CMD_FLINCH          0x08000300
#define LICKER_ANIM_CMD_KDF             0x09000000
#define LICKER_ANIM_CMD_KDB             0x0A000300
#define LICKER_ANIM_CMD_DROP_FALL       0x13000000
#define LICKER_ANIM_CMD_GLASS_FALL      0x13000F00
#define LICKER_ANIM_CMD_RECOVER         0x16000000
#define LICKER_ANIM_CMD_KDF_GETUP       0x16000300
#define LICKER_ANIM_CMD_WALL_FALL_L     0x17000000
#define LICKER_ANIM_CMD_WALL_FALL_R     0x18000000
#define LICKER_ANIM_CMD_AIR_FALL        0x19000000
#define LICKER_ANIM_CMD_CLIMB_FALL      0x22000000
#define LICKER_RTN_CHASE                0x01050000
#define LICKER_RTN_CEIL_ATTACK          0x010B0000
#define LICKER_RTN_STALK                0x010C0000
#define LICKER_RTN_SEARCH               0x010E0000
#define LICKER_RTN_COMBAT_SELECT        0x010F0000
#define LICKER_RTN_STRAFE               0x01130000
#define LICKER_RTN_RUN_PURSUIT          0x01140000
#define LICKER_STALK_TURN_STEP          0x40
#define LICKER_STALK_CLOSE_DIST         0x9C4U
#define LICKER_STALK_MAX_TICKS          0x100
#define LICKER_VENT_Y_STEP              0x64
#define LICKER_BE_DAMAGE_CLEAR          (BE_FLAG_VISIBLE | BE_FLAG_COLLIDE | BE_FLAG_DAMAGEABLE)
#define LICKER_BE_FALL_CLEAR            (BE_FLAG_COLLIDE | BE_FLAG_DAMAGEABLE)
#define LICKER_FLAG_COMBAT_LOCK         0x0001
#define LICKER_FLAG_AIR                 0x0002
#define LICKER_FLAG_CRAWL               0x0004
#define LICKER_FLAG_SUPER_ARMOR         0x0040
#define LICKER_FLAG_CLIMBING            0x0080
#define LICKER_FLAG_ON_CEILING          0x0200
#define LICKER_FLAG_DAMAGE_CLEAR        0xFD0F
#define LICKER_FLAG_CLEAR_LOCK          0xFFFE
#define LICKER_HIT_DIR_FRONT            0x20
#define LICKER_RECOVER_TURN_NEAR        0x140
#define LICKER_RECOVER_TURN_FAR         0x1E0
#define LICKER_SFX_GLASS_LAND           2
#define LICKER_SFX_HURT                 7
#define LICKER_SFX_DIE                  8
#define LICKER_FLINCH_INIT_SPD          0x64
#define LICKER_FLINCH_DECEL             6
#define LICKER_FLINCH_TURN_STEP         0x80
#define LICKER_WALL_FALL_SPD            0x96
#define LICKER_KDF_SLIDE_SPD            0x32
#define LICKER_KDF_WAIT_MASK            0x11
#define LICKER_KDF_BODY_OFS_X           (-0x2A0)
#define LICKER_KDF_SHADOW_MIN           (-0x31F)
#define LICKER_KDF_SHADOW_DOWN_STEP     0x28
#define LICKER_KDF_SHADOW_REST          (-0x1F4)
#define LICKER_KDF_SHADOW_UP_STEP       0x50
#define LICKER_KDB_INIT_SPD             0x64
#define LICKER_KDB_MID_SPD              0x32
#define LICKER_DIE_FRONT_SHADOW_MIN     (-0x3E7)
#define LICKER_DIE_FRONT_SHADOW_STEP    0x32
#define LICKER_DIE_BACK_SHADOW_MAX      (-0x64)
#define LICKER_DIE_BACK_SHADOW_STEP     0x19
#define LICKER_INVULN_LOCK_BIT          S8_SIGN_BIT
#define LICKER_INVULN_UNLOCK_MASK       BIT_MASK_7
#define LICKER_RAND_NIBBLE_MASK_U       0x0FU
#define LICKER_ANG_WRAP_HALF_PLUS1      0x801
#define LICKER_ANG_NEG_SIGN_EXT         0xF000
#define LICKER_ESP_ID_SHIFT             24
#define LICKER_ESP_SUB_SHIFT            16

typedef enum LickerScriptedDropStep {
    LICKER_DROP_WAIT_TRIGGER = 0,
    LICKER_DROP_DETACH_FALL = 1,
    LICKER_DROP_FLIP_ORIENT = 2,
    LICKER_DROP_FALL_TO_FLOOR = 3,
    LICKER_DROP_LAND_ANIM = 4,
    LICKER_DROP_IDLE_WAIT = 5
} LickerScriptedDropStep;

typedef enum LickerGlassAmbushStep {
    LICKER_GLASS_WAIT_TRIGGER = 0,
    LICKER_GLASS_FALL = 1,
    LICKER_GLASS_LAND_ANIM = 2,
    LICKER_GLASS_IDLE_WAIT = 3
} LickerGlassAmbushStep;

typedef enum LickerScriptedCrawlStep {
    LICKER_CRAWL_WAIT_TRIGGER = 0,
    LICKER_CRAWL_MOVE = 1,
    LICKER_CRAWL_DONE = 2
} LickerScriptedCrawlStep;

typedef enum LickerCeilingStalkStep {
    LICKER_STALK_INIT = 0,
    LICKER_STALK_TRACK = 1
} LickerCeilingStalkStep;

typedef enum LickerVentEmergeStep {
    LICKER_VENT_WAIT_TRIGGER = 0,
    LICKER_VENT_EMERGE_ANIM = 1,
    LICKER_VENT_DONE = 2
} LickerVentEmergeStep;

typedef enum LickerFlinchStep {
    LICKER_FLINCH_INIT = 0,
    LICKER_FLINCH_SLIDE = 1,
    LICKER_FLINCH_DONE = 2
} LickerFlinchStep;

typedef enum LickerWallFallStep {
    LICKER_WALL_FALL_INIT = 0,
    LICKER_WALL_FALL_DETACH_ANIM = 1,
    LICKER_WALL_FALL_FLIP_FLOOR = 2,
    LICKER_WALL_FALL_DESCEND = 3,
    LICKER_WALL_FALL_LAND_ANIM = 4,
    LICKER_WALL_FALL_CHECK_HP = 5,
    LICKER_WALL_FALL_RECOVER_ANIM = 6,
    LICKER_WALL_FALL_DONE = 7
} LickerWallFallStep;

typedef enum LickerKnockdownFrontStep {
    LICKER_KDF_INIT = 0,
    LICKER_KDF_FALL_SLIDE = 1,
    LICKER_KDF_DOWN_WAIT = 2,
    LICKER_KDF_GETUP = 3
} LickerKnockdownFrontStep;

typedef enum LickerKnockdownBackStep {
    LICKER_KDB_INIT = 0,
    LICKER_KDB_FALL_SLIDE = 1,
    LICKER_KDB_CHECK_HP = 2,
    LICKER_KDB_GETUP = 3
} LickerKnockdownBackStep;

typedef enum LickerClimbFallStep {
    LICKER_CLIMB_FALL_INIT = 0,
    LICKER_CLIMB_FALL_DETACH_ANIM = 1,
    LICKER_CLIMB_FALL_PUSH_OFF = 2,
    LICKER_CLIMB_FALL_DESCEND = 3,
    LICKER_CLIMB_FALL_LAND_ANIM = 4,
    LICKER_CLIMB_FALL_CHECK_HP = 5,
    LICKER_CLIMB_FALL_RECOVER_ANIM = 6,
    LICKER_CLIMB_FALL_DONE = 7
} LickerClimbFallStep;

typedef enum LickerSurfaceFace {
    LICKER_FACE_FLOOR = 0,
    LICKER_FACE_CEILING = 1,
    LICKER_FACE_WALL_NEG_X = 2,
    LICKER_FACE_WALL_POS_X = 3,
    LICKER_FACE_WALL_NEG_Z = 4,
    LICKER_FACE_WALL_POS_Z = 5
} LickerSurfaceFace;

typedef enum LickerCeilingFallStep {
    LICKER_CEIL_FALL_INIT = 0,
    LICKER_CEIL_FALL_DESCEND = 1,
    LICKER_CEIL_FALL_LAND_ANIM = 2,
    LICKER_CEIL_FALL_CHECK_HP = 3,
    LICKER_CEIL_FALL_RECOVER_ANIM = 4,
    LICKER_CEIL_FALL_DONE = 5
} LickerCeilingFallStep;

typedef enum LickerDieFrontStep {
    LICKER_DIE_FRONT_INIT = 0,
    LICKER_DIE_FRONT_COLLAPSE = 1,
    LICKER_DIE_FRONT_SETTLE_PREP = 2,
    LICKER_DIE_FRONT_TWITCH_ANIM = 3,
    LICKER_DIE_FRONT_BLOOD_POOL = 4,
    LICKER_DIE_FRONT_DONE = 5
} LickerDieFrontStep;

typedef enum LickerDieBackStep {
    LICKER_DIE_BACK_INIT = 0,
    LICKER_DIE_BACK_COLLAPSE = 1,
    LICKER_DIE_BACK_BLOOD_POOL = 2
} LickerDieBackStep;

typedef enum LickerDieFallStep {
    LICKER_DIE_FALL_DESCEND = 0,
    LICKER_DIE_FALL_SFX = 1,
    LICKER_DIE_FALL_TWITCH = 2
} LickerDieFallStep;

typedef enum LickerDieAirStep {
    LICKER_DIE_AIR_INIT = 0,
    LICKER_DIE_AIR_FALL_ANIM = 1,
    LICKER_DIE_AIR_SETTLE = 2,
    LICKER_DIE_AIR_TWITCH = 3
} LickerDieAirStep;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u32 be_flg;
    union {
        u32 w;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 pad08[0x24];
    s32 pos_y;
    u8 pad30[0x36];
    s16 cdir_y;
    u8 pad68[0x8];
    s32 surface_mtx;
    u8 pad74[0x136];
    u16 spawn_flg;
    u8 pad1AC[0x36];
    s16 spd_y;
    u8 pad1E4[0x4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_cmd;
    u8 pad1EC[0x84];
    s16 script_trigger;
    u8 pad272[0x56];
    u16 licker_flags;
    u8 pad2CA[0x4];
    u8 posture_mode;
} LickerDropActor;
typedef struct {
    u8 pad00[0x66];
    s16 cdir_y;
} LickerPlayerRef;
typedef struct {
    u8 pad[0x18288];
    F5_PTR_CELL(LickerPlayerRef) player_actor;
} LickerDropGameState;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad7[0x1E1];
    u8 anim_cmd;
    s8 anim_frame;
    u8 pad1EA[0x86];
    s16 script_trigger;
    u8 pad272[0x56];
    u16 licker_flags;
} LickerCrawlActor;
typedef struct {
    u32 be_flg;
    u8 routine_0;
    u8 routine_1;
    u8 pad6[6];
    u8 actor_attr;
    u8 padD[0x261];
    u8 damage_type;
    u8 pad26F[0x46];
    s8 alert_state;
    u8 pad2B6[0xE];
    F5_PTR_CELL(void) target_actor;
    u16 licker_flags;
    u8 hit_part;
    u8 last_weapon_id;
} LickerDamageDispatchActor;
typedef struct {
    u8 pad00[0x2C];
    s32 pos_y;
    u8 pad30[0x22E];
    s16 ground_y;
    u8 pad260[0xC];
    u16 hit_dir_flags;
    s8 damage_type;
    u8 pad26F[0x4D];
    s32 wall_attach_flg;
    u8 pad2C0[4];
    F5_PTR_CELL(void) target_actor;
    u16 licker_flags;
    u8 pad2CA;
    u8 last_weapon_id;
} LickerDamageSelectActor;
typedef struct {
    u8 b[8];
} LickerHitFxParam;
typedef struct LickerLightFlinchActor LickerLightFlinchActor;
struct LickerLightFlinchActor {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 cdir_y;
    u8 pad68[0x178];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    s16 spd_pad;
    s32 anim_cmd;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0x78];
    u16 hit_dir_flags;
    u8 pad26E[0x56];
    F5_PTR_CELL(LickerLightFlinchActor) target_actor;
    u16 licker_flags;
    u8 pad2CA;
    u8 last_weapon_id;
};
typedef struct {
    u8 raw[8];
} LickerWallFallHitFxParam;
typedef struct {
    u32 be_flg;
    u8 pad04[0x2];
    u8 routine_2;
    u8 routine_3;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 cdir_y;
    u8 pad68[0x178];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    s16 spd_pad;
    s32 anim_cmd;
    u8 pad1EC[0x6];
    s16 hp;
    s16 phase_timer;
    u8 pad1F6[0x10];
    u8 wall_face_dir;
    u8 wall_move_dir;
    u8 pad208[0x67];
    u8 invuln_flags;
    u8 pad270[0x4C];
    s32 wall_attach_flg;
    u8 pad2C0[0x8];
    u16 licker_flags;
    u8 pad2CA[0x1];
    u8 last_weapon_id;
    u8 pad2CC[0x2];
    s8 posture_mode;
} LickerWallFallActor;
typedef struct {
    s16 vx, vy, vz, pad;
} LickerKnockdownVec;
typedef struct {
    u8 raw[8];
} LickerKnockdownHitFxParam;
typedef struct {
    u8 pad0[0x66];
    s16 cdir_y;
} LickerTargetRef;
typedef struct {
    u8 pad0[0x6];
    u8 routine_2;
    u8 routine_3;
    u8 pad8[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x13C];
    s16 body_ofs_x;
    s16 body_ofs_z;
    u8 pad174[0x6C];
    LickerKnockdownVec vel;
    s32 anim_cmd;
    u8 pad1EC[0x6];
    s16 hp;
    s16 phase_timer;
    u8 pad1F6[0x79];
    u8 invuln_flags;
    u8 pad270[0x54];
    F5_PTR_CELL(LickerTargetRef) target_actor;
    u16 licker_flags;
    u8 pad2CA[0x1];
    u8 last_weapon_id;
    u8 pad2CC[0x2];
    u8 posture_mode;
    u8 pad2CF[0x7];
    s16 shadow_ofs_y;
} LickerKnockdownActor;
typedef struct {
    u32 be_flg;
    u8 routine_0;
    u8 routine_1;
    u8 routine_2;
    u8 routine_3;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x3C];
    s32 surface_mtx;
    u8 pad74[0x16C];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    s32 anim_cmd;
    u8 pad1EC[6];
    s16 hp;
    s16 phase_timer;
    u8 pad1F6[0x68];
    s16 ground_y;
    u8 pad260[0xF];
    u8 invuln_flags;
    u8 pad270[0x4C];
    s32 wall_attach_flg;
    u8 pad2C0[8];
    u16 licker_flags;
    u8 pad2CA;
    u8 last_weapon_id;
    u8 pad2CC[2];
    s8 posture_mode;
} LickerClimbFallActor;
typedef struct {
    u8 pad0[0x1E9];
    u8 anim_frame;
} LickerAnimFrameView;
typedef struct {
    s16 vx, vy, vz, pad;
} LickerHeavyFlinchVec;
typedef struct {
    s32 a, b;
} LickerHeavyFlinchHitFxParam;
typedef struct LickerHeavyFlinchActor LickerHeavyFlinchActor;
struct LickerHeavyFlinchActor {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 cdir_y;
    u8 pad68[0x178];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    u8 pad1E6[2];
    s32 anim_cmd;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0x78];
    u16 hit_dir_flags;
    u8 pad26E[0x56];
    F5_PTR_CELL(LickerHeavyFlinchActor) target_actor;
    u16 licker_flags;
    u8 pad2CA;
    u8 last_weapon_id;
};
typedef struct {
    u32 be_flg;
    u8 pad04[2];
    u8 routine_2;
    u8 routine_3;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1AC];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    u8 pad1E6[2];
    union {
        s32 w;
        struct {
            u8 b0;
            s8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_cmd;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0x7B];
    u8 invuln_flags;
    u8 pad270[0x4C];
    s32 wall_attach_flg;
    u8 pad2C0[8];
    u16 licker_flags;
    u8 pad2CA;
    u8 last_weapon_id;
    u8 pad2CC[2];
    s8 posture_mode;
    u8 pad2CF[0x11];
    s16 ceiling_floor_y;
} LickerCeilingFallActor;
typedef struct {
    s32 param_0;
    s32 param_1;
} LickerCeilingHitFxParam;
typedef struct {
    u8 pad[0x2A];
    s16 pos_x_lo;
    u8 pad2[6];
    s16 pos_z_lo;
    u8 pad3[0x32];
    u16 cdir_y;
} LickerPlayerPosView;
typedef struct {
    u8 pad00[0x28];
    s32 pos_x;
} LickerTargetPos;
typedef struct {
    u32 be_flg;
    union {
        s32 w;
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
    s32 pos_z;
    u8 pad34[0x1B4];
    s8 anim_cmd;
    u8 pad1E9[0x9];
    s16 hp;
    s16 phase_timer;
    u8 pad1F6[0x96];
    u32 dist_to_player;
    u8 pad290[0x8];
    s32 saved_routine;
    u8 pad29C[0x19];
    s8 alert_state;
    u8 pad2B6[0xE];
    F5_PTR_CELL(LickerTargetPos) target_actor;
    u16 licker_flags;
    u8 pad2CA;
    u8 last_weapon_id;
    s8 stalk_timer;
} LickerStalkRecoverActor;
typedef struct {
    u32 be_flg;
    u8 routine_0;
    u8 routine_1;
    u8 routine_2;
    u8 routine_3;
    u8 pad08[0x1E0];
    s8 anim_cmd;
    u8 pad1E9[0x85];
    u8 death_type;
    u8 pad26F[0x48];
    s8 blood_pool_flg;
    u8 pad2B8[0xC];
    F5_PTR_CELL(void) target_actor;
    u16 licker_flags;
    u8 pad2CA;
    u8 last_weapon_id;
    u8 pad2CC[0xA];
    s16 shadow_ofs_y;
} LickerDieActor;
typedef struct {
    u8 pad_head[0x38];
    u8 world_mtx[0x16];
    s16 world_x;
    u8 pad_x[2];
    s16 world_y;
    u8 pad_y[2];
    s16 world_z;
    u8 pad_tail[0x120];
} LickerModelPart;
typedef struct {
    u8 pad_head[0x234];
    F5_PTR_CELL(LickerModelPart) parts;
} LickerEspActor;

extern LickerDropGameState g_game_state;
extern SVECTOR k_licker_ceiling_drop_vec;
typedef s32 (*LickerDamageStateFn)(LickerDamageDispatchActor *, s32, s32);
typedef s32 (*LickerStateFn)(void *, s32, s32);
typedef s32 (*LickerPlAttackStateFn)(void);
extern F5_FPTR_CELL(LickerDamageStateFn) k_licker_damage_state_tbl[];
extern s32 g_licker_active_tongue_id;
extern F5_FPTR_CELL(LickerStateFn) k_licker_ai_state_tbl[];
extern F5_FPTR_CELL(LickerStateFn) k_licker_die_state_tbl[];
extern F5_FPTR_CELL(LickerPlAttackStateFn) k_licker_pl_attack_state_tbl[];
extern s32 k_gte_identity_mtx;

extern void camutil_rotate_vec_y_mtx(s32, void *, SVECTOR *, SVECTOR *);
extern void em_util_turn_surface_to_pos(void *, void *, s16);
extern s32 em_util_approach_s32(s32 *, s32, s16);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_apply_local_vel_xz(LickerKnockdownActor *, s32);
extern void actor_extract_anim_root_delta(LickerKnockdownActor *, void *, void *, s32);
extern u32 sca_get_dominant_face(void *);
extern void actor_set_defeated_flag(void *);
extern void licker_disable_part_hitboxes(void *);
extern s32 esp_spawn_basic(u32, s16, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
void licker_select_damage_reaction(LickerDamageSelectActor *actor);

extern u8 g_player_actor[];
extern u8 k_licker_hit_fx_param_tbl[];
extern s32 actor_atan2_xz(s32, s32, s32, s32);
extern s32 actor_rand_u8(void);
extern s32 actor_same_facing_hemi(void *, void *);
extern void actor_turn_toward_yaw(void *, s16, s32);
extern void camutil_rotate_vec_y(s16, void *, void *);
extern void em_util_reset_local_rot_mtx(void *);
extern s32 em_util_step_anim_move_surface(void *, s32, s32, s32);
extern s32 em_util_step_anim_sec_move_xz(void *, s32, s32, s32);
extern s32 em_util_step_anim_secondary(void *, s32, s32, s32);
extern void licker_set_floor_hitboxes(void *);
extern s32 licker_spawn_damage_fx(void *, void *, s32);
extern s32 skelanim_step_mtx_keyframe(void *, void *, void *, s32);
extern void sndmgr_queue_actor_sfx(s32, void *);

void licker_state_scripted_drop(LickerDropActor *actor, s32 anim_bank, s32 anim_data) {

    SVECTOR vec;

    switch (actor->routine.b.r2) {
    case LICKER_DROP_WAIT_TRIGGER:
        actor->anim_cmd.b.b1 = 0;
        em_util_step_anim_sec_move_xz(actor, 3, 0, 0);
        if (actor->script_trigger != 0) {
            actor->script_trigger = 0;
            actor->spd_y = 0;
            actor->spawn_flg &= LICKER_SPAWN_CLEAR_CEIL;
            actor->routine.b.r2++;
        }
        break;
    case LICKER_DROP_DETACH_FALL:
        actor->spd_y += LICKER_GRAVITY_DROP;
        actor->pos_y += actor->spd_y;
        actor->routine.b.r2 += em_util_step_anim_secondary(actor, LICKER_ANIM_ID_DETACH, 0, 0);
        break;
    case LICKER_DROP_FLIP_ORIENT:
        vec = k_licker_ceiling_drop_vec;
        actor->pos_y += LICKER_DROP_FLIP_Y_OFS;
        camutil_rotate_vec_y_mtx(actor->cdir_y, F5_PTR(void, actor->surface_mtx), &vec, &vec);
        F5_PTR_GET(g_game_state.player_actor, LickerPlayerRef)->cdir_y = (actor_atan2_xz(0, 0, vec.vx, vec.vz) + ANGLE_22_5) & ANGLE_270;
        em_util_reset_local_rot_mtx(actor);
        actor->anim_cmd.w = LICKER_ANIM_CMD_DROP_FALL;
        actor->routine.b.r2++;
    case LICKER_DROP_FALL_TO_FLOOR:
        actor->anim_cmd.b.b1 = 0;
        actor->spd_y += LICKER_GRAVITY_DROP;
        actor->pos_y += actor->spd_y;
        skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), LICKER_ANIM_STEP_FAST);
        if (actor->pos_y + actor->spd_y + LICKER_GRAVITY_DROP >= 0) {
            actor->posture_mode = 3;
            licker_set_floor_hitboxes(actor);
            actor->anim_cmd.b.b0 = 0;
            actor->be_flg &= ~BE_FLAG_DAMAGEABLE;
            actor->routine.b.r2++;
        }
        break;
    case LICKER_DROP_LAND_ANIM:
        actor->pos_y = 0;
        actor->routine.b.r2 += em_util_step_anim_secondary(actor, LICKER_ANIM_ID_LAND, 0, 0);
        break;
    case LICKER_DROP_IDLE_WAIT:
        em_util_step_anim_sec_move_xz(actor, 3, 3, 0);
        actor->posture_mode = 4;
        actor->licker_flags |= LICKER_FLAG_AIR;
        if (actor->script_trigger != 0) {
            actor->routine.w = LICKER_RTN_SEARCH;
        }
        break;
    }
}

void licker_state_glass_ambush(LickerDropActor *actor, s32 anim_bank, s32 anim_data) {
    u16 next_spd_y;
    u8 step;

    step = actor->routine.b.r2;
    switch (step) {                              
    case LICKER_GLASS_WAIT_TRIGGER:
        actor->anim_cmd.b.b1 = 0;
        em_util_step_anim_sec_move_xz(actor, 3, 0, 0);
        if (actor->script_trigger != 0) {
            actor->anim_cmd.w = LICKER_ANIM_CMD_GLASS_FALL;
            actor->script_trigger = 0;
            actor->spd_y = 0;
            actor->spawn_flg &= LICKER_SPAWN_CLEAR_CEIL;
            actor->routine.b.r2++;
            return;
        }
        return;
    case LICKER_GLASS_FALL:
        actor->anim_cmd.b.b1 = 0;
        next_spd_y = actor->spd_y + LICKER_GRAVITY_DROP;
        actor->spd_y = next_spd_y;
        actor->pos_y += (s16) next_spd_y;
        skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), LICKER_ANIM_STEP_FAST);
        if ((actor->pos_y + actor->spd_y + LICKER_GRAVITY_DROP) >= 0) {
            actor->posture_mode = 3;
            sndmgr_queue_actor_sfx(LICKER_SFX_GLASS_LAND, actor);
            licker_set_floor_hitboxes(actor);
            actor->anim_cmd.b.b0 = 0;
            actor->be_flg &= ~BE_FLAG_DAMAGEABLE;
            actor->routine.b.r2++;
            return;
        }
        break;
    case LICKER_GLASS_LAND_ANIM:
        actor->pos_y = 0;
        actor->routine.b.r2 += em_util_step_anim_secondary(actor, LICKER_ANIM_ID_LAND, 0, 0);
        return;
    case LICKER_GLASS_IDLE_WAIT:
        em_util_step_anim_sec_move_xz(actor, 3, 3, 0);
        actor->posture_mode = 4;
        actor->licker_flags |= LICKER_FLAG_AIR;
        if (actor->script_trigger != 0) {
            actor->routine.w = LICKER_RTN_SEARCH;
        }
        break;
    }
}

void licker_state_scripted_crawl(LickerCrawlActor *actor) {
    switch (actor->routine_2) {
    case LICKER_CRAWL_WAIT_TRIGGER:
        actor->anim_frame = 0;
        actor->licker_flags |= LICKER_FLAG_CRAWL;
        em_util_step_anim_secondary(actor, 0, 0, 0);
        if (actor->script_trigger != 0) {
            actor->script_trigger = 0;
            actor->anim_cmd = INVALID_IDX_U8;
            actor->routine_2++;
        }
        break;
    case LICKER_CRAWL_MOVE:
        em_util_step_anim_move_surface(actor, 0, 0, 0);
        if (actor->script_trigger != 0) {
            actor->routine_2++;
        }
        break;
    case LICKER_CRAWL_DONE:
        break;
    }
}

void licker_state_ceiling_stalk(LickerStalkRecoverActor *actor) {
    u8 step;

    step = actor->routine.b.r2;
    switch (step) {                              
    case LICKER_STALK_INIT:
        actor->anim_cmd = 1;
        actor->phase_timer = 0;
        actor->stalk_timer = 0;
        actor->routine.b.r2++;
        
    case LICKER_STALK_TRACK:
        actor->phase_timer++;
        em_util_turn_surface_to_pos(actor, &F5_PTR_GET(actor->target_actor, LickerTargetPos)->pos_x, LICKER_STALK_TURN_STEP);
        em_util_step_anim_move_surface(actor, 0, LICKER_ANIM_BLEND_15, 0);
        if ((actor->dist_to_player < LICKER_STALK_CLOSE_DIST) || (actor->phase_timer >= LICKER_STALK_MAX_TICKS)) {
            actor->alert_state = 2;
            actor->routine.w = LICKER_RTN_CEIL_ATTACK;
        }
        return;
    }
}

void licker_state_vent_emerge(LickerDropActor *actor) {
    switch (actor->routine.b.r2) {
    case LICKER_VENT_WAIT_TRIGGER:
        actor->be_flg |= BE_FLAG_DAMAGEABLE;
        em_util_step_anim_secondary(actor, LICKER_ANIM_ID_VENT_EMERGE, 0, 0);
        actor->anim_cmd.b.b0 = 0;
        actor->anim_cmd.b.b1 = 0;
        if (actor->script_trigger != 0) {
            actor->routine.b.r2 += 1;
        }
        break;
    case LICKER_VENT_EMERGE_ANIM:
        if (actor->anim_cmd.b.b1 >= 5) {
            em_util_approach_s32(&actor->pos_y, 0, LICKER_VENT_Y_STEP);
        }
        if (em_util_step_anim_move_surface(actor, LICKER_ANIM_ID_VENT_EMERGE, 0, 0) != 0) {
            actor->routine.w = LICKER_RTN_CHASE;
            actor->be_flg &= ~BE_FLAG_DAMAGEABLE;
            actor->spawn_flg &= LICKER_SPAWN_CLEAR_VENT;
        }
        break;
    case LICKER_VENT_DONE:
        break;
    }
}

void licker_damage_dispatch(LickerDamageDispatchActor *actor, s32 anim_bank, s32 anim_data) {
    if (actor->routine_1 != INVALID_IDX_U8) {
        if (((u32)anim_bank << 1) & 1U) {
            actor->routine_1 = 0;
        }
        actor->last_weapon_id = actor->routine_1;
        F5_PTR_SET(actor->target_actor, void, (s32 *)g_player_actor);
        if (g_licker_active_tongue_id == actor->actor_attr) {
            g_licker_active_tongue_id = 0;
        }
        actor->alert_state = 2;
        actor->routine_1 = INVALID_IDX_U8;
        licker_select_damage_reaction((LickerDamageSelectActor *)actor);
        if (actor->damage_type != 0) {
            actor->be_flg &= ~LICKER_BE_DAMAGE_CLEAR;
            actor->licker_flags &= LICKER_FLAG_DAMAGE_CLEAR;
        }
    }
    F5_FPTR_GET(k_licker_damage_state_tbl[actor->damage_type], LickerDamageStateFn)(actor, anim_bank, anim_data);
}

void licker_select_damage_reaction(LickerDamageSelectActor *actor) {
    s32 dir;

    if (actor->licker_flags & LICKER_FLAG_SUPER_ARMOR) {
        actor->damage_type = 0;
        return;
    }
    if (actor->licker_flags & LICKER_FLAG_ON_CEILING) {
        actor->damage_type = 7;
        return;
    }
    if (actor->wall_attach_flg != 0 || actor->pos_y < actor->ground_y) {
        if (actor->licker_flags & LICKER_FLAG_CLIMBING) {
            actor->damage_type = 5;
        } else {
            actor->damage_type = 2;
        }
        return;
    }
    dir = actor_same_facing_hemi(actor, F5_PTR_GET(actor->target_actor, void)) & BYTE_MASK;
    switch (actor->last_weapon_id) {
    case WPN_MAGNUM:
    case WPN_MAGNUM_CUSTOM:
    case WPN_SHOTGUN:
    case WPN_SHOTGUN_CUSTOM:
    case WPN_GRENADE_EXPL:
        if ((actor_rand_u8() & LICKER_RAND_NIBBLE_MASK_U) < 5U) {
            actor->damage_type = 1;
        } else if (dir != 0) {
            actor->damage_type = 4;
        } else {
            actor->damage_type = 3;
        }
        break;
    case WPN_GRENADE_FLAME:
        if (dir != 0) {
            actor->hit_dir_flags |= LICKER_HIT_DIR_FRONT;
        } else {
            actor->hit_dir_flags &= ~LICKER_HIT_DIR_FRONT;
        }
        actor->damage_type = 6;
        break;
    case WPN_GRENADE_ACID:
        if ((actor_rand_u8() & LICKER_RAND_NIBBLE_MASK_U) < 5U) {
            actor->damage_type = 1;
        } else if (dir != 0) {
            actor->damage_type = 4;
        } else {
            actor->damage_type = 3;
        }
        break;
    case WPN_HANDGUN_CUSTOM:
    case WPN_BOWGUN:
    case WPN_SPARK_SHOT:
    case WPN_SMG:
        actor->damage_type = 1;
        break;
    case WPN_ROCKET_LAUNCHER:
        if (dir != 0) {
            actor->hit_dir_flags |= LICKER_HIT_DIR_FRONT;
        } else {
            actor->hit_dir_flags &= ~LICKER_HIT_DIR_FRONT;
        }
        actor->damage_type = 6;
        break;
    case WPN_KNIFE:
    case WPN_HANDGUN_LEON:
    case WPN_HANDGUN_CLAIRE:
    case WPN_COLT_SAA:
    case WPN_FLAMETHROWER:
    case WPN_GATLING_GUN:
    case WPN_BERETTA:
        actor->damage_type = 0;
        break;
    }
}

void licker_damage_recover_select(LickerStalkRecoverActor *actor) {
    if (actor->dist_to_player < LICKER_STALK_CLOSE_DIST) {
        if (actor_calc_turn_step_xz(F5_PTR_GET(actor->target_actor, LickerTargetPos), actor->pos_x, actor->pos_z, LICKER_RECOVER_TURN_NEAR) == 0) {
            actor->routine.w = LICKER_RTN_STRAFE;
            actor->licker_flags |= LICKER_FLAG_COMBAT_LOCK;
        } else if (actor_rand_u8() & 1) {
            actor->routine.w = LICKER_RTN_STALK;
        } else {
            actor->routine.w = LICKER_RTN_COMBAT_SELECT;
        }
    } else {
        if (actor_calc_turn_step_xz(F5_PTR_GET(actor->target_actor, LickerTargetPos), actor->pos_x, actor->pos_z, LICKER_RECOVER_TURN_FAR) == 0) {
            actor->routine.w = LICKER_RTN_RUN_PURSUIT;
        } else {
            actor->routine.w = LICKER_RTN_STALK;
        }
    }
}

void licker_damage_super_armor(LickerStalkRecoverActor *actor, s32 anim_bank, s32 anim_data) {
    if (actor->hp >= 0) {
        actor->routine.w = actor->saved_routine;
        sndmgr_queue_actor_sfx(LICKER_SFX_HURT, actor);
        licker_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 0);
        if (actor->routine.b.r1 != INVALID_IDX_U8) {
            actor->licker_flags |= LICKER_FLAG_COMBAT_LOCK;
            F5_FPTR_GET(k_licker_ai_state_tbl[actor->routine.b.r1], LickerStateFn)(actor, anim_bank, anim_data);
            actor->licker_flags &= LICKER_FLAG_CLEAR_LOCK;
        }
    } else {
        actor->routine.w = RE2_RTN_DEAD_0;
    }
}

void licker_damage_flinch_light(LickerLightFlinchActor *actor, s32 anim_bank, s32 anim_data) {
    SVECTOR sv;

    if (actor->hit_dir_flags & LICKER_HIT_DIR_FRONT) {
        switch (actor->routine.b.b3) {
        case LICKER_FLINCH_INIT:
            sndmgr_queue_actor_sfx(LICKER_SFX_HURT, actor);
            licker_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 1);
            actor->spd_x = LICKER_FLINCH_INIT_SPD;
            actor->spd_z = 0;
            actor->spd_y = 0;
            actor_turn_toward_yaw(actor, F5_PTR_GET(actor->target_actor, LickerLightFlinchActor)->cdir_y, LICKER_FLINCH_TURN_STEP);
            actor->anim_cmd = LICKER_ANIM_CMD_FLINCH;
            actor->routine.b.b3 = 1;
            actor->licker_flags &= ~LICKER_FLAG_AIR;
        case LICKER_FLINCH_SLIDE:
            if (actor->spd_x > 0) {
                actor->spd_x -= LICKER_FLINCH_DECEL;
            }
            camutil_rotate_vec_y(F5_PTR_GET(actor->target_actor, LickerLightFlinchActor)->cdir_y, &actor->spd_x, &sv);
            actor->pos_x += sv.vx;
            actor->pos_z += sv.vz;
            actor->routine.b.b3 += skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), LICKER_ANIM_STEP_QUARTER);
            break;
        case LICKER_FLINCH_DONE:
            if (actor->hp >= 0) {
                licker_damage_recover_select((LickerStalkRecoverActor *)actor);
            } else {
                actor->routine.w = RE2_RTN_DEAD_0;
            }
            break;
        }
    } else {
        switch (actor->routine.b.b3) {
        case LICKER_FLINCH_INIT:
            sndmgr_queue_actor_sfx(LICKER_SFX_HURT, actor);
            licker_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 0);
            actor->spd_x = LICKER_FLINCH_INIT_SPD;
            actor->spd_z = 0;
            actor->spd_y = 0;
            actor_turn_toward_yaw(actor, (s16)(F5_PTR_GET(actor->target_actor, LickerLightFlinchActor)->cdir_y + ANGLE_180), LICKER_FLINCH_TURN_STEP);
            actor->anim_cmd = LICKER_ANIM_CMD_FLINCH;
            actor->routine.b.b3 = 1;
            actor->licker_flags &= ~LICKER_FLAG_AIR;
        case LICKER_FLINCH_SLIDE:
            if (actor->spd_x > 0) {
                actor->spd_x -= LICKER_FLINCH_DECEL;
            }
            camutil_rotate_vec_y(F5_PTR_GET(actor->target_actor, LickerLightFlinchActor)->cdir_y, &actor->spd_x, &sv);
            actor->pos_x += sv.vx;
            actor->pos_z += sv.vz;
            actor->routine.b.b3 += skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), LICKER_ANIM_STEP_QUARTER);
            break;
        case LICKER_FLINCH_DONE:
            if (actor->hp >= 0) {
                licker_damage_recover_select((LickerStalkRecoverActor *)actor);
            } else {
                actor->routine.w = RE2_RTN_DEAD_0;
            }
            break;
        }
    }
}

void licker_damage_fall_from_wall(LickerWallFallActor *actor, s32 anim_bank, s32 anim_data) {
    s32 pad[2];
    u8 dir;

    switch (actor->routine_3) {
    case LICKER_WALL_FALL_INIT:
        actor->invuln_flags |= LICKER_INVULN_LOCK_BIT;
        sndmgr_queue_actor_sfx(LICKER_SFX_HURT, actor);
        licker_spawn_damage_fx(actor, &((LickerWallFallHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 0);
        actor->spd_z = 0;
        actor->spd_x = 0;
        actor->spd_y = 0;
        switch (actor->wall_move_dir) {
        case DIR_EAST:
            actor->spd_x = LICKER_WALL_FALL_SPD;
            break;
        case DIR_SOUTH:
            actor->spd_z = -LICKER_WALL_FALL_SPD;
            break;
        case DIR_WEST:
            actor->spd_x = -LICKER_WALL_FALL_SPD;
            break;
        case DIR_NORTH:
            actor->spd_z = LICKER_WALL_FALL_SPD;
            break;
        }
        dir = 4;
        if (actor->wall_face_dir != 0) {
            dir = actor->wall_face_dir;
        }
        if ((s32)actor->wall_move_dir - (s32)dir < 0) {
            actor->anim_cmd = LICKER_ANIM_CMD_WALL_FALL_L;
        } else {
            actor->anim_cmd = LICKER_ANIM_CMD_WALL_FALL_R;
        }
        actor->routine_3 = 1;
        actor->phase_timer = 4;
        actor->licker_flags |= LICKER_FLAG_AIR;
        goto do_anim;
    case LICKER_WALL_FALL_FLIP_FLOOR:
        actor->pos_y += LICKER_WALL_FALL_Y_OFS;
        actor->cdir_y = (actor->wall_face_dir << 10) - ANGLE_180;
        em_util_reset_local_rot_mtx(actor);
        actor->routine_3++;
    case LICKER_WALL_FALL_DESCEND:
        actor->anim_cmd = LICKER_ANIM_CMD_AIR_FALL;
        skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), LICKER_ANIM_STEP_QUARTER);
        if (actor->pos_y >= 0) {
            actor->wall_attach_flg = 0;
            licker_set_floor_hitboxes(actor);
            actor->anim_cmd = LICKER_ANIM_CMD_AIR_FALL;
            actor->be_flg &= ~BE_FLAG_DAMAGEABLE;
            actor->routine_3++;
            goto do_anim;
        }
        break;
    case LICKER_WALL_FALL_CHECK_HP:
        if (actor->hp < 0) {
            actor->posture_mode = 3;
            actor->invuln_flags &= ~LICKER_INVULN_LOCK_BIT;
            actor->be_flg &= ~LICKER_BE_FALL_CLEAR;
            actor->routine_2++;
        } else {
            actor->anim_cmd = LICKER_ANIM_CMD_RECOVER;
            actor->routine_3++;
            goto do_anim;
        }
        break;
    case LICKER_WALL_FALL_DETACH_ANIM:
    case LICKER_WALL_FALL_LAND_ANIM:
    case LICKER_WALL_FALL_RECOVER_ANIM:
    do_anim:
        actor->routine_3 += skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), FX_ONE);
        break;
    case LICKER_WALL_FALL_DONE:
        actor->posture_mode = 3;
        actor->invuln_flags &= ~LICKER_INVULN_LOCK_BIT;
        actor->be_flg &= ~LICKER_BE_FALL_CLEAR;
        licker_damage_recover_select((LickerStalkRecoverActor *)actor);
        break;
    }
    if (actor->pos_y + actor->spd_y + LICKER_GRAVITY_DROP < 0) {
        actor->spd_y += LICKER_GRAVITY_FALL;
        actor->pos_y += actor->spd_y;
        actor->pos_x += actor->spd_x;
        actor->pos_z += actor->spd_z;
    } else {
        actor->pos_y = 0;
    }
}

void licker_damage_knockdown_front(LickerKnockdownActor *actor, s32 anim_bank, s32 anim_data) {
    s32 pad[8];
    switch (actor->routine_3) {
    case LICKER_KDF_INIT:
        actor->invuln_flags |= LICKER_INVULN_LOCK_BIT;
        sndmgr_queue_actor_sfx(LICKER_SFX_HURT, actor);
        licker_spawn_damage_fx(actor, &((LickerKnockdownHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 0);
        actor->vel.vx = LICKER_KDF_SLIDE_SPD;
        actor->vel.vz = 0;
        actor->vel.vy = 0;
        camutil_rotate_vec_y(F5_PTR_GET(actor->target_actor, LickerTargetRef)->cdir_y, &actor->vel, &actor->vel);
        actor_turn_toward_yaw(actor, F5_PTR_GET(actor->target_actor, LickerTargetRef)->cdir_y + ANGLE_180, LICKER_FLINCH_TURN_STEP);
        actor->phase_timer = actor_rand_u8() & LICKER_KDF_WAIT_MASK;
        actor->body_ofs_x = LICKER_KDF_BODY_OFS_X;
        actor->body_ofs_z = 0;
        actor->anim_cmd = LICKER_ANIM_CMD_KDF;
        actor->routine_3 = 1;
        actor->licker_flags |= LICKER_FLAG_AIR;
    case LICKER_KDF_FALL_SLIDE:
        actor->routine_3 += skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), FX_ONE);
        if (actor->shadow_ofs_y >= LICKER_KDF_SHADOW_MIN) {
            actor->shadow_ofs_y -= LICKER_KDF_SHADOW_DOWN_STEP;
        }
        actor->posture_mode = 3;
        actor->pos_x += actor->vel.vx;
        actor->pos_z += actor->vel.vz;
        break;
    case LICKER_KDF_DOWN_WAIT:
        if (actor->hp < 0) {
            actor->routine_3 = 0;
            actor->routine_2++;
            return;
        }
        if (--actor->phase_timer <= 0) {
            actor->anim_cmd = LICKER_ANIM_CMD_KDF_GETUP;
            actor->phase_timer = 0;
            actor->routine_3 = 3;
        }
        break;
    case LICKER_KDF_GETUP:
        actor->phase_timer++;
        if (actor->shadow_ofs_y < LICKER_KDF_SHADOW_REST) {
            actor->shadow_ofs_y += LICKER_KDF_SHADOW_UP_STEP;
        }
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), 0);
        if (skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), LICKER_ANIM_STEP_QUARTER) != 0) {
            actor->shadow_ofs_y = LICKER_KDF_SHADOW_REST;
            actor->posture_mode = 3;
            actor->invuln_flags &= ~LICKER_INVULN_LOCK_BIT;
            licker_damage_recover_select((LickerStalkRecoverActor *)actor);
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
}

void licker_damage_knockdown_back(LickerKnockdownActor *actor, s32 anim_bank, s32 anim_data) {
    u8 step;
    LickerKnockdownVec *vel_ptr;
    LickerKnockdownVec *slide_vel_ptr;

    step = actor->routine_3;
    switch (step) {
    case LICKER_KDB_INIT:
        actor->invuln_flags |= LICKER_INVULN_LOCK_BIT;
        sndmgr_queue_actor_sfx(LICKER_SFX_HURT, actor);
        licker_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 1);
        vel_ptr = &actor->vel;
        actor->vel.vx = LICKER_KDB_INIT_SPD;
        actor->vel.vz = 0;
        actor->vel.vy = 0;
        camutil_rotate_vec_y(F5_PTR_GET(actor->target_actor, LickerTargetRef)->cdir_y, vel_ptr, vel_ptr);
        actor_turn_toward_yaw(actor, F5_PTR_GET(actor->target_actor, LickerTargetRef)->cdir_y, LICKER_FLINCH_TURN_STEP);
        actor->phase_timer = 0;
        actor->anim_cmd = LICKER_ANIM_CMD_KDB;
        actor->routine_3 = 1U;
        actor->licker_flags |= LICKER_FLAG_AIR;
    case LICKER_KDB_FALL_SLIDE:
        actor->routine_3 += skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), LICKER_ANIM_STEP_QUARTER);
        actor->phase_timer += 1;
        if (actor->phase_timer == 4) {
            slide_vel_ptr = &actor->vel;
            actor->vel.vx = LICKER_KDB_MID_SPD;
            actor->vel.vz = 0;
            actor->vel.vy = 0;
            camutil_rotate_vec_y(F5_PTR_GET(actor->target_actor, LickerTargetRef)->cdir_y, slide_vel_ptr, slide_vel_ptr);
        }
        actor->pos_x += actor->vel.vx;
        actor->pos_z += actor->vel.vz;
        return;
    case LICKER_KDB_CHECK_HP:
        if (actor->hp < 0) {
            actor->routine_3 = 0U;
            actor->routine_2++;
            return;
        }
        actor->anim_cmd = LICKER_ANIM_CMD_GETUP_BACK;
        actor->routine_3 = 3U;
        actor->licker_flags |= LICKER_FLAG_AIR;
    case LICKER_KDB_GETUP:
        if (skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), LICKER_ANIM_STEP_REV) != 0) {
            actor->posture_mode = 3;
            actor->invuln_flags &= LICKER_INVULN_UNLOCK_MASK;
            licker_damage_recover_select((LickerStalkRecoverActor *)actor);
        }
        return;
    }
}

void licker_damage_fall_climb(LickerClimbFallActor *actor, s32 anim_bank, s32 anim_data) {
    s32 pad[2];
    s32 y;

    switch (actor->routine_3) {
    case LICKER_CLIMB_FALL_INIT:
        actor->invuln_flags |= LICKER_INVULN_LOCK_BIT;
        sndmgr_queue_actor_sfx(LICKER_SFX_HURT, actor);
        licker_spawn_damage_fx(actor, ((s32 (*)[2])k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 0);
        actor->anim_cmd = LICKER_ANIM_CMD_CLIMB_FALL;
        actor->routine_3 = 1;
        actor->spd_z = 0;
        actor->spd_x = 0;
        actor->spd_y = 0;
        actor->phase_timer = 4;
        actor->licker_flags |= LICKER_FLAG_AIR;
    case LICKER_CLIMB_FALL_DETACH_ANIM:
        actor->routine_3 += skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), FX_ONE);
        if (((LickerAnimFrameView *)actor)->anim_frame < 6) {
            actor->spd_y = 0;
        }
        break;
    case LICKER_CLIMB_FALL_PUSH_OFF:
        actor->pos_y += LICKER_WALL_FALL_Y_OFS;
        switch (sca_get_dominant_face(F5_PTR(void, actor->surface_mtx))) {
        case LICKER_FACE_FLOOR:
        case LICKER_FACE_CEILING:
            break;
        case LICKER_FACE_WALL_NEG_X:
            actor->pos_x -= LICKER_WALL_PUSH_OFF;
            break;
        case LICKER_FACE_WALL_POS_X:
            actor->pos_x += LICKER_WALL_PUSH_OFF;
            break;
        case LICKER_FACE_WALL_NEG_Z:
            actor->pos_z -= LICKER_WALL_PUSH_OFF;
            break;
        case LICKER_FACE_WALL_POS_Z:
            actor->pos_z += LICKER_WALL_PUSH_OFF;
            break;
        }
        em_util_reset_local_rot_mtx(actor);
        actor->routine_3++;
    case LICKER_CLIMB_FALL_DESCEND:
        actor->anim_cmd = LICKER_ANIM_CMD_AIR_FALL;
        skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), LICKER_ANIM_STEP_QUARTER);
        if (actor->pos_y >= 0) {
            actor->wall_attach_flg = 0;
            licker_set_floor_hitboxes(actor);
            actor->anim_cmd = LICKER_ANIM_CMD_AIR_FALL;
            actor->be_flg &= ~BE_FLAG_DAMAGEABLE;
            actor->routine_3++;
            goto do_anim;
        }
        break;
    case LICKER_CLIMB_FALL_CHECK_HP:
        if (actor->hp < 0) {
            actor->posture_mode = 3;
            actor->invuln_flags &= LICKER_INVULN_UNLOCK_MASK;
            actor->be_flg &= ~LICKER_BE_FALL_CLEAR;
            actor->routine_2++;
            break;
        } else {
            actor->anim_cmd = LICKER_ANIM_CMD_RECOVER;
            actor->routine_3++;
        }
    case LICKER_CLIMB_FALL_LAND_ANIM:
    case LICKER_CLIMB_FALL_RECOVER_ANIM:
    do_anim:
        actor->routine_3 += skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), FX_ONE);
        break;
    case LICKER_CLIMB_FALL_DONE:
        actor->posture_mode = 3;
        actor->invuln_flags &= LICKER_INVULN_UNLOCK_MASK;
        actor->be_flg &= ~LICKER_BE_FALL_CLEAR;
        licker_damage_recover_select((LickerStalkRecoverActor *)actor);
        break;
    }
    y = actor->pos_y + actor->spd_y;
    if (y + LICKER_GRAVITY_DROP < 0) {
        actor->pos_y = y;
        actor->pos_x += actor->spd_x;
        actor->pos_z += actor->spd_z;
        actor->spd_y += LICKER_GRAVITY_FALL;
    } else {
        actor->pos_y = actor->ground_y;
    }
}

void licker_damage_flinch_heavy(LickerHeavyFlinchActor *actor, s32 anim_bank, s32 anim_data) {
    LickerHeavyFlinchVec sv;

    if (actor->hit_dir_flags & LICKER_HIT_DIR_FRONT) {
        switch (actor->routine.b.b3) {
        case LICKER_FLINCH_INIT:
            sndmgr_queue_actor_sfx(LICKER_SFX_HURT, actor);
            licker_spawn_damage_fx(actor, &((LickerHeavyFlinchHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 1);
            actor->spd_x = LICKER_FLINCH_INIT_SPD;
            actor->spd_z = 0;
            actor->spd_y = 0;
            actor_turn_toward_yaw(actor, F5_PTR_GET(actor->target_actor, LickerHeavyFlinchActor)->cdir_y, LICKER_FLINCH_TURN_STEP);
            actor->anim_cmd = LICKER_ANIM_CMD_FLINCH;
            actor->routine.b.b3 = 1;
            actor->licker_flags &= ~LICKER_FLAG_AIR;
        case LICKER_FLINCH_SLIDE:
            if (actor->spd_x > 0) {
                actor->spd_x -= LICKER_FLINCH_DECEL;
            }
            camutil_rotate_vec_y(F5_PTR_GET(actor->target_actor, LickerHeavyFlinchActor)->cdir_y, &actor->spd_x, &sv);
            actor->pos_x += sv.vx;
            actor->pos_z += sv.vz;
            actor->routine.b.b3 += skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), LICKER_ANIM_STEP_QUARTER);
            break;
        case LICKER_FLINCH_DONE:
            if (actor->hp >= 0) {
                licker_damage_recover_select((LickerStalkRecoverActor *)actor);
            } else {
                actor->routine.w = RE2_RTN_DEAD_0;
            }
            break;
        }
    } else {
        switch (actor->routine.b.b3) {
        case LICKER_FLINCH_INIT:
            sndmgr_queue_actor_sfx(LICKER_SFX_HURT, actor);
            licker_spawn_damage_fx(actor, &((LickerHeavyFlinchHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 0);
            actor->spd_x = LICKER_FLINCH_INIT_SPD;
            actor->spd_z = 0;
            actor->spd_y = 0;
            actor_turn_toward_yaw(actor, (s16)(F5_PTR_GET(actor->target_actor, LickerHeavyFlinchActor)->cdir_y + ANGLE_180), LICKER_FLINCH_TURN_STEP);
            actor->anim_cmd = LICKER_ANIM_CMD_FLINCH;
            actor->routine.b.b3 = 1;
            actor->licker_flags &= ~LICKER_FLAG_AIR;
        case LICKER_FLINCH_SLIDE:
            if (actor->spd_x > 0) {
                actor->spd_x -= LICKER_FLINCH_DECEL;
            }
            camutil_rotate_vec_y(F5_PTR_GET(actor->target_actor, LickerHeavyFlinchActor)->cdir_y, &actor->spd_x, &sv);
            actor->pos_x += sv.vx;
            actor->pos_z += sv.vz;
            actor->routine.b.b3 += skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), LICKER_ANIM_STEP_QUARTER);
            break;
        case LICKER_FLINCH_DONE:
            if (actor->hp >= 0) {
                licker_damage_recover_select((LickerStalkRecoverActor *)actor);
            } else {
                actor->routine.w = RE2_RTN_DEAD_0;
            }
            break;
        }
    }
}

void licker_damage_fall_ceiling(LickerCeilingFallActor *actor, s32 anim_bank, s32 anim_data) {
    s32 pad[2];

    switch (actor->routine_3) {
    case LICKER_CEIL_FALL_INIT:
        actor->invuln_flags |= LICKER_INVULN_LOCK_BIT;
        sndmgr_queue_actor_sfx(LICKER_SFX_HURT, actor);
        licker_spawn_damage_fx(actor, &((LickerCeilingHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 0);
        actor->spd_z = 0;
        actor->spd_x = 0;
        actor->spd_y = 0;
        actor->licker_flags |= LICKER_FLAG_AIR;
        actor->anim_cmd.w = LICKER_ANIM_CMD_AIR_FALL;
        actor->pos_y += LICKER_CEIL_FALL_Y_OFS;
        actor->routine_3++;
    case LICKER_CEIL_FALL_DESCEND:
        skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), FX_ONE);
        actor->anim_cmd.b.b1 = 0;
        if (actor->pos_y < actor->ceiling_floor_y) {
            break;
        }
        actor->wall_attach_flg = 0;
        licker_set_floor_hitboxes(actor);
        actor->anim_cmd.w = LICKER_ANIM_CMD_AIR_FALL;
        actor->be_flg &= ~BE_FLAG_DAMAGEABLE;
        actor->routine_3++;
    case LICKER_CEIL_FALL_LAND_ANIM:
        actor->routine_3 += skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), LICKER_ANIM_STEP_QUARTER);
        break;
    case LICKER_CEIL_FALL_CHECK_HP:
        if (actor->hp < 0) {
            actor->posture_mode = 3;
            actor->invuln_flags &= ~LICKER_INVULN_LOCK_BIT;
            actor->be_flg &= ~LICKER_BE_FALL_CLEAR;
            actor->routine_2++;
            break;
        }
        actor->anim_cmd.w = LICKER_ANIM_CMD_RECOVER;
        actor->routine_3++;
    case LICKER_CEIL_FALL_RECOVER_ANIM:
        actor->routine_3 += skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), FX_ONE);
        break;
    case LICKER_CEIL_FALL_DONE:
        actor->posture_mode = 3;
        actor->invuln_flags &= ~LICKER_INVULN_LOCK_BIT;
        actor->be_flg &= ~LICKER_BE_FALL_CLEAR;
        licker_damage_recover_select((LickerStalkRecoverActor *)actor);
        break;
    }

    if (actor->pos_y + actor->spd_y + LICKER_GRAVITY_DROP < actor->ceiling_floor_y) {
        actor->spd_y += LICKER_GRAVITY_FALL;
        actor->pos_y += actor->spd_y;
        actor->pos_x += actor->spd_x;
        actor->pos_z += actor->spd_z;
    } else {
        actor->pos_y = actor->ceiling_floor_y;
    }
}

void licker_select_death_reaction(LickerDamageSelectActor *actor) {
    u16 flags;

    flags = actor->licker_flags;
    if (flags & LICKER_FLAG_SUPER_ARMOR) {
        actor->damage_type = 3;
        return;
    }
    if (flags & LICKER_FLAG_ON_CEILING) {
        actor->damage_type = 5;
        return;
    }
    if ((actor->wall_attach_flg != 0) || (actor->pos_y < actor->ground_y)) {
        if (flags & LICKER_FLAG_CLIMBING) {
            actor->damage_type = 4;
            return;
        }
        actor->damage_type = 2;
        return;
    }
    if (actor_same_facing_hemi(actor, (s32 *)g_player_actor) & BYTE_MASK) {
        actor->damage_type = 1;
        return;
    }
    actor->damage_type = 0;
}

void licker_die_dispatch(LickerDieActor *actor, s32 anim_bank, s32 anim_data) {
    u8 weapon_id;

    weapon_id = actor->routine_1;
    if (weapon_id != INVALID_IDX_U8) {
        actor->last_weapon_id = weapon_id;
        actor->routine_1 = BYTE_MASK_U;
        F5_PTR_SET(actor->target_actor, void, (s32 *)g_player_actor);
        actor_set_defeated_flag(actor);
        licker_disable_part_hitboxes(actor);
        licker_select_death_reaction((LickerDamageSelectActor *)actor);
    }
    F5_FPTR_GET(k_licker_die_state_tbl[actor->death_type], LickerStateFn)(actor, anim_bank, anim_data);
}

void licker_die_front(LickerDieActor *actor) {
    switch (actor->routine_2) {
    case LICKER_DIE_FRONT_INIT:
        sndmgr_queue_actor_sfx(LICKER_SFX_DIE, actor);
        licker_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 0);
        actor->be_flg |= BE_FLAG_VISIBLE;
        actor->routine_2 += 1;

    case LICKER_DIE_FRONT_COLLAPSE:
        actor->routine_2 += em_util_step_anim_move_surface(actor, LICKER_ANIM_ID_DIE_FRONT, 0, 0);
        if (actor->shadow_ofs_y >= LICKER_DIE_FRONT_SHADOW_MIN) {
            actor->shadow_ofs_y -= LICKER_DIE_FRONT_SHADOW_STEP;
            return;
        }
        return;
    case LICKER_DIE_FRONT_SETTLE_PREP:
        actor->routine_2 += 1;

    case LICKER_DIE_FRONT_TWITCH_ANIM:
        if (em_util_step_anim_secondary(actor, LICKER_ANIM_ID_TWITCH, LICKER_ANIM_BLEND_15, 0) != 0) {
            actor->blood_pool_flg = 1;
            actor->routine_2 += 1;
        }
        break;
    case LICKER_DIE_FRONT_BLOOD_POOL:
    case LICKER_DIE_FRONT_DONE:
        break;
    }
}

void licker_die_back(LickerDieActor *actor) {
    u8 step;

    step = actor->routine_2;
    switch (step) {                              
    case LICKER_DIE_BACK_INIT:
        sndmgr_queue_actor_sfx(LICKER_SFX_DIE, actor);
        licker_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 1);
        actor->be_flg |= BE_FLAG_VISIBLE;
        actor->routine_2++;
        
    case LICKER_DIE_BACK_COLLAPSE:
        actor->routine_2 += em_util_step_anim_move_surface(actor, LICKER_ANIM_ID_DIE_BACK, LICKER_ANIM_BLEND_15, 0);
        if (actor->shadow_ofs_y < LICKER_DIE_BACK_SHADOW_MAX) {
            actor->shadow_ofs_y += LICKER_DIE_BACK_SHADOW_STEP;
            return;
        }
        return;
    case LICKER_DIE_BACK_BLOOD_POOL:
        actor->blood_pool_flg = 1;
        actor->routine_2++;
        break;
    }
}

void licker_die_from_wall(LickerDieActor *actor, s32 anim_bank, s32 anim_data) {
    switch (actor->routine_2) {
    case LICKER_DIE_FALL_DESCEND:
        licker_damage_fall_from_wall((LickerWallFallActor *)actor, anim_bank, anim_data);
        break;
    case LICKER_DIE_FALL_SFX:
        sndmgr_queue_actor_sfx(LICKER_SFX_DIE, actor);
        actor->routine_2++;
        break;
    case LICKER_DIE_FALL_TWITCH:
        if (em_util_step_anim_secondary(actor, LICKER_ANIM_ID_TWITCH, LICKER_ANIM_BLEND_15, 0) != 0) {
            actor->blood_pool_flg = 1;
            actor->routine_2++;
        }
        break;
    }
}

void licker_die_in_air(LickerDieActor *actor) {
    switch (actor->routine_2) {
    case LICKER_DIE_AIR_INIT:
        em_util_reset_local_rot_mtx(actor);
        sndmgr_queue_actor_sfx(LICKER_SFX_DIE, actor);
        licker_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 0);
        actor->anim_cmd = 0;
        actor->routine_2++;
    case LICKER_DIE_AIR_FALL_ANIM:
        actor->routine_2 += em_util_step_anim_secondary(actor, 9, 0, 0);
        break;
    case LICKER_DIE_AIR_SETTLE:
        actor->routine_2++;
        break;
    case LICKER_DIE_AIR_TWITCH:
        if (em_util_step_anim_secondary(actor, LICKER_ANIM_ID_TWITCH, LICKER_ANIM_BLEND_15, 0) != 0) {
            actor->blood_pool_flg = 1;
            actor->routine_2++;
        }
        break;
    }
}

void licker_die_from_climb(LickerDieActor *actor, s32 anim_bank, s32 anim_data) {
    switch (actor->routine_2) {
    case LICKER_DIE_FALL_DESCEND:
        licker_damage_fall_climb((LickerClimbFallActor *)actor, anim_bank, anim_data);
        break;
    case LICKER_DIE_FALL_SFX:
        sndmgr_queue_actor_sfx(LICKER_SFX_DIE, actor);
        actor->routine_2++;
        break;
    case LICKER_DIE_FALL_TWITCH:
        if (em_util_step_anim_secondary(actor, LICKER_ANIM_ID_TWITCH, LICKER_ANIM_BLEND_15, 0) != 0) {
            actor->blood_pool_flg = 1;
            actor->routine_2++;
        }
        break;
    }
}

void licker_noop_a(void) {

}

void licker_noop_b(void) {

}

void licker_pl_attack_dispatch(LickerDieActor *actor) {
    F5_FPTR_GET(k_licker_pl_attack_state_tbl[actor->routine_1], LickerPlAttackStateFn)();
}

void licker_die_from_ceiling(LickerDieActor *actor, s32 anim_bank, s32 anim_data) {
    switch (actor->routine_2) {
    case LICKER_DIE_FALL_DESCEND:
        licker_damage_fall_ceiling((LickerCeilingFallActor *)actor, anim_bank, anim_data);
        break;
    case LICKER_DIE_FALL_SFX:
        sndmgr_queue_actor_sfx(LICKER_SFX_DIE, actor);
        actor->routine_2 += 1;
        break;
    case LICKER_DIE_FALL_TWITCH:
        if (em_util_step_anim_secondary(actor, LICKER_ANIM_ID_TWITCH, LICKER_ANIM_BLEND_15, 0) != 0) {
            actor->blood_pool_flg = 1;
            actor->routine_2 += 1;
        }
        break;
    }
}

void licker_spawn_esp_world(LickerEspActor *actor, s32 esp_id, s32 esp_sub, s32 esp_flags, s32 esp_param, s32 part_idx, s32 local_ofs) {
    SVECTOR sv;
    LickerModelPart *part;

    part = &F5_PTR_GET(actor->parts, LickerModelPart)[part_idx];
    gte_apply_matrix_sv_asm(part->world_mtx, F5_PTR(void, local_ofs), &sv);
    sv.vx += part->world_x;
    sv.vy += part->world_y;
    sv.vz += part->world_z;
    esp_spawn_basic((esp_id << LICKER_ESP_ID_SHIFT) | (esp_sub << LICKER_ESP_SUB_SHIFT) | esp_flags, (s16) esp_param, &k_gte_identity_mtx, &sv);
}

void licker_spawn_esp_part(LickerEspActor *actor, s32 esp_id, s32 esp_sub, s32 esp_flags, s16 esp_param, s32 part_idx, void *local_ofs) {
    esp_spawn_basic((esp_id << LICKER_ESP_ID_SHIFT) | (esp_sub << LICKER_ESP_SUB_SHIFT) | esp_flags, esp_param, F5_PTR_GET(actor->parts, LickerModelPart)[part_idx].world_mtx, local_ofs);
}

s16 licker_calc_signed_angle_to_player(LickerPlayerPosView *actor) {
    s16 signed_angle;
    s16 raw_angle;
    s32 res;
    LickerPlayerPosView *g = (LickerPlayerPosView *)g_player_actor;

    raw_angle = (actor_atan2_xz(actor->pos_x_lo, actor->pos_z_lo, g->pos_x_lo, g->pos_z_lo) - actor->cdir_y) & ANGLE_MASK;
    signed_angle = raw_angle;
    if (raw_angle >= LICKER_ANG_WRAP_HALF_PLUS1) {
        signed_angle = raw_angle | LICKER_ANG_NEG_SIGN_EXT;
    }
    do {
        do {
            res = (s32)signed_angle << 16;
        } while (0);
    } while (0);
    return res >> 16;
}
