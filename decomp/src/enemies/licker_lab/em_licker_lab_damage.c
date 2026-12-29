/* enemies/licker_lab/em_licker_lab_damage.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define LICKER_RTN_AI_CLAW_NEAR      0x01060000
#define LICKER_RTN_AI_TONGUE_ATK     0x01080000
#define LICKER_RTN_AI_SWIPE_ATK      0x01090000
#define LICKER_RTN_AI_LEAP_ATK       0x010A0000
#define LICKER_RTN_AI_CHASE          0x010C0000
#define LICKER_RTN_AI_DISENGAGE      0x010E0000
#define LICKER_RTN_AI_COMBAT_SELECT  0x010F0000
#define LICKER_RTN_AI_STRAFE_ADV     0x01130000
#define LICKER_RTN_AI_PROWL          0x01140000

#define LICKER_ANIM_CEIL_IDLE        0x03000000
#define LICKER_ANIM_KD_BACK_GETUP    0x05000F00
#define LICKER_ANIM_FLINCH           0x08000300
#define LICKER_ANIM_KD_FRONT         0x09000000
#define LICKER_ANIM_KD_BACK          0x0A000300
#define LICKER_ANIM_CEIL_DETACH      0x0C000000
#define LICKER_ANIM_CEIL_FALL        0x0D000000
#define LICKER_ANIM_GETUP            0x10000000
#define LICKER_ANIM_KD_GETUP         0x10000300
#define LICKER_ANIM_WFALL_L          0x11000000
#define LICKER_ANIM_WFALL_R          0x12000000
#define LICKER_ANIM_FALL_AIR         0x13000000

#define LICKER_ANIM_ID_DIE_TWITCH    11
#define LICKER_ANIM_ID_DIE_FRONT     20
#define LICKER_ANIM_ID_DIE_BACK      21
#define LICKER_ANIM_BLEND_15         15
#define LICKER_SKEL_STEP_REV_SLOW    0x00010100

#define LICKER_GRAVITY_CEIL          0x48
#define LICKER_GRAVITY_FALL          0x30
#define LICKER_CEIL_DETACH_Y_OFS     0xA8C
#define LICKER_WALL_DETACH_Y_OFS     0x4F5
#define LICKER_CFALL_DETACH_Y_OFS    1350

#define LICKER_ANGLE_HALF_PLUS1      0x801
#define LICKER_ANGLE_SIGN_EXT        0xF000
#define LICKER_DIST_POINT_BLANK      2500
#define LICKER_DIST_CLOSE            4500
#define LICKER_DIST_MID              6500
#define LICKER_DIST_FAR_ALERT        10000
#define LICKER_RECOVER_CLOSE_DIST_U  0x9C4U
#define LICKER_RECOVER_TURN_CLOSE    0x140
#define LICKER_RECOVER_TURN_FAR      0x1E0

#define LICKER_RTN_HANDLED_U         0xFFU
#define LICKER_BE_FLG_CLEAR_DMG      0x0E
#define LICKER_BE_FLG_CLEAR_FALL     0x0C
#define LICKER_AI_FLG_DMG_MASK       0xFD0F
#define LICKER_AI_FLG_SUPER_ARMOR    0x40
#define LICKER_AI_FLG_CLEAR_BIT0     0xFFFE
#define LICKER_COMBAT_FLG_FRONT_HIT  0x20

#define LICKER_FLINCH_VEL_X          100
#define LICKER_WFALL_KNOCK_VEL       150
#define LICKER_KD_FRONT_VEL_X        50
#define LICKER_KD_BACK_SLIDE_VEL     50
#define LICKER_KD_WAIT_RAND_MASK     0x11
#define LICKER_KD_ROOT_OFS_X         (-0x2A0)
#define LICKER_KD_MIN_BODY_Y         (-799)
#define LICKER_KD_FALL_BODY_STEP     40
#define LICKER_KD_GETUP_BODY_Y       (-500)
#define LICKER_KD_GETUP_BODY_STEP    80
#define LICKER_DIE_FRONT_MIN_Y       (-999)
#define LICKER_DIE_FRONT_Y_STEP      50
#define LICKER_DIE_BACK_MAX_Y        (-100)
#define LICKER_DIE_BACK_Y_STEP       25
#define LICKER_SFX_DAMAGE            7
#define LICKER_SFX_DEATH             8
#define LICKER_TARGET_LOW_HP_THRESH  101
#define LICKER_AI_SUB_COMBAT_SELECT  15

typedef enum LickerLabCeilDropStep {
    LICKER_LAB_CEIL_INIT        = 0,
    LICKER_LAB_CEIL_WAIT_ALERT  = 1,
    LICKER_LAB_CEIL_DETACH      = 2,
    LICKER_LAB_CEIL_ORIENT_FALL = 3,
    LICKER_LAB_CEIL_FALLING     = 4,
    LICKER_LAB_CEIL_LANDING     = 5
} LickerLabCeilDropStep;

typedef enum LickerLabDistZone {
    LICKER_LAB_DIST_POINT_BLANK = 0,
    LICKER_LAB_DIST_CLOSE       = 1,
    LICKER_LAB_DIST_MID         = 2,
    LICKER_LAB_DIST_FAR         = 3
} LickerLabDistZone;

typedef enum LickerLabAngleZone {
    LICKER_LAB_ANG_FRONT      = 0,
    LICKER_LAB_ANG_FRONT_SIDE = 1,
    LICKER_LAB_ANG_SIDE       = 2,
    LICKER_LAB_ANG_REAR       = 3
} LickerLabAngleZone;

typedef enum LickerLabFlinchStep {
    LICKER_LAB_FLINCH_INIT    = 0,
    LICKER_LAB_FLINCH_SLIDE   = 1,
    LICKER_LAB_FLINCH_RECOVER = 2
} LickerLabFlinchStep;

typedef enum LickerLabWallFallStep {
    LICKER_LAB_WFALL_INIT        = 0,
    LICKER_LAB_WFALL_DETACH_ANIM = 1,
    LICKER_LAB_WFALL_ORIENT      = 2,
    LICKER_LAB_WFALL_AIRBORNE    = 3,
    LICKER_LAB_WFALL_IMPACT_ANIM = 4,
    LICKER_LAB_WFALL_CHECK_DEATH = 5,
    LICKER_LAB_WFALL_GETUP_ANIM  = 6,
    LICKER_LAB_WFALL_RECOVER     = 7
} LickerLabWallFallStep;

typedef enum LickerLabKnockdownStep {
    LICKER_LAB_KD_INIT      = 0,
    LICKER_LAB_KD_FALL      = 1,
    LICKER_LAB_KD_DOWN_WAIT = 2,
    LICKER_LAB_KD_GETUP     = 3
} LickerLabKnockdownStep;

typedef enum LickerLabCeilFallStep {
    LICKER_LAB_CFALL_INIT        = 0,
    LICKER_LAB_CFALL_AIRBORNE    = 1,
    LICKER_LAB_CFALL_IMPACT      = 2,
    LICKER_LAB_CFALL_CHECK_DEATH = 3,
    LICKER_LAB_CFALL_GETUP       = 4,
    LICKER_LAB_CFALL_RECOVER     = 5
} LickerLabCeilFallStep;

typedef enum LickerLabDieFrontStep {
    LICKER_LAB_DIE_FRONT_INIT        = 0,
    LICKER_LAB_DIE_FRONT_FALL        = 1,
    LICKER_LAB_DIE_FRONT_TWITCH_INIT = 2,
    LICKER_LAB_DIE_FRONT_TWITCH      = 3,
    LICKER_LAB_DIE_FRONT_SETTLE      = 4,
    LICKER_LAB_DIE_FRONT_DONE        = 5
} LickerLabDieFrontStep;

typedef enum LickerLabDieBackStep {
    LICKER_LAB_DIE_BACK_INIT = 0,
    LICKER_LAB_DIE_BACK_FALL = 1,
    LICKER_LAB_DIE_BACK_DONE = 2
} LickerLabDieBackStep;

typedef enum LickerLabDieCeilStep {
    LICKER_LAB_DIE_CEIL_FALL   = 0,
    LICKER_LAB_DIE_CEIL_SFX    = 1,
    LICKER_LAB_DIE_CEIL_TWITCH = 2
} LickerLabDieCeilStep;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[4];
    s32 routine;
} LickerSubWork;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
} PlayerWork;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad[0x288];
        F5_PTR_CELL(PlayerWork) player_ptr;
    } s18000;
} GameState;
typedef struct {
    u8 pad0[4];
    s32 routine;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[8];
    s32 rot_mtx_ptr;
    u8 pad74[0x136];
    u16 status_flags;
    u8 pad1AC[0x36];
    s16 vel_y;
    u8 pad1E4[4];
    s32 anim_state;
    u8 pad1EC[8];
    s16 state_timer;
    u8 pad1F6[0x7A];
    s16 ceiling_trigger;
    u8 pad272[0x43];
    u8 alert_level;
    u8 pad2B6[6];
    s32 wall_attach_mode;
    u8 pad2C0[4];
    s32 target;
    u16 ai_flags;
    u8 pad2CA[4];
    s8 surface_state;
} LickerCeilingWork;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
} LickerRoutineHdr;
typedef struct LickerCombatWork LickerCombatWork;
struct LickerCombatWork {
    u8 pad0[4];
    union {
        u32 w;
        u8 b[4];
    } rno;
    u8 pad8[0x22];
    s16 pos_x;
    u8 pad2C[6];
    s16 pos_z;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x18A];
    s16 hp;
    u8 pad1F4[0x98];
    u32 dist;
    u8 pad290[0x25];
    u8 alert_level;
    u8 pad2B6[0xE];
    F5_PTR_CELL(LickerCombatWork) target;
    u16 flags;
    u8 attack_cooldown;
};
typedef struct {
    u32 be_flg;
    u8 routine_0;
    u8 routine_1;
    u8 pad6[6];
    u8 work_id;
    u8 padD[0x261];
    u8 damage_react_id;
    u8 pad26F[0x46];
    s8 alert_level;
    u8 pad2B6[0xE];
    F5_PTR_CELL(void) target;
    u16 ai_flags;
    u8 pad2CA;
    u8 hit_weapon_id;
} LickerDamageDispatchWork;
typedef struct {
    u8 pad0[0x2C];
    s32 pos_y;
    u8 pad30[0x22E];
    s16 ground_y;
    u8 pad260[0xC];
    u16 combat_flags;
    s8 damage_react_id;
    u8 pad26F[0x4D];
    s32 wall_attach_mode;
    u8 pad2C0[4];
    s32 target;
    u16 ai_flags;
    u8 pad2CA[1];
    u8 hit_weapon_id;
} LickerDamageSelectWork;
typedef struct {
    s16 vx, vy, vz, pad;
} LickerKnockbackVec;
typedef struct {
    u8 raw[8];
} LickerHitFxParam;
typedef struct Target {
    u8 pad0[0x66];
    s16 rot_y;
} Target;
typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1AC];
    LickerKnockbackVec vel;
    s32 anim_state;
    u8 pad1EC[0x6];
    s16 hp;
    u8 pad1F4[0x78];
    u16 combat_flags;
    u8 pad26E[0x56];
    F5_PTR_CELL(Target) target;
    u16 ai_flags;
    u8 pad2CA[0x1];
    u8 hit_weapon_id;
} LickerFlinchLightWork;
typedef struct {
    s16 a, b, c, d;
} LickerWallHitFxParam;
typedef struct {
    u32 be_flg;
    u8 pad04[2];
    u8 routine_2;
    u8 routine_3;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x178];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s32 anim_state;
    u8 pad1EC[6];
    s16 hp;
    s16 state_timer;
    u8 pad1F6[0x10];
    u8 wall_dir;
    u8 hit_side;
    u8 pad208[0x56];
    s16 ground_y;
    u8 pad260[0xF];
    u8 col_flags;
    u8 pad270[0x4C];
    s32 wall_attach_mode;
    u8 pad2C0[8];
    u16 ai_flags;
    u8 pad2CA[1];
    u8 hit_weapon_id;
    u8 pad2CC[2];
    s8 surface_state;
} LickerWallFallWork;
typedef struct {
    u8 pad00[0x66];
    s16 rot_y;
} LickerKnockdownTarget;
typedef struct {
    u8 pad00[6];
    u8 routine_2;
    u8 routine_3;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x13C];
    s16 root_ofs_x;
    s16 root_ofs_z;
    u8 pad174[0x6C];
    SVECTOR vel;
    u32 anim_state;
    u8 pad1EC[6];
    s16 hp;
    s16 state_timer;
    u8 pad1F6[0x79];
    u8 col_flags;
    u8 pad270[0x54];
    F5_PTR_CELL(LickerKnockdownTarget) target;
    u16 ai_flags;
    u8 pad2CA;
    u8 hit_weapon_id;
    u8 pad2CC[2];
    u8 surface_state;
    u8 pad2CF[7];
    s16 body_height_ofs;
} LickerKnockdownWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} LickerHeavyFlinchVec;
typedef struct {
    s32 param0;
    s32 param1;
} LickerHeavyHitFxParam;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
} LickerHeavyFlinchTarget;
typedef struct {
    u32 be_flg;
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1AC];
    LickerHeavyFlinchVec spd;
    u8 pad1E6[2];
    s32 anim_state;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0x78];
    u16 combat_flags;
    u8 pad26E[0x56];
    F5_PTR_CELL(LickerHeavyFlinchTarget) target;
    u16 ai_flags;
    u8 pad2CA;
    u8 hit_weapon_id;
} LickerFlinchHeavyWork;
typedef struct {
    s16 a[4];
} LickerCeilingHitFxParam;
typedef struct {
    u8 pad0[4];
    s32 routine;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0x258];
    u32 dist_to_player;
    u8 pad290[0x34];
    s32 target;
    u16 ai_flags;
} LickerRecoverWork;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } routine;
    u8 pad08[0x1EA];
    s16 hp;
    u8 pad1F4[0xA4];
    s32 saved_routine;
    u8 pad29C[0x2C];
    u16 ai_flags;
    u8 pad2CA;
    u8 hit_weapon_id;
} LickerSuperArmorWork;
typedef struct {
    u32 be_flg;
    u8 pad4[2];
    u8 routine_2;
    u8 routine_3;
    u8 pad8[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1AC];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        s32 word;
        struct { u8 id, frame, flags, step; } parts;
    } anim_state;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0x7B];
    u8 col_flags;
    u8 pad270[0x4C];
    s32 wall_attach_mode;
    u8 pad2C0[8];
    u16 ai_flags;
    u8 pad2CA[1];
    u8 hit_weapon_id;
    u8 pad2CC[2];
    s8 surface_state;
    u8 pad2CF[0x11];
    s16 floor_y;
} LickerCeilingFallWork;
typedef struct {
    s32 be_flg;
    u8 pad04[2];
    u8 routine_2;
    u8 pad07[0x2B0];
    s8 corpse_done;
    u8 pad2B8[0x13];
    u8 hit_weapon_id;
    u8 pad2CC[0xA];
    s16 body_height_ofs;
} LickerDieWork;
typedef struct {
    u8 pad00[0x38];
    u8 world_mtx[0x16];
    u16 world_x;
    u16 pad50;
    u16 world_y;
    u16 pad54;
    u16 world_z;
    u8 pad58[0x120];
} LickerEspPart;
typedef struct {
    u8 pad00[0x234];
    F5_PTR_CELL(LickerEspPart) parts;
} LickerEspActor;
typedef struct {
    u16 vx;
    u16 vy;
    u16 vz;
    u16 pad;
} LickerEspPosVec;
typedef struct { u8 pad0[0x2A]; s16 x; u8 pad1[6]; s16 z; u8 pad2[0x32]; u16 rot_y; } LickerAngleWork;

extern GameState g_game_state;
extern SVECTOR k_licker_lab_ceiling_drop_vec;
typedef void (*LickerLabStateFn)(void *, s32, s32);
typedef s32 (*LickerLabAttackFn)(void);

extern F5_FPTR_CELL(LickerLabStateFn) k_licker_lab_damage_state_tbl[];
extern s32 g_licker_lab_active_tongue_id;
extern F5_FPTR_CELL(LickerLabStateFn) k_licker_lab_die_state_tbl[];
extern F5_FPTR_CELL(LickerLabAttackFn) k_licker_lab_pl_attack_tbl[];
extern s32 k_gte_identity_mtx;

extern void camutil_rotate_vec_y_mtx(s32, void *, SVECTOR *, SVECTOR *);
extern s32 *licker_lab_sense_target_floor(void *);
extern u32 em_util_classify_range_4(u32, u32, u32, u32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_apply_local_vel_xz(LickerKnockdownWork *, s32);
extern void actor_extract_anim_root_delta(LickerKnockdownWork *, void *, void *, s32);
extern void actor_set_defeated_flag(void *);
extern void licker_lab_disable_part_hitboxes(void *);
extern s32 em_util_step_anim_secondary(void *, s32, s32, s32);
extern s32 em_util_step_anim_move_surface(void *, s32, s32, s32);
extern s32 esp_spawn_basic(u32, s16, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
void licker_lab_select_damage_reaction(LickerDamageSelectWork *actor);

extern F5_FPTR_CELL(LickerLabStateFn) k_licker_lab_ai_state_tbl[];
extern u8 g_player_actor[];
extern u8 k_licker_lab_hit_fx_param_tbl[];
extern s32 actor_atan2_xz(s32, s32, s32, s32);
extern u32 actor_rand_u8(void);
extern u32 actor_same_facing_hemi(void *, void *);
extern void actor_turn_toward_yaw(void *, s16, s32);
extern void camutil_rotate_vec_y(s16, void *, void *);
extern void em_util_reset_local_rot_mtx(void *);
extern void licker_lab_set_floor_hitboxes(void *);
extern s32 licker_lab_spawn_damage_fx(void *, void *, s32);
extern s32 skelanim_step_mtx_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_actor_sfx(s32, void *);

void licker_lab_state_ceiling_drop(LickerCeilingWork *actor, s32 anim_hdr, s32 anim_data) {

    SVECTOR sv;

    switch (((LickerRoutineHdr *)actor)->routine_2) {
    case LICKER_LAB_CEIL_INIT:
        actor->anim_state = LICKER_ANIM_CEIL_IDLE;
        actor->wall_attach_mode = 0;
        actor->surface_state = 0;
        actor->vel_y = 0;
        actor->ai_flags |= 2;
        ((LickerRoutineHdr *)actor)->routine_2++;
    case LICKER_LAB_CEIL_WAIT_ALERT:
        skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), FX_ONE);
        if ((actor->status_flags & BIT_MASK_4) == 1) {
            if (actor->ceiling_trigger != 0) {
                actor->surface_state = 5;
                actor->anim_state = LICKER_ANIM_CEIL_DETACH;
                actor->state_timer = -1;
                ((LickerRoutineHdr *)actor)->routine_2++;
            }
        } else if (actor->alert_level == 2 || (actor->target = F5_PTR_ADDR(licker_lab_sense_target_floor(actor))) != 0) {
            actor->surface_state = 5;
            actor->anim_state = LICKER_ANIM_CEIL_DETACH;
            actor->state_timer = -1;
            ((LickerRoutineHdr *)actor)->routine_2++;
        }
        break;
    case LICKER_LAB_CEIL_DETACH:
        actor->vel_y += LICKER_GRAVITY_CEIL;
        actor->pos_y += actor->vel_y;
        if (skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), FX_ONE) != 0) {
            actor->anim_state = LICKER_ANIM_CEIL_FALL;
            ((LickerRoutineHdr *)actor)->routine_2++;
        }
        break;
    case LICKER_LAB_CEIL_ORIENT_FALL:
        sv = k_licker_lab_ceiling_drop_vec;
        actor->pos_y += LICKER_CEIL_DETACH_Y_OFS;
        camutil_rotate_vec_y_mtx(actor->rot_y, F5_PTR(void, actor->rot_mtx_ptr), &sv, &sv);
        F5_PTR_GET(g_game_state.s18000.player_ptr, PlayerWork)->rot_y = (actor_atan2_xz(0, 0, sv.vx, sv.vz) + ANGLE_22_5) & ANGLE_270;
        em_util_reset_local_rot_mtx(actor);
        ((LickerRoutineHdr *)actor)->routine_2++;
    case LICKER_LAB_CEIL_FALLING:
        actor->anim_state = LICKER_ANIM_CEIL_FALL;
        actor->vel_y += LICKER_GRAVITY_CEIL;
        actor->pos_y += actor->vel_y;
        skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), FX_ONE);
        if (actor->pos_y + actor->vel_y + LICKER_GRAVITY_CEIL >= 0) {
            actor->anim_state = LICKER_ANIM_CEIL_FALL;
            ((LickerRoutineHdr *)actor)->routine_2++;
        }
        break;
    case LICKER_LAB_CEIL_LANDING:
        actor->surface_state = 4;
        actor->pos_y = 0;
        if (skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), FX_ONE) != 0) {
            actor->routine = RE2_RTN_MOVE_0;
        }
        break;
    }
    actor->state_timer++;
}

void licker_lab_state_combat_select(LickerCombatWork *actor, s32 anim_hdr, s32 anim_data) {

    LickerCombatWork *target;
    s16 ang;
    s32 dir;

    target = F5_PTR_GET(actor->target, LickerCombatWork);
    if (target->hp < 0 || actor->rno.b[0] == RE2_ROUTINE_SPECIAL) {
        actor->rno.w = LICKER_RTN_AI_DISENGAGE;
    } else {
        ang = (actor_atan2_xz(actor->pos_x, actor->pos_z, target->pos_x, target->pos_z) - actor->rot_y) & ANGLE_MASK;
        if (ang >= LICKER_ANGLE_HALF_PLUS1) {
            ang = ANGLE_360 - ang;
        }
        dir = em_util_classify_range_4(ang, ANGLE_22_5, ANGLE_45, ANGLE_135);
        switch (em_util_classify_range_4(actor->dist, LICKER_DIST_POINT_BLANK, LICKER_DIST_CLOSE, LICKER_DIST_MID)) {
        case LICKER_LAB_DIST_POINT_BLANK:
            switch ((s16)dir) {
            case LICKER_LAB_ANG_FRONT:
                if (actor->attack_cooldown != 0) {
                    actor->rno.w = LICKER_RTN_AI_CLAW_NEAR;
                } else if (actor_rand_u8() & 1) {
                    actor->rno.w = LICKER_RTN_AI_CLAW_NEAR;
                } else {
                    actor->rno.w = LICKER_RTN_AI_SWIPE_ATK;
                }
                break;
            case LICKER_LAB_ANG_FRONT_SIDE:
                if (actor->attack_cooldown != 0) {
                    actor->rno.w = LICKER_RTN_AI_CLAW_NEAR;
                } else if (actor_rand_u8() & 3) {
                    actor->rno.w = LICKER_RTN_AI_CLAW_NEAR;
                } else {
                    actor->rno.w = LICKER_RTN_AI_SWIPE_ATK;
                }
                break;
            case LICKER_LAB_ANG_SIDE:
            case LICKER_LAB_ANG_REAR:
                if (actor->attack_cooldown != 0) {
                    actor->rno.w = LICKER_RTN_AI_CLAW_NEAR;
                } else if (actor_rand_u8() & 3) {
                    actor->rno.w = RE2_RTN_MOVE_2;
                } else {
                    actor->rno.w = LICKER_RTN_AI_SWIPE_ATK;
                }
                break;
            }
            break;
        case LICKER_LAB_DIST_CLOSE:
            switch ((s16)dir) {
            case LICKER_LAB_ANG_FRONT:
                if (actor->attack_cooldown != 0) {
                    actor->rno.w = LICKER_RTN_AI_STRAFE_ADV;
                } else {
                    actor->rno.w = LICKER_RTN_AI_TONGUE_ATK;
                }
                break;
            case LICKER_LAB_ANG_FRONT_SIDE:
                if (actor->attack_cooldown == 0) {
                    actor->rno.w = LICKER_RTN_AI_TONGUE_ATK;
                } else if (actor_rand_u8() & 1) {
                    actor->rno.w = LICKER_RTN_AI_CLAW_NEAR;
                } else {
                    actor->rno.w = LICKER_RTN_AI_STRAFE_ADV;
                }
                break;
            case LICKER_LAB_ANG_SIDE:
            case LICKER_LAB_ANG_REAR:
                actor->rno.w = RE2_RTN_MOVE_2;
                break;
            }
            break;
        case LICKER_LAB_DIST_MID:
            switch ((s16)dir) {
            case LICKER_LAB_ANG_FRONT:
                if (actor->flags & 1) {
                    actor->rno.w = LICKER_RTN_AI_STRAFE_ADV;
                } else if (!(actor_rand_u8() & 2)) {
                    actor->rno.w = LICKER_RTN_AI_STRAFE_ADV;
                } else if ((actor_rand_u8() & 7) < 6) {
                    actor->rno.w = LICKER_RTN_AI_LEAP_ATK;
                } else {
                    actor->rno.w = LICKER_RTN_AI_TONGUE_ATK;
                }
                break;
            case LICKER_LAB_ANG_FRONT_SIDE:
                if (!(actor_rand_u8() & 3)) {
                    actor->rno.w = RE2_RTN_MOVE_2;
                } else if (!(actor_rand_u8() & 1)) {
                    actor->rno.w = LICKER_RTN_AI_STRAFE_ADV;
                } else if (F5_PTR_GET(actor->target, LickerCombatWork)->hp < LICKER_TARGET_LOW_HP_THRESH) {
                    actor->rno.w = LICKER_RTN_AI_LEAP_ATK;
                } else {
                    actor->rno.w = LICKER_RTN_AI_STRAFE_ADV;
                }
                break;
            case LICKER_LAB_ANG_SIDE:
            case LICKER_LAB_ANG_REAR:
                actor->rno.w = LICKER_RTN_AI_CLAW_NEAR;
                break;
            }
            break;
        case LICKER_LAB_DIST_FAR:
            if (actor->dist < LICKER_DIST_FAR_ALERT || actor->alert_level != 2) {
                actor->alert_level = 2;
                switch ((s16)dir) {
                case LICKER_LAB_ANG_FRONT:
                case LICKER_LAB_ANG_FRONT_SIDE:
                case LICKER_LAB_ANG_SIDE:
                    if ((actor_rand_u8() & 7) < 5) {
                        actor->rno.w = LICKER_RTN_AI_LEAP_ATK;
                    } else {
                        actor->rno.w = LICKER_RTN_AI_PROWL;
                    }
                    break;
                case LICKER_LAB_ANG_REAR:
                    actor->rno.w = LICKER_RTN_AI_CHASE;
                    break;
                }
            } else {
                actor->rno.w = LICKER_RTN_AI_CHASE;
            }
            break;
        }
    }
    if (actor->rno.b[1] != LICKER_AI_SUB_COMBAT_SELECT) {
        F5_FPTR_GET(k_licker_lab_ai_state_tbl[actor->rno.b[1]], LickerLabStateFn)(actor, anim_hdr, anim_data);
    }
    actor->flags &= ~1;
}

void licker_lab_damage_dispatch(LickerDamageDispatchWork *actor, s32 anim_hdr, s32 anim_data) {

    if (actor->routine_1 != INVALID_IDX_U8) {
        if ((F5_PTR_ADDR(actor) << 1) & 1U) { actor->routine_1 = 0; }
        actor->hit_weapon_id = actor->routine_1;
        F5_PTR_SET(actor->target, void, (s32 *)g_player_actor);
        if (g_licker_lab_active_tongue_id == actor->work_id) {
            g_licker_lab_active_tongue_id = 0;
        }
        actor->routine_1 = LICKER_RTN_HANDLED_U;
        actor->alert_level = 2;
        licker_lab_select_damage_reaction((LickerDamageSelectWork *)actor);
        if (actor->damage_react_id != 0) {
            actor->be_flg &= ~LICKER_BE_FLG_CLEAR_DMG;
            actor->ai_flags &= LICKER_AI_FLG_DMG_MASK;
        }
    }
    F5_FPTR_GET(k_licker_lab_damage_state_tbl[actor->damage_react_id], LickerLabStateFn)(actor, anim_hdr, anim_data);
}

void licker_lab_select_damage_reaction(LickerDamageSelectWork *actor) {

    s32 res;

    if (actor->ai_flags & LICKER_AI_FLG_SUPER_ARMOR) {
        actor->damage_react_id = 0;
        return;
    }
    if (actor->wall_attach_mode != 0 || actor->pos_y < actor->ground_y) {
        actor->damage_react_id = 5;
        return;
    }
    res = actor_same_facing_hemi(actor, F5_PTR(void, actor->target)) & BYTE_MASK;
    switch (actor->hit_weapon_id) {
    case WPN_MAGNUM:
    case WPN_MAGNUM_CUSTOM:
    case WPN_SHOTGUN:
    case WPN_SHOTGUN_CUSTOM:
    case WPN_GRENADE_EXPL:
        if (res != 0) {
            actor->damage_react_id = 4;
        } else {
            actor->damage_react_id = 3;
        }
        break;
    case WPN_GRENADE_FLAME:
        if (res != 0) {
            actor->combat_flags |= LICKER_COMBAT_FLG_FRONT_HIT;
        } else {
            actor->combat_flags &= ~LICKER_COMBAT_FLG_FRONT_HIT;
        }
        actor->damage_react_id = 6;
        break;
    case WPN_GRENADE_ACID:
        if (res != 0) {
            actor->damage_react_id = 4;
        } else {
            actor->damage_react_id = 3;
        }
        break;
    case WPN_HANDGUN_CUSTOM:
    case WPN_BOWGUN:
    case WPN_SPARK_SHOT:
    case WPN_SMG:
        actor->damage_react_id = 1;
        break;
    case WPN_ROCKET_LAUNCHER:
        if (res != 0) {
            actor->combat_flags |= LICKER_COMBAT_FLG_FRONT_HIT;
        } else {
            actor->combat_flags &= ~LICKER_COMBAT_FLG_FRONT_HIT;
        }
        actor->damage_react_id = 6;
        break;
    case WPN_KNIFE:
    case WPN_HANDGUN_LEON:
    case WPN_HANDGUN_CLAIRE:
    case WPN_COLT_SAA:
    case WPN_FLAMETHROWER:
    case WPN_GATLING_GUN:
    case WPN_BERETTA:
        actor->damage_react_id = 0;
        break;
    }
}

void licker_lab_damage_recover_select(void *actor) {

    if (((LickerRecoverWork *)actor)->dist_to_player < LICKER_RECOVER_CLOSE_DIST_U) {
        if (actor_calc_turn_step_xz(F5_PTR(void, ((LickerRecoverWork *)actor)->target), ((LickerRecoverWork *)actor)->pos_x, ((LickerRecoverWork *)actor)->pos_z, LICKER_RECOVER_TURN_CLOSE) == 0) {
            ((LickerRecoverWork *)actor)->routine = LICKER_RTN_AI_STRAFE_ADV;
            ((LickerRecoverWork *)actor)->ai_flags |= 1;
        } else if (actor_rand_u8() & 1) {
            ((LickerRecoverWork *)actor)->routine = LICKER_RTN_AI_CHASE;
        } else {
            ((LickerRecoverWork *)actor)->routine = LICKER_RTN_AI_COMBAT_SELECT;
        }
    } else {
        if (actor_calc_turn_step_xz(F5_PTR(void, ((LickerRecoverWork *)actor)->target), ((LickerRecoverWork *)actor)->pos_x, ((LickerRecoverWork *)actor)->pos_z, LICKER_RECOVER_TURN_FAR) == 0) {
            ((LickerRecoverWork *)actor)->routine = LICKER_RTN_AI_PROWL;
        } else {
            ((LickerRecoverWork *)actor)->routine = LICKER_RTN_AI_CHASE;
        }
    }
}

void licker_lab_damage_super_armor(LickerSuperArmorWork *actor, s32 anim_hdr, s32 anim_data) {

    if (actor->hp >= 0) {
        actor->routine.w = actor->saved_routine;
        sndmgr_queue_actor_sfx(LICKER_SFX_DAMAGE, actor);
        licker_lab_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_lab_hit_fx_param_tbl)[actor->hit_weapon_id], 0);
        if (actor->routine.b.b1 != INVALID_IDX_U8) {
            actor->ai_flags |= 1;
            F5_FPTR_GET(k_licker_lab_ai_state_tbl[actor->routine.b.b1], LickerLabStateFn)(actor, anim_hdr, anim_data);
            actor->ai_flags &= LICKER_AI_FLG_CLEAR_BIT0;
        }
    } else {
        actor->routine.w = RE2_RTN_DEAD_0;
    }
}

void licker_lab_damage_flinch_light(LickerFlinchLightWork *actor, s32 anim_hdr, s32 anim_data) {

    LickerKnockbackVec slide_ofs;

    if (actor->combat_flags & LICKER_COMBAT_FLG_FRONT_HIT) {
        switch (actor->state.b.b3) {
        case LICKER_LAB_FLINCH_INIT:
            sndmgr_queue_actor_sfx(LICKER_SFX_DAMAGE, actor);
            licker_lab_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_lab_hit_fx_param_tbl)[actor->hit_weapon_id], 1);
            actor->vel.vx = LICKER_FLINCH_VEL_X;
            actor->vel.vz = 0;
            actor->vel.vy = 0;
            actor_turn_toward_yaw(actor, F5_PTR_GET(actor->target, Target)->rot_y, ANGLE_11_25);
            actor->anim_state = LICKER_ANIM_FLINCH;
            actor->state.b.b3 = 1;
            actor->ai_flags &= ~2;
        case LICKER_LAB_FLINCH_SLIDE:
            if (actor->vel.vx > 0) {
                actor->vel.vx -= 6;
            }
            camutil_rotate_vec_y(F5_PTR_GET(actor->target, Target)->rot_y, &actor->vel, &slide_ofs);
            actor->pos_x += slide_ofs.vx;
            actor->pos_z += slide_ofs.vz;
            actor->state.b.b3 += skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), FX_QUARTER);
            break;
        case LICKER_LAB_FLINCH_RECOVER:
            if (actor->hp >= 0) {
                licker_lab_damage_recover_select(actor);
            } else {
                actor->state.w = RE2_RTN_DEAD_0;
            }
            break;
        }
    } else {
        switch (actor->state.b.b3) {
        case LICKER_LAB_FLINCH_INIT:
            sndmgr_queue_actor_sfx(LICKER_SFX_DAMAGE, actor);
            licker_lab_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_lab_hit_fx_param_tbl)[actor->hit_weapon_id], 0);
            actor->vel.vx = LICKER_FLINCH_VEL_X;
            actor->vel.vz = 0;
            actor->vel.vy = 0;
            actor_turn_toward_yaw(actor, F5_PTR_GET(actor->target, Target)->rot_y + ANGLE_180, ANGLE_11_25);
            actor->anim_state = LICKER_ANIM_FLINCH;
            actor->state.b.b3 = 1;
            actor->ai_flags &= ~2;
        case LICKER_LAB_FLINCH_SLIDE:
            if (actor->vel.vx > 0) {
                actor->vel.vx -= 6;
            }
            camutil_rotate_vec_y(F5_PTR_GET(actor->target, Target)->rot_y, &actor->vel, &slide_ofs);
            actor->pos_x += slide_ofs.vx;
            actor->pos_z += slide_ofs.vz;
            actor->state.b.b3 += skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), FX_QUARTER);
            break;
        case LICKER_LAB_FLINCH_RECOVER:
            if (actor->hp >= 0) {
                licker_lab_damage_recover_select(actor);
            } else {
                actor->state.w = RE2_RTN_DEAD_0;
            }
            break;
        }
    }
}

void licker_lab_damage_fall_from_wall(LickerWallFallWork *actor, s32 anim_hdr, s32 anim_data) {

    s32 pad[2];
    s32 tmp;

    switch (actor->routine_3) {
    case LICKER_LAB_WFALL_INIT:
        actor->col_flags |= S8_SIGN_BIT;
        sndmgr_queue_actor_sfx(LICKER_SFX_DAMAGE, actor);
        licker_lab_spawn_damage_fx(actor, &((LickerWallHitFxParam *)k_licker_lab_hit_fx_param_tbl)[actor->hit_weapon_id], 0);
        actor->vel_z = 0;
        actor->vel_x = 0;
        actor->vel_y = 0;
        switch (actor->hit_side) {
        case DIR_EAST:
            actor->vel_x = LICKER_WFALL_KNOCK_VEL;
            break;
        case DIR_SOUTH:
            actor->vel_z = -LICKER_WFALL_KNOCK_VEL;
            break;
        case DIR_WEST:
            actor->vel_x = -LICKER_WFALL_KNOCK_VEL;
            break;
        case DIR_NORTH:
            actor->vel_z = LICKER_WFALL_KNOCK_VEL;
            break;
        }
        if (actor->wall_dir == 0) {
            tmp = 4;
        } else {
            tmp = actor->wall_dir;
        }
        if (actor->hit_side - tmp < 0) {
            actor->anim_state = LICKER_ANIM_WFALL_L;
        } else {
            actor->anim_state = LICKER_ANIM_WFALL_R;
        }
        actor->routine_3 = 1;
        actor->state_timer = 4;
        actor->ai_flags |= 2;
        goto lbl_anim;
    case LICKER_LAB_WFALL_ORIENT:
        actor->pos_y += LICKER_WALL_DETACH_Y_OFS;
        actor->rot_y = (actor->wall_dir << 10) - ANGLE_180;
        em_util_reset_local_rot_mtx(actor);
        actor->routine_3++;
    case LICKER_LAB_WFALL_AIRBORNE:
        actor->anim_state = LICKER_ANIM_FALL_AIR;
        skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), FX_QUARTER);
        if (actor->pos_y >= 0) {
            actor->wall_attach_mode = 0;
            licker_lab_set_floor_hitboxes(actor);
            actor->anim_state = LICKER_ANIM_FALL_AIR;
            actor->be_flg &= ~BE_FLAG_DAMAGEABLE;
            actor->routine_3++;
            goto lbl_anim;
        }
        break;
    case LICKER_LAB_WFALL_CHECK_DEATH:
        if (actor->hp < 0) {
            actor->surface_state = 3;
            actor->col_flags &= BIT_MASK_7;
            actor->be_flg &= ~LICKER_BE_FLG_CLEAR_FALL;
            actor->routine_2++;
            break;
        }
        actor->anim_state = LICKER_ANIM_GETUP;
        actor->routine_3++;
    case LICKER_LAB_WFALL_DETACH_ANIM:
    case LICKER_LAB_WFALL_IMPACT_ANIM:
    case LICKER_LAB_WFALL_GETUP_ANIM:
    lbl_anim:
        actor->routine_3 += skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), FX_ONE);
        break;
    case LICKER_LAB_WFALL_RECOVER:
        actor->surface_state = 3;
        actor->col_flags &= BIT_MASK_7;
        actor->be_flg &= ~LICKER_BE_FLG_CLEAR_FALL;
        licker_lab_damage_recover_select(actor);
        break;
    }
    if (actor->pos_y + actor->vel_y + LICKER_GRAVITY_CEIL < 0) {
        actor->vel_y += LICKER_GRAVITY_FALL;
        actor->pos_y += actor->vel_y;
        actor->pos_x += actor->vel_x;
        actor->pos_z += actor->vel_z;
    } else {
        actor->pos_y = actor->ground_y;
    }
}

void licker_lab_damage_knockdown_front(LickerKnockdownWork *actor, s32 anim_hdr, s32 anim_data) {

    s32 pad[8];

    switch (actor->routine_3) {
        case LICKER_LAB_KD_INIT:
            actor->col_flags |= S8_SIGN_BIT;
            sndmgr_queue_actor_sfx(LICKER_SFX_DAMAGE, actor);
            licker_lab_spawn_damage_fx(actor, &((SVECTOR *)k_licker_lab_hit_fx_param_tbl)[actor->hit_weapon_id], 0);
            actor->vel.vx = LICKER_KD_FRONT_VEL_X;
            actor->vel.vz = 0;
            actor->vel.vy = 0;
            camutil_rotate_vec_y(F5_PTR_GET(actor->target, LickerKnockdownTarget)->rot_y, &actor->vel, &actor->vel);
            actor_turn_toward_yaw(actor, F5_PTR_GET(actor->target, LickerKnockdownTarget)->rot_y + ANGLE_180, ANGLE_11_25);
            actor->state_timer = actor_rand_u8() & LICKER_KD_WAIT_RAND_MASK;
            actor->root_ofs_x = LICKER_KD_ROOT_OFS_X;
            actor->root_ofs_z = 0;
            actor->anim_state = LICKER_ANIM_KD_FRONT;
            actor->routine_3 = 1;
            actor->ai_flags |= 2;
        case LICKER_LAB_KD_FALL:
            actor->routine_3 += skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), FX_ONE);
            if (actor->body_height_ofs >= LICKER_KD_MIN_BODY_Y) {
                actor->body_height_ofs -= LICKER_KD_FALL_BODY_STEP;
            }
            actor->surface_state = 3;
            actor->pos_x += actor->vel.vx;
            actor->pos_z += actor->vel.vz;
            break;
        case LICKER_LAB_KD_DOWN_WAIT:
            if (actor->hp < 0) {
                actor->routine_3 = 0;
                actor->routine_2++;
            } else {
                actor->state_timer--;
                if (actor->state_timer <= 0) {
                    actor->anim_state = LICKER_ANIM_KD_GETUP;
                    actor->state_timer = 0;
                    actor->routine_3 = 3;
                }
            }
            break;
        case LICKER_LAB_KD_GETUP:
            actor->state_timer++;
            if (actor->body_height_ofs < LICKER_KD_GETUP_BODY_Y) {
                actor->body_height_ofs += LICKER_KD_GETUP_BODY_STEP;
            }
            actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
            if (skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), FX_QUARTER) != 0) {
                actor->body_height_ofs = LICKER_KD_GETUP_BODY_Y;
                actor->surface_state = 3;
                actor->col_flags &= BIT_MASK_7;
                licker_lab_damage_recover_select(actor);
            }
            actor_apply_local_vel_xz(actor, 0);
            break;
    }
}

void licker_lab_damage_knockdown_back(LickerKnockdownWork *actor, s32 anim_hdr, s32 anim_data) {

    switch (actor->routine_3) {
    case LICKER_LAB_KD_INIT:
        actor->col_flags |= S8_SIGN_BIT;
        sndmgr_queue_actor_sfx(LICKER_SFX_DAMAGE, actor);
        licker_lab_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_lab_hit_fx_param_tbl)[actor->hit_weapon_id], 1);
        actor->vel.vx = LICKER_FLINCH_VEL_X;
        actor->vel.vz = 0;
        actor->vel.vy = 0;
        camutil_rotate_vec_y(F5_PTR_GET(actor->target, LickerKnockdownTarget)->rot_y, &actor->vel, &actor->vel);
        actor_turn_toward_yaw(actor, F5_PTR_GET(actor->target, LickerKnockdownTarget)->rot_y, ANGLE_11_25);
        actor->state_timer = 0;
        actor->anim_state = LICKER_ANIM_KD_BACK;
        actor->routine_3 = 1;
        actor->ai_flags |= 2;

    case LICKER_LAB_KD_FALL:
        actor->routine_3 += skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), FX_QUARTER);
        actor->state_timer += 1;
        if (actor->state_timer == 4) {
            actor->vel.vx = LICKER_KD_BACK_SLIDE_VEL;
            actor->vel.vz = 0;
            actor->vel.vy = 0;
            camutil_rotate_vec_y(F5_PTR_GET(actor->target, LickerKnockdownTarget)->rot_y, &actor->vel, &actor->vel);
        }
        actor->pos_x += actor->vel.vx;
        actor->pos_z += actor->vel.vz;
        return;
    case LICKER_LAB_KD_DOWN_WAIT:
        if (actor->hp < 0) {
            actor->routine_3 = 0;
            actor->routine_2 += 1;
            return;
        }
        actor->anim_state = LICKER_ANIM_KD_BACK_GETUP;
        actor->routine_3 = 3;
        actor->ai_flags |= 2;
    case LICKER_LAB_KD_GETUP:
        if (skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), LICKER_SKEL_STEP_REV_SLOW) != 0) {
            actor->surface_state = 3;
            actor->col_flags &= BIT_MASK_7;
            licker_lab_damage_recover_select(actor);
        }
        return;
    }
}

void licker_lab_damage_flinch_heavy(LickerFlinchHeavyWork *actor, s32 anim_hdr, s32 anim_data) {

    LickerHeavyFlinchVec slide_ofs;

    if (actor->combat_flags & LICKER_COMBAT_FLG_FRONT_HIT) {
        switch (actor->routine.b.b3) {
        case LICKER_LAB_FLINCH_INIT:
            sndmgr_queue_actor_sfx(LICKER_SFX_DAMAGE, actor);
            licker_lab_spawn_damage_fx(actor, &((LickerHeavyHitFxParam *)k_licker_lab_hit_fx_param_tbl)[actor->hit_weapon_id], 1);
            actor->spd.vx = LICKER_FLINCH_VEL_X;
            actor->spd.vz = 0;
            actor->spd.vy = 0;
            actor_turn_toward_yaw(actor, F5_PTR_GET(actor->target, LickerHeavyFlinchTarget)->rot_y, ANGLE_11_25);
            actor->anim_state = LICKER_ANIM_FLINCH;
            actor->routine.b.b3 = 1;
            actor->ai_flags &= ~2;
        case LICKER_LAB_FLINCH_SLIDE:
            if (actor->spd.vx > 0) {
                actor->spd.vx -= 6;
            }
            camutil_rotate_vec_y(F5_PTR_GET(actor->target, LickerHeavyFlinchTarget)->rot_y, &actor->spd, &slide_ofs);
            actor->pos_x += slide_ofs.vx;
            actor->pos_z += slide_ofs.vz;
            actor->routine.b.b3 += skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), FX_QUARTER);
            break;
        case LICKER_LAB_FLINCH_RECOVER:
            if (actor->hp < 0) {
                actor->routine.w = RE2_RTN_DEAD_0;
            } else {
                goto recover_select;
            }
            break;
        }
    } else {
        switch (actor->routine.b.b3) {
        case LICKER_LAB_FLINCH_INIT:
            sndmgr_queue_actor_sfx(LICKER_SFX_DAMAGE, actor);
            licker_lab_spawn_damage_fx(actor, &((LickerHeavyHitFxParam *)k_licker_lab_hit_fx_param_tbl)[actor->hit_weapon_id], 0);
            actor->spd.vx = LICKER_FLINCH_VEL_X;
            actor->spd.vz = 0;
            actor->spd.vy = 0;
            actor_turn_toward_yaw(actor, F5_PTR_GET(actor->target, LickerHeavyFlinchTarget)->rot_y + ANGLE_180, ANGLE_11_25);
            actor->anim_state = LICKER_ANIM_FLINCH;
            actor->routine.b.b3 = 1;
            actor->ai_flags &= ~2;
        case LICKER_LAB_FLINCH_SLIDE:
            if (actor->spd.vx > 0) {
                actor->spd.vx -= 6;
            }
            camutil_rotate_vec_y(F5_PTR_GET(actor->target, LickerHeavyFlinchTarget)->rot_y, &actor->spd, &slide_ofs);
            actor->pos_x += slide_ofs.vx;
            actor->pos_z += slide_ofs.vz;
            actor->routine.b.b3 += skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), FX_QUARTER);
            break;
        case LICKER_LAB_FLINCH_RECOVER:
            if (actor->hp >= 0) {
                recover_select:
                licker_lab_damage_recover_select(actor);
            } else {
                actor->routine.w = RE2_RTN_DEAD_0;
            }
            break;
        }
    }
}

void licker_lab_damage_fall_ceiling(LickerCeilingFallWork *actor, s32 anim_hdr, s32 anim_data) {

    s32 pad[2];

    switch (actor->routine_3) {
    case LICKER_LAB_CFALL_INIT:
        actor->col_flags |= S8_SIGN_BIT;
        sndmgr_queue_actor_sfx(LICKER_SFX_DAMAGE, actor);
        licker_lab_spawn_damage_fx(actor, &((LickerCeilingHitFxParam *)k_licker_lab_hit_fx_param_tbl)[actor->hit_weapon_id], 0);
        actor->vel_z = 0;
        actor->vel_x = 0;
        actor->vel_y = 0;
        actor->anim_state.word = LICKER_ANIM_FALL_AIR;
        actor->ai_flags |= 2;
        actor->pos_y += LICKER_CFALL_DETACH_Y_OFS;
        actor->routine_3++;
    case LICKER_LAB_CFALL_AIRBORNE:
        skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), FX_ONE);
        actor->anim_state.parts.frame = 0;
        if (actor->pos_y < 0) {
            break;
        }
        actor->wall_attach_mode = 0;
        licker_lab_set_floor_hitboxes(actor);
        actor->anim_state.word = LICKER_ANIM_FALL_AIR;
        actor->be_flg &= ~BE_FLAG_DAMAGEABLE;
        actor->routine_3++;
    case LICKER_LAB_CFALL_IMPACT:
        actor->routine_3 += skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), FX_QUARTER);
        break;
    case LICKER_LAB_CFALL_CHECK_DEATH:
        if (actor->hp < 0) {
            actor->surface_state = 3;
            actor->col_flags &= BIT_MASK_7;
            actor->be_flg &= ~LICKER_BE_FLG_CLEAR_FALL;
            actor->routine_2++;
            break;
        }
        actor->anim_state.word = LICKER_ANIM_GETUP;
        actor->routine_3++;
    case LICKER_LAB_CFALL_GETUP:
        actor->routine_3 += skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), FX_ONE);
        break;
    case LICKER_LAB_CFALL_RECOVER:
        actor->surface_state = 3;
        actor->col_flags &= BIT_MASK_7;
        actor->be_flg &= ~LICKER_BE_FLG_CLEAR_FALL;
        licker_lab_damage_recover_select(actor);
        break;
    }
    if (actor->pos_y + actor->vel_y + LICKER_GRAVITY_CEIL < actor->floor_y) {
        actor->vel_y += LICKER_GRAVITY_FALL;
        actor->pos_y += actor->vel_y;
        actor->pos_x += actor->vel_x;
        actor->pos_z += actor->vel_z;
    } else {
        actor->pos_y = actor->floor_y;
    }
}

void licker_lab_select_death_reaction(void *actor) {

    if (((LickerDamageSelectWork *)actor)->wall_attach_mode != 0 || ((LickerDamageSelectWork *)actor)->pos_y < ((LickerDamageSelectWork *)actor)->ground_y) {
        ((LickerDamageSelectWork *)actor)->damage_react_id = 5;
        return;
    }
    if (actor_same_facing_hemi(actor, (s32 *)g_player_actor) & BYTE_MASK) {
        ((LickerDamageSelectWork *)actor)->damage_react_id = 1;
        return;
    }
    ((LickerDamageSelectWork *)actor)->damage_react_id = 0;
}

void licker_lab_die_dispatch(LickerDamageDispatchWork *actor, s32 anim_hdr, s32 anim_data) {

    u8 weapon_id;

    weapon_id = actor->routine_1;
    if (weapon_id != INVALID_IDX_U8) {
        actor->hit_weapon_id = weapon_id;
        actor->routine_1 = LICKER_RTN_HANDLED_U;
        F5_PTR_SET(actor->target, void, (s32 *)g_player_actor);
        actor_set_defeated_flag(actor);
        licker_lab_disable_part_hitboxes(actor);
        licker_lab_select_death_reaction(actor);
    }
    F5_FPTR_GET(k_licker_lab_die_state_tbl[actor->damage_react_id], LickerLabStateFn)(actor, anim_hdr, anim_data);
}

void licker_lab_die_front(LickerDieWork *actor) {

    switch (actor->routine_2) {
    case LICKER_LAB_DIE_FRONT_INIT:
        g_licker_lab_active_tongue_id = 0;
        sndmgr_queue_actor_sfx(LICKER_SFX_DEATH, actor);
        licker_lab_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_lab_hit_fx_param_tbl)[actor->hit_weapon_id], 0);
        actor->be_flg |= BE_FLAG_VISIBLE;
        actor->routine_2 += 1;
    case LICKER_LAB_DIE_FRONT_FALL:
        actor->routine_2 += em_util_step_anim_move_surface(actor, LICKER_ANIM_ID_DIE_FRONT, 0, 0);
        if (actor->body_height_ofs >= LICKER_DIE_FRONT_MIN_Y) {
            actor->body_height_ofs -= LICKER_DIE_FRONT_Y_STEP;
        }
        break;
    case LICKER_LAB_DIE_FRONT_TWITCH_INIT:
        actor->routine_2 += 1;
    case LICKER_LAB_DIE_FRONT_TWITCH:
        if (em_util_step_anim_secondary(actor, LICKER_ANIM_ID_DIE_TWITCH, LICKER_ANIM_BLEND_15, 0) != 0) {
            actor->corpse_done = 1;
            actor->routine_2 += 1;
        }
        break;
    case LICKER_LAB_DIE_FRONT_SETTLE:
    case LICKER_LAB_DIE_FRONT_DONE:
        break;
    }
}

void licker_lab_die_back(LickerDieWork *actor) {

    switch (actor->routine_2) {
    case LICKER_LAB_DIE_BACK_INIT:
        sndmgr_queue_actor_sfx(LICKER_SFX_DEATH, actor);
        licker_lab_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_lab_hit_fx_param_tbl)[actor->hit_weapon_id], 1);
        actor->be_flg |= BE_FLAG_VISIBLE;
        actor->routine_2 += 1;

    case LICKER_LAB_DIE_BACK_FALL:
        actor->routine_2 += em_util_step_anim_move_surface(actor, LICKER_ANIM_ID_DIE_BACK, LICKER_ANIM_BLEND_15, 0);
        if (actor->body_height_ofs < LICKER_DIE_BACK_MAX_Y) {
            actor->body_height_ofs += LICKER_DIE_BACK_Y_STEP;
            return;
        }
        return;
    case LICKER_LAB_DIE_BACK_DONE:
        actor->corpse_done = 1;
        actor->routine_2 += 1;
        break;
    }
}

void licker_lab_die_from_ceiling(void *actor, s32 anim_hdr, s32 anim_data) {

    switch (((LickerDieWork *)actor)->routine_2) {
    case LICKER_LAB_DIE_CEIL_FALL:
        licker_lab_damage_fall_ceiling(actor, anim_hdr, anim_data);
        break;
    case LICKER_LAB_DIE_CEIL_SFX:
        sndmgr_queue_actor_sfx(LICKER_SFX_DEATH, actor);
        ((LickerDieWork *)actor)->routine_2 += 1;
        break;
    case LICKER_LAB_DIE_CEIL_TWITCH:
        if (em_util_step_anim_secondary(actor, LICKER_ANIM_ID_DIE_TWITCH, LICKER_ANIM_BLEND_15, 0) != 0) {
            ((LickerDieWork *)actor)->corpse_done = 1;
            ((LickerDieWork *)actor)->routine_2 += 1;
        }
        break;
    }
}

void licker_lab_pl_attack_dispatch(LickerDamageDispatchWork *actor) {
    F5_FPTR_GET(k_licker_lab_pl_attack_tbl[actor->routine_1], LickerLabAttackFn)();
}

void licker_lab_spawn_esp_world(LickerEspActor *actor, s32 esp_id, s32 flags, s32 scale, s32 yaw, s32 part_idx, s32 local_ofs) {
    LickerEspPosVec sv;
    LickerEspPart *part;

    part = &F5_PTR_GET(actor->parts, LickerEspPart)[part_idx];
    gte_apply_matrix_sv_asm(part->world_mtx, F5_PTR(void, local_ofs), &sv);
    sv.vx += part->world_x;
    sv.vy += part->world_y;
    sv.vz += part->world_z;
    esp_spawn_basic((esp_id << 24) | (flags << 16) | scale, (s16)yaw, &k_gte_identity_mtx, &sv);
}

void licker_lab_spawn_esp_part(LickerEspActor *actor, s32 esp_id, s32 flags, s32 scale, s16 yaw, s32 part_idx, void *local_ofs) {
    esp_spawn_basic((esp_id << 24) | (flags << 16) | scale, yaw, F5_PTR_GET(actor->parts, LickerEspPart)[part_idx].world_mtx, local_ofs);
}

s16 licker_lab_calc_signed_angle_to_player(LickerAngleWork *actor) {

    s16 d;
    s16 r;
    d = (actor_atan2_xz(actor->x, actor->z, ((LickerAngleWork *)g_player_actor)->x, ((LickerAngleWork *)g_player_actor)->z) - actor->rot_y) & ANGLE_MASK;
    r = d;
    if (d > ANGLE_180) {
        r = d | LICKER_ANGLE_SIGN_EXT;
    }
    {
        s32 t;
        do {
            t = (s16)r;
        } while (0);
        return t;
    }
}
