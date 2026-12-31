/* enemies/licker/em_licker_damage.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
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
#define LICKER_ANIM_STEP_REV            RE2_BE4(0x00010100)
#define LICKER_ANIM_ID_TWITCH           0x0B
#define LICKER_ANIM_ID_VENT_EMERGE      0x0E
#define LICKER_ANIM_ID_DETACH           0x12
#define LICKER_ANIM_ID_LAND             0x13
#define LICKER_ANIM_ID_DIE_FRONT        0x1C
#define LICKER_ANIM_ID_DIE_BACK         0x1D
#define LICKER_ANIM_BLEND_15            0x0F
#define LICKER_ANIM_CMD_GETUP_BACK      RE2_BE4(0x05000F00)
#define LICKER_ANIM_CMD_FLINCH          RE2_BE4(0x08000300)
#define LICKER_ANIM_CMD_KDF             RE2_BE4(0x09000000)
#define LICKER_ANIM_CMD_KDB             RE2_BE4(0x0A000300)
#define LICKER_ANIM_CMD_DROP_FALL       RE2_BE4(0x13000000)
#define LICKER_ANIM_CMD_GLASS_FALL      RE2_BE4(0x13000F00)
#define LICKER_ANIM_CMD_RECOVER         RE2_BE4(0x16000000)
#define LICKER_ANIM_CMD_KDF_GETUP       RE2_BE4(0x16000300)
#define LICKER_ANIM_CMD_WALL_FALL_L     RE2_BE4(0x17000000)
#define LICKER_ANIM_CMD_WALL_FALL_R     RE2_BE4(0x18000000)
#define LICKER_ANIM_CMD_AIR_FALL        RE2_BE4(0x19000000)
#define LICKER_ANIM_CMD_CLIMB_FALL      RE2_BE4(0x22000000)
#define LICKER_RTN_CHASE                RE2_BE4(0x01050000)
#define LICKER_RTN_CEIL_ATTACK          RE2_BE4(0x010B0000)
#define LICKER_RTN_STALK                RE2_BE4(0x010C0000)
#define LICKER_RTN_SEARCH               RE2_BE4(0x010E0000)
#define LICKER_RTN_COMBAT_SELECT        RE2_BE4(0x010F0000)
#define LICKER_RTN_STRAFE               RE2_BE4(0x01130000)
#define LICKER_RTN_RUN_PURSUIT          RE2_BE4(0x01140000)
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
    u8 b[8];
} LickerHitFxParam;
typedef struct LickerDamageActor {
    u32 be_flg;
    Re2RoutineState routine;
    u8 pad_8[0x4];
    u8 actor_attr;
    u8 pad_d[0x1b];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_34[0x32];
    s16 cdir_y;
    u8 pad_68[0x8];
    RE2_PTR_CELL(void) surface_mtx;
    u8 pad_74[0xfc];
    s16 body_ofs_x;
    s16 body_ofs_z;
    u8 pad_174[0x36];
    u16 spawn_flg;
    u8 pad_1ac[0x34];
    Re2SVec vel;
    Re2RoutineState anim_cmd;
    u8 pad_1ec[0x6];
    s16 hp;
    s16 phase_timer;
    u8 pad_1f6[0x10];
    u8 wall_face_dir;
    u8 wall_move_dir;
    u8 pad_208[0x56];
    s16 ground_y;
    u8 pad_260[0xc];
    u16 hit_dir_flags;
    u8 damage_type;
    u8 invuln_flags;
    s16 script_trigger;
    u8 pad_272[0x1a];
    u32 dist_to_player;
    u8 pad_290[0x8];
    s32 saved_routine;
    u8 pad_29c[0x19];
    s8 alert_state;
    u8 pad_2b6[0x1];
    s8 blood_pool_flg;
    u8 pad_2b8[0x4];
    s32 wall_attach_flg;
    u8 pad_2c0[0x4];
    RE2_PTR_CELL(Re2Actor) target_actor;
    u16 licker_flags;
    u8 pad_2ca[0x1];
    u8 last_weapon_id;
    s8 stalk_timer;
    u8 pad_2cd[0x1];
    Re2I8 posture_mode;
    u8 pad_2cf[0x7];
    s16 shadow_ofs_y;
    u8 pad_2d8[0x8];
    s16 ceiling_floor_y;
} LickerDamageActor;

extern Re2GameState g_game_state;
extern Re2SVec k_licker_ceiling_drop_vec;
typedef s32 (*LickerDamageStateFn)(LickerDamageActor *, s32, s32);
typedef s32 (*LickerStateFn)(void *, s32, s32);
typedef s32 (*LickerPlAttackStateFn)(void *, s32, s32);
extern RE2_FPTR_CELL(LickerDamageStateFn) k_licker_damage_state_tbl[];
extern s32 g_licker_active_tongue_id;
extern RE2_FPTR_CELL(LickerStateFn) k_licker_ai_state_tbl[];
extern RE2_FPTR_CELL(LickerStateFn) k_licker_die_state_tbl[];
extern RE2_FPTR_CELL(LickerPlAttackStateFn) k_licker_pl_attack_state_tbl[];
extern s32 k_gte_identity_mtx;

extern void camutil_rotate_vec_y_mtx(s32, void *, Re2SVec *, Re2SVec *);
extern void em_util_turn_surface_to_pos(void *, void *, s16);
extern s32 em_util_approach_s32(s32 *, s32, s16);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_apply_local_vel_xz(LickerDamageActor *, s32);
extern void actor_extract_anim_root_delta(LickerDamageActor *, void *, void *, s32);
extern u32 sca_get_dominant_face(void *);
extern void actor_set_defeated_flag(void *);
extern void licker_disable_part_hitboxes(void *);
extern s32 esp_spawn_basic(u32, s16, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
void licker_select_damage_reaction(LickerDamageActor *actor);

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

void licker_state_scripted_drop(LickerDamageActor *actor, s32 anim_bank, s32 anim_data) {

    Re2SVec vec;

    switch (actor->routine.bytes.routine_2) {
    case LICKER_DROP_WAIT_TRIGGER:
        actor->anim_cmd.bytes.routine_1 = 0;
        em_util_step_anim_sec_move_xz(actor, 3, 0, 0);
        if (actor->script_trigger != 0) {
            actor->script_trigger = 0;
            actor->vel.vy = 0;
            actor->spawn_flg &= LICKER_SPAWN_CLEAR_CEIL;
            actor->routine.bytes.routine_2++;
        }
        break;
    case LICKER_DROP_DETACH_FALL:
        actor->vel.vy += LICKER_GRAVITY_DROP;
        actor->pos_y += actor->vel.vy;
        actor->routine.bytes.routine_2 += em_util_step_anim_secondary(actor, LICKER_ANIM_ID_DETACH, 0, 0);
        break;
    case LICKER_DROP_FLIP_ORIENT:
        vec = k_licker_ceiling_drop_vec;
        actor->pos_y += LICKER_DROP_FLIP_Y_OFS;
        camutil_rotate_vec_y_mtx(actor->cdir_y, RE2_PTR_GET(actor->surface_mtx, void), &vec, &vec);
        RE2_PTR_GET(g_game_state.cur_actor_ptr, Re2Actor)->rot_y.s = (actor_atan2_xz(0, 0, vec.vx, vec.vz) + ANGLE_22_5) & ANGLE_270;
        em_util_reset_local_rot_mtx(actor);
        actor->anim_cmd.word = LICKER_ANIM_CMD_DROP_FALL;
        actor->routine.bytes.routine_2++;
    case LICKER_DROP_FALL_TO_FLOOR:
        actor->anim_cmd.bytes.routine_1 = 0;
        actor->vel.vy += LICKER_GRAVITY_DROP;
        actor->pos_y += actor->vel.vy;
        skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), LICKER_ANIM_STEP_FAST);
        if (actor->pos_y + actor->vel.vy + LICKER_GRAVITY_DROP >= 0) {
            actor->posture_mode.u = 3;
            licker_set_floor_hitboxes(actor);
            actor->anim_cmd.bytes.routine_0 = 0;
            actor->be_flg &= ~BE_FLAG_DAMAGEABLE;
            actor->routine.bytes.routine_2++;
        }
        break;
    case LICKER_DROP_LAND_ANIM:
        actor->pos_y = 0;
        actor->routine.bytes.routine_2 += em_util_step_anim_secondary(actor, LICKER_ANIM_ID_LAND, 0, 0);
        break;
    case LICKER_DROP_IDLE_WAIT:
        em_util_step_anim_sec_move_xz(actor, 3, 3, 0);
        actor->posture_mode.u = 4;
        actor->licker_flags |= LICKER_FLAG_AIR;
        if (actor->script_trigger != 0) {
            actor->routine.word = LICKER_RTN_SEARCH;
        }
        break;
    }
}

void licker_state_glass_ambush(LickerDamageActor *actor, s32 anim_bank, s32 anim_data) {
    u16 next_spd_y;
    u8 step;

    step = actor->routine.bytes.routine_2;
    switch (step) {                              
    case LICKER_GLASS_WAIT_TRIGGER:
        actor->anim_cmd.bytes.routine_1 = 0;
        em_util_step_anim_sec_move_xz(actor, 3, 0, 0);
        if (actor->script_trigger != 0) {
            actor->anim_cmd.word = LICKER_ANIM_CMD_GLASS_FALL;
            actor->script_trigger = 0;
            actor->vel.vy = 0;
            actor->spawn_flg &= LICKER_SPAWN_CLEAR_CEIL;
            actor->routine.bytes.routine_2++;
            return;
        }
        return;
    case LICKER_GLASS_FALL:
        actor->anim_cmd.bytes.routine_1 = 0;
        next_spd_y = actor->vel.vy + LICKER_GRAVITY_DROP;
        actor->vel.vy = next_spd_y;
        actor->pos_y += (s16) next_spd_y;
        skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), LICKER_ANIM_STEP_FAST);
        if ((actor->pos_y + actor->vel.vy + LICKER_GRAVITY_DROP) >= 0) {
            actor->posture_mode.u = 3;
            sndmgr_queue_actor_sfx(LICKER_SFX_GLASS_LAND, actor);
            licker_set_floor_hitboxes(actor);
            actor->anim_cmd.bytes.routine_0 = 0;
            actor->be_flg &= ~BE_FLAG_DAMAGEABLE;
            actor->routine.bytes.routine_2++;
            return;
        }
        break;
    case LICKER_GLASS_LAND_ANIM:
        actor->pos_y = 0;
        actor->routine.bytes.routine_2 += em_util_step_anim_secondary(actor, LICKER_ANIM_ID_LAND, 0, 0);
        return;
    case LICKER_GLASS_IDLE_WAIT:
        em_util_step_anim_sec_move_xz(actor, 3, 3, 0);
        actor->posture_mode.u = 4;
        actor->licker_flags |= LICKER_FLAG_AIR;
        if (actor->script_trigger != 0) {
            actor->routine.word = LICKER_RTN_SEARCH;
        }
        break;
    }
}

void licker_state_scripted_crawl(Re2Actor *actor) {
    switch (actor->routine.bytes.routine_2) {
    case LICKER_CRAWL_WAIT_TRIGGER:
        actor->anim_state.sbytes.routine_1 = 0;
        actor->licker_flags |= LICKER_FLAG_CRAWL;
        em_util_step_anim_secondary(actor, 0, 0, 0);
        if (actor->path_flags != 0) {
            actor->path_flags = 0;
            actor->anim_state.bytes.routine_0 = INVALID_IDX_U8;
            actor->routine.bytes.routine_2++;
        }
        break;
    case LICKER_CRAWL_MOVE:
        em_util_step_anim_move_surface(actor, 0, 0, 0);
        if (actor->path_flags != 0) {
            actor->routine.bytes.routine_2++;
        }
        break;
    case LICKER_CRAWL_DONE:
        break;
    }
}

void licker_state_ceiling_stalk(LickerDamageActor *actor) {
    u8 step;

    step = actor->routine.bytes.routine_2;
    switch (step) {                              
    case LICKER_STALK_INIT:
        actor->anim_cmd.sbytes.routine_0 = 1;
        actor->phase_timer = 0;
        actor->stalk_timer = 0;
        actor->routine.bytes.routine_2++;
        
    case LICKER_STALK_TRACK:
        actor->phase_timer++;
        em_util_turn_surface_to_pos(actor, &RE2_PTR_GET(actor->target_actor, Re2Actor)->pos_x.w, LICKER_STALK_TURN_STEP);
        em_util_step_anim_move_surface(actor, 0, LICKER_ANIM_BLEND_15, 0);
        if ((actor->dist_to_player < LICKER_STALK_CLOSE_DIST) || (actor->phase_timer >= LICKER_STALK_MAX_TICKS)) {
            actor->alert_state = 2;
            actor->routine.s_word = LICKER_RTN_CEIL_ATTACK;
        }
        return;
    }
}

void licker_state_vent_emerge(LickerDamageActor *actor) {
    switch (actor->routine.bytes.routine_2) {
    case LICKER_VENT_WAIT_TRIGGER:
        actor->be_flg |= BE_FLAG_DAMAGEABLE;
        em_util_step_anim_secondary(actor, LICKER_ANIM_ID_VENT_EMERGE, 0, 0);
        actor->anim_cmd.bytes.routine_0 = 0;
        actor->anim_cmd.bytes.routine_1 = 0;
        if (actor->script_trigger != 0) {
            actor->routine.bytes.routine_2 += 1;
        }
        break;
    case LICKER_VENT_EMERGE_ANIM:
        if (actor->anim_cmd.bytes.routine_1 >= 5) {
            em_util_approach_s32(&actor->pos_y, 0, LICKER_VENT_Y_STEP);
        }
        if (em_util_step_anim_move_surface(actor, LICKER_ANIM_ID_VENT_EMERGE, 0, 0) != 0) {
            actor->routine.word = LICKER_RTN_CHASE;
            actor->be_flg &= ~BE_FLAG_DAMAGEABLE;
            actor->spawn_flg &= LICKER_SPAWN_CLEAR_VENT;
        }
        break;
    case LICKER_VENT_DONE:
        break;
    }
}

void licker_damage_dispatch(LickerDamageActor *actor, s32 anim_bank, s32 anim_data) {
    if (actor->routine.bytes.routine_1 != INVALID_IDX_U8) {
        if (((u32)anim_bank << 1) & 1U) {
            actor->routine.bytes.routine_1 = 0;
        }
        actor->last_weapon_id = actor->routine.bytes.routine_1;
        RE2_PTR_SET(actor->target_actor, Re2Actor, (Re2Actor *)g_player_actor);
        if (g_licker_active_tongue_id == actor->actor_attr) {
            g_licker_active_tongue_id = 0;
        }
        actor->alert_state = 2;
        actor->routine.bytes.routine_1 = INVALID_IDX_U8;
        licker_select_damage_reaction(actor);
        if (actor->damage_type != 0) {
            actor->be_flg &= ~LICKER_BE_DAMAGE_CLEAR;
            actor->licker_flags &= LICKER_FLAG_DAMAGE_CLEAR;
        }
    }
    RE2_FPTR_GET(k_licker_damage_state_tbl[actor->damage_type], LickerDamageStateFn)(actor, anim_bank, anim_data);
}

void licker_select_damage_reaction(LickerDamageActor *actor) {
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
    dir = actor_same_facing_hemi(actor, RE2_PTR_GET(actor->target_actor, void)) & BYTE_MASK;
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

void licker_damage_recover_select(LickerDamageActor *actor) {
    if (actor->dist_to_player < LICKER_STALK_CLOSE_DIST) {
        if (actor_calc_turn_step_xz(RE2_PTR_GET(actor->target_actor, Re2Actor), actor->pos_x, actor->pos_z, LICKER_RECOVER_TURN_NEAR) == 0) {
            actor->routine.s_word = LICKER_RTN_STRAFE;
            actor->licker_flags |= LICKER_FLAG_COMBAT_LOCK;
        } else if (actor_rand_u8() & 1) {
            actor->routine.s_word = LICKER_RTN_STALK;
        } else {
            actor->routine.s_word = LICKER_RTN_COMBAT_SELECT;
        }
    } else {
        if (actor_calc_turn_step_xz(RE2_PTR_GET(actor->target_actor, Re2Actor), actor->pos_x, actor->pos_z, LICKER_RECOVER_TURN_FAR) == 0) {
            actor->routine.s_word = LICKER_RTN_RUN_PURSUIT;
        } else {
            actor->routine.s_word = LICKER_RTN_STALK;
        }
    }
}

void licker_damage_super_armor(LickerDamageActor *actor, s32 anim_bank, s32 anim_data) {
    if (actor->hp >= 0) {
        actor->routine.s_word = actor->saved_routine;
        sndmgr_queue_actor_sfx(LICKER_SFX_HURT, actor);
        licker_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 0);
        if (actor->routine.bytes.routine_1 != INVALID_IDX_U8) {
            actor->licker_flags |= LICKER_FLAG_COMBAT_LOCK;
            RE2_FPTR_GET(k_licker_ai_state_tbl[actor->routine.bytes.routine_1], LickerStateFn)(actor, anim_bank, anim_data);
            actor->licker_flags &= LICKER_FLAG_CLEAR_LOCK;
        }
    } else {
        actor->routine.s_word = RE2_RTN_DEAD_0;
    }
}

void licker_damage_flinch_light(LickerDamageActor *actor, s32 anim_bank, s32 anim_data) {
    Re2SVec sv;

    if (actor->hit_dir_flags & LICKER_HIT_DIR_FRONT) {
        switch (actor->routine.bytes.routine_3) {
        case LICKER_FLINCH_INIT:
            sndmgr_queue_actor_sfx(LICKER_SFX_HURT, actor);
            licker_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 1);
            actor->vel.vx = LICKER_FLINCH_INIT_SPD;
            actor->vel.vz = 0;
            actor->vel.vy = 0;
            actor_turn_toward_yaw(actor, RE2_PTR_GET(actor->target_actor, Re2Actor)->rot_y.s, LICKER_FLINCH_TURN_STEP);
            actor->anim_cmd.s_word = LICKER_ANIM_CMD_FLINCH;
            actor->routine.bytes.routine_3 = 1;
            actor->licker_flags &= ~LICKER_FLAG_AIR;
        case LICKER_FLINCH_SLIDE:
            if (actor->vel.vx > 0) {
                actor->vel.vx -= LICKER_FLINCH_DECEL;
            }
            camutil_rotate_vec_y(RE2_PTR_GET(actor->target_actor, Re2Actor)->rot_y.s, &actor->vel.vx, &sv);
            actor->pos_x += sv.vx;
            actor->pos_z += sv.vz;
            actor->routine.bytes.routine_3 += skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), LICKER_ANIM_STEP_QUARTER);
            break;
        case LICKER_FLINCH_DONE:
            if (actor->hp >= 0) {
                licker_damage_recover_select(actor);
            } else {
                actor->routine.s_word = RE2_RTN_DEAD_0;
            }
            break;
        }
    } else {
        switch (actor->routine.bytes.routine_3) {
        case LICKER_FLINCH_INIT:
            sndmgr_queue_actor_sfx(LICKER_SFX_HURT, actor);
            licker_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 0);
            actor->vel.vx = LICKER_FLINCH_INIT_SPD;
            actor->vel.vz = 0;
            actor->vel.vy = 0;
            actor_turn_toward_yaw(actor, (s16)(RE2_PTR_GET(actor->target_actor, Re2Actor)->rot_y.s + ANGLE_180), LICKER_FLINCH_TURN_STEP);
            actor->anim_cmd.s_word = LICKER_ANIM_CMD_FLINCH;
            actor->routine.bytes.routine_3 = 1;
            actor->licker_flags &= ~LICKER_FLAG_AIR;
        case LICKER_FLINCH_SLIDE:
            if (actor->vel.vx > 0) {
                actor->vel.vx -= LICKER_FLINCH_DECEL;
            }
            camutil_rotate_vec_y(RE2_PTR_GET(actor->target_actor, Re2Actor)->rot_y.s, &actor->vel.vx, &sv);
            actor->pos_x += sv.vx;
            actor->pos_z += sv.vz;
            actor->routine.bytes.routine_3 += skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), LICKER_ANIM_STEP_QUARTER);
            break;
        case LICKER_FLINCH_DONE:
            if (actor->hp >= 0) {
                licker_damage_recover_select(actor);
            } else {
                actor->routine.s_word = RE2_RTN_DEAD_0;
            }
            break;
        }
    }
}

void licker_damage_fall_from_wall(LickerDamageActor *actor, s32 anim_bank, s32 anim_data) {
    s32 pad[2];
    u8 dir;

    switch (actor->routine.bytes.routine_3) {
    case LICKER_WALL_FALL_INIT:
        actor->invuln_flags |= LICKER_INVULN_LOCK_BIT;
        sndmgr_queue_actor_sfx(LICKER_SFX_HURT, actor);
        licker_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 0);
        actor->vel.vz = 0;
        actor->vel.vx = 0;
        actor->vel.vy = 0;
        switch (actor->wall_move_dir) {
        case DIR_EAST:
            actor->vel.vx = LICKER_WALL_FALL_SPD;
            break;
        case DIR_SOUTH:
            actor->vel.vz = -LICKER_WALL_FALL_SPD;
            break;
        case DIR_WEST:
            actor->vel.vx = -LICKER_WALL_FALL_SPD;
            break;
        case DIR_NORTH:
            actor->vel.vz = LICKER_WALL_FALL_SPD;
            break;
        }
        dir = 4;
        if (actor->wall_face_dir != 0) {
            dir = actor->wall_face_dir;
        }
        if ((s32)actor->wall_move_dir - (s32)dir < 0) {
            actor->anim_cmd.s_word = LICKER_ANIM_CMD_WALL_FALL_L;
        } else {
            actor->anim_cmd.s_word = LICKER_ANIM_CMD_WALL_FALL_R;
        }
        actor->routine.bytes.routine_3 = 1;
        actor->phase_timer = 4;
        actor->licker_flags |= LICKER_FLAG_AIR;
        goto do_anim;
    case LICKER_WALL_FALL_FLIP_FLOOR:
        actor->pos_y += LICKER_WALL_FALL_Y_OFS;
        actor->cdir_y = (actor->wall_face_dir << 10) - ANGLE_180;
        em_util_reset_local_rot_mtx(actor);
        actor->routine.bytes.routine_3++;
    case LICKER_WALL_FALL_DESCEND:
        actor->anim_cmd.s_word = LICKER_ANIM_CMD_AIR_FALL;
        skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), LICKER_ANIM_STEP_QUARTER);
        if (actor->pos_y >= 0) {
            actor->wall_attach_flg = 0;
            licker_set_floor_hitboxes(actor);
            actor->anim_cmd.s_word = LICKER_ANIM_CMD_AIR_FALL;
            actor->be_flg &= ~BE_FLAG_DAMAGEABLE;
            actor->routine.bytes.routine_3++;
            goto do_anim;
        }
        break;
    case LICKER_WALL_FALL_CHECK_HP:
        if (actor->hp < 0) {
            actor->posture_mode.s = 3;
            actor->invuln_flags &= ~LICKER_INVULN_LOCK_BIT;
            actor->be_flg &= ~LICKER_BE_FALL_CLEAR;
            actor->routine.bytes.routine_2++;
        } else {
            actor->anim_cmd.s_word = LICKER_ANIM_CMD_RECOVER;
            actor->routine.bytes.routine_3++;
            goto do_anim;
        }
        break;
    case LICKER_WALL_FALL_DETACH_ANIM:
    case LICKER_WALL_FALL_LAND_ANIM:
    case LICKER_WALL_FALL_RECOVER_ANIM:
    do_anim:
        actor->routine.bytes.routine_3 += skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), FX_ONE);
        break;
    case LICKER_WALL_FALL_DONE:
        actor->posture_mode.s = 3;
        actor->invuln_flags &= ~LICKER_INVULN_LOCK_BIT;
        actor->be_flg &= ~LICKER_BE_FALL_CLEAR;
        licker_damage_recover_select(actor);
        break;
    }
    if (actor->pos_y + actor->vel.vy + LICKER_GRAVITY_DROP < 0) {
        actor->vel.vy += LICKER_GRAVITY_FALL;
        actor->pos_y += actor->vel.vy;
        actor->pos_x += actor->vel.vx;
        actor->pos_z += actor->vel.vz;
    } else {
        actor->pos_y = 0;
    }
}

void licker_damage_knockdown_front(LickerDamageActor *actor, s32 anim_bank, s32 anim_data) {
    s32 pad[8];
    switch (actor->routine.bytes.routine_3) {
    case LICKER_KDF_INIT:
        actor->invuln_flags |= LICKER_INVULN_LOCK_BIT;
        sndmgr_queue_actor_sfx(LICKER_SFX_HURT, actor);
        licker_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 0);
        actor->vel.vx = LICKER_KDF_SLIDE_SPD;
        actor->vel.vz = 0;
        actor->vel.vy = 0;
        camutil_rotate_vec_y(RE2_PTR_GET(actor->target_actor, Re2Actor)->rot_y.s, &actor->vel, &actor->vel);
        actor_turn_toward_yaw(actor, RE2_PTR_GET(actor->target_actor, Re2Actor)->rot_y.s + ANGLE_180, LICKER_FLINCH_TURN_STEP);
        actor->phase_timer = actor_rand_u8() & LICKER_KDF_WAIT_MASK;
        actor->body_ofs_x = LICKER_KDF_BODY_OFS_X;
        actor->body_ofs_z = 0;
        actor->anim_cmd.s_word = LICKER_ANIM_CMD_KDF;
        actor->routine.bytes.routine_3 = 1;
        actor->licker_flags |= LICKER_FLAG_AIR;
    case LICKER_KDF_FALL_SLIDE:
        actor->routine.bytes.routine_3 += skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), FX_ONE);
        if (actor->shadow_ofs_y >= LICKER_KDF_SHADOW_MIN) {
            actor->shadow_ofs_y -= LICKER_KDF_SHADOW_DOWN_STEP;
        }
        actor->posture_mode.u = 3;
        actor->pos_x += actor->vel.vx;
        actor->pos_z += actor->vel.vz;
        break;
    case LICKER_KDF_DOWN_WAIT:
        if (actor->hp < 0) {
            actor->routine.bytes.routine_3 = 0;
            actor->routine.bytes.routine_2++;
            return;
        }
        if (--actor->phase_timer <= 0) {
            actor->anim_cmd.s_word = LICKER_ANIM_CMD_KDF_GETUP;
            actor->phase_timer = 0;
            actor->routine.bytes.routine_3 = 3;
        }
        break;
    case LICKER_KDF_GETUP:
        actor->phase_timer++;
        if (actor->shadow_ofs_y < LICKER_KDF_SHADOW_REST) {
            actor->shadow_ofs_y += LICKER_KDF_SHADOW_UP_STEP;
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), LICKER_ANIM_STEP_QUARTER) != 0) {
            actor->shadow_ofs_y = LICKER_KDF_SHADOW_REST;
            actor->posture_mode.u = 3;
            actor->invuln_flags &= ~LICKER_INVULN_LOCK_BIT;
            licker_damage_recover_select(actor);
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
}

void licker_damage_knockdown_back(LickerDamageActor *actor, s32 anim_bank, s32 anim_data) {
    u8 step;
    Re2SVec *vel_ptr;
    Re2SVec *slide_vel_ptr;

    step = actor->routine.bytes.routine_3;
    switch (step) {
    case LICKER_KDB_INIT:
        actor->invuln_flags |= LICKER_INVULN_LOCK_BIT;
        sndmgr_queue_actor_sfx(LICKER_SFX_HURT, actor);
        licker_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 1);
        vel_ptr = &actor->vel;
        actor->vel.vx = LICKER_KDB_INIT_SPD;
        actor->vel.vz = 0;
        actor->vel.vy = 0;
        camutil_rotate_vec_y(RE2_PTR_GET(actor->target_actor, Re2Actor)->rot_y.s, vel_ptr, vel_ptr);
        actor_turn_toward_yaw(actor, RE2_PTR_GET(actor->target_actor, Re2Actor)->rot_y.s, LICKER_FLINCH_TURN_STEP);
        actor->phase_timer = 0;
        actor->anim_cmd.s_word = LICKER_ANIM_CMD_KDB;
        actor->routine.bytes.routine_3 = 1U;
        actor->licker_flags |= LICKER_FLAG_AIR;
    case LICKER_KDB_FALL_SLIDE:
        actor->routine.bytes.routine_3 += skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), LICKER_ANIM_STEP_QUARTER);
        actor->phase_timer += 1;
        if (actor->phase_timer == 4) {
            slide_vel_ptr = &actor->vel;
            actor->vel.vx = LICKER_KDB_MID_SPD;
            actor->vel.vz = 0;
            actor->vel.vy = 0;
            camutil_rotate_vec_y(RE2_PTR_GET(actor->target_actor, Re2Actor)->rot_y.s, slide_vel_ptr, slide_vel_ptr);
        }
        actor->pos_x += actor->vel.vx;
        actor->pos_z += actor->vel.vz;
        return;
    case LICKER_KDB_CHECK_HP:
        if (actor->hp < 0) {
            actor->routine.bytes.routine_3 = 0U;
            actor->routine.bytes.routine_2++;
            return;
        }
        actor->anim_cmd.s_word = LICKER_ANIM_CMD_GETUP_BACK;
        actor->routine.bytes.routine_3 = 3U;
        actor->licker_flags |= LICKER_FLAG_AIR;
    case LICKER_KDB_GETUP:
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), LICKER_ANIM_STEP_REV) != 0) {
            actor->posture_mode.u = 3;
            actor->invuln_flags &= LICKER_INVULN_UNLOCK_MASK;
            licker_damage_recover_select(actor);
        }
        return;
    }
}

void licker_damage_fall_climb(LickerDamageActor *actor, s32 anim_bank, s32 anim_data) {
    s32 pad[2];
    s32 y;

    switch (actor->routine.bytes.routine_3) {
    case LICKER_CLIMB_FALL_INIT:
        actor->invuln_flags |= LICKER_INVULN_LOCK_BIT;
        sndmgr_queue_actor_sfx(LICKER_SFX_HURT, actor);
        licker_spawn_damage_fx(actor, ((s32 (*)[2])k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 0);
        actor->anim_cmd.s_word = LICKER_ANIM_CMD_CLIMB_FALL;
        actor->routine.bytes.routine_3 = 1;
        actor->vel.vz = 0;
        actor->vel.vx = 0;
        actor->vel.vy = 0;
        actor->phase_timer = 4;
        actor->licker_flags |= LICKER_FLAG_AIR;
    case LICKER_CLIMB_FALL_DETACH_ANIM:
        actor->routine.bytes.routine_3 += skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), FX_ONE);
        if (actor->anim_cmd.bytes.routine_1 < 6) {
            actor->vel.vy = 0;
        }
        break;
    case LICKER_CLIMB_FALL_PUSH_OFF:
        actor->pos_y += LICKER_WALL_FALL_Y_OFS;
        switch (sca_get_dominant_face(RE2_PTR_GET(actor->surface_mtx, void))) {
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
        actor->routine.bytes.routine_3++;
    case LICKER_CLIMB_FALL_DESCEND:
        actor->anim_cmd.s_word = LICKER_ANIM_CMD_AIR_FALL;
        skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), LICKER_ANIM_STEP_QUARTER);
        if (actor->pos_y >= 0) {
            actor->wall_attach_flg = 0;
            licker_set_floor_hitboxes(actor);
            actor->anim_cmd.s_word = LICKER_ANIM_CMD_AIR_FALL;
            actor->be_flg &= ~BE_FLAG_DAMAGEABLE;
            actor->routine.bytes.routine_3++;
            goto do_anim;
        }
        break;
    case LICKER_CLIMB_FALL_CHECK_HP:
        if (actor->hp < 0) {
            actor->posture_mode.s = 3;
            actor->invuln_flags &= LICKER_INVULN_UNLOCK_MASK;
            actor->be_flg &= ~LICKER_BE_FALL_CLEAR;
            actor->routine.bytes.routine_2++;
            break;
        } else {
            actor->anim_cmd.s_word = LICKER_ANIM_CMD_RECOVER;
            actor->routine.bytes.routine_3++;
        }
    case LICKER_CLIMB_FALL_LAND_ANIM:
    case LICKER_CLIMB_FALL_RECOVER_ANIM:
    do_anim:
        actor->routine.bytes.routine_3 += skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), FX_ONE);
        break;
    case LICKER_CLIMB_FALL_DONE:
        actor->posture_mode.s = 3;
        actor->invuln_flags &= LICKER_INVULN_UNLOCK_MASK;
        actor->be_flg &= ~LICKER_BE_FALL_CLEAR;
        licker_damage_recover_select(actor);
        break;
    }
    y = actor->pos_y + actor->vel.vy;
    if (y + LICKER_GRAVITY_DROP < 0) {
        actor->pos_y = y;
        actor->pos_x += actor->vel.vx;
        actor->pos_z += actor->vel.vz;
        actor->vel.vy += LICKER_GRAVITY_FALL;
    } else {
        actor->pos_y = actor->ground_y;
    }
}

void licker_damage_flinch_heavy(LickerDamageActor *actor, s32 anim_bank, s32 anim_data) {
    Re2SVec sv;

    if (actor->hit_dir_flags & LICKER_HIT_DIR_FRONT) {
        switch (actor->routine.bytes.routine_3) {
        case LICKER_FLINCH_INIT:
            sndmgr_queue_actor_sfx(LICKER_SFX_HURT, actor);
            licker_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 1);
            actor->vel.vx = LICKER_FLINCH_INIT_SPD;
            actor->vel.vz = 0;
            actor->vel.vy = 0;
            actor_turn_toward_yaw(actor, RE2_PTR_GET(actor->target_actor, Re2Actor)->rot_y.s, LICKER_FLINCH_TURN_STEP);
            actor->anim_cmd.s_word = LICKER_ANIM_CMD_FLINCH;
            actor->routine.bytes.routine_3 = 1;
            actor->licker_flags &= ~LICKER_FLAG_AIR;
        case LICKER_FLINCH_SLIDE:
            if (actor->vel.vx > 0) {
                actor->vel.vx -= LICKER_FLINCH_DECEL;
            }
            camutil_rotate_vec_y(RE2_PTR_GET(actor->target_actor, Re2Actor)->rot_y.s, &actor->vel.vx, &sv);
            actor->pos_x += sv.vx;
            actor->pos_z += sv.vz;
            actor->routine.bytes.routine_3 += skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), LICKER_ANIM_STEP_QUARTER);
            break;
        case LICKER_FLINCH_DONE:
            if (actor->hp >= 0) {
                licker_damage_recover_select(actor);
            } else {
                actor->routine.s_word = RE2_RTN_DEAD_0;
            }
            break;
        }
    } else {
        switch (actor->routine.bytes.routine_3) {
        case LICKER_FLINCH_INIT:
            sndmgr_queue_actor_sfx(LICKER_SFX_HURT, actor);
            licker_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 0);
            actor->vel.vx = LICKER_FLINCH_INIT_SPD;
            actor->vel.vz = 0;
            actor->vel.vy = 0;
            actor_turn_toward_yaw(actor, (s16)(RE2_PTR_GET(actor->target_actor, Re2Actor)->rot_y.s + ANGLE_180), LICKER_FLINCH_TURN_STEP);
            actor->anim_cmd.s_word = LICKER_ANIM_CMD_FLINCH;
            actor->routine.bytes.routine_3 = 1;
            actor->licker_flags &= ~LICKER_FLAG_AIR;
        case LICKER_FLINCH_SLIDE:
            if (actor->vel.vx > 0) {
                actor->vel.vx -= LICKER_FLINCH_DECEL;
            }
            camutil_rotate_vec_y(RE2_PTR_GET(actor->target_actor, Re2Actor)->rot_y.s, &actor->vel.vx, &sv);
            actor->pos_x += sv.vx;
            actor->pos_z += sv.vz;
            actor->routine.bytes.routine_3 += skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), LICKER_ANIM_STEP_QUARTER);
            break;
        case LICKER_FLINCH_DONE:
            if (actor->hp >= 0) {
                licker_damage_recover_select(actor);
            } else {
                actor->routine.s_word = RE2_RTN_DEAD_0;
            }
            break;
        }
    }
}

void licker_damage_fall_ceiling(LickerDamageActor *actor, s32 anim_bank, s32 anim_data) {
    s32 pad[2];

    switch (actor->routine.bytes.routine_3) {
    case LICKER_CEIL_FALL_INIT:
        actor->invuln_flags |= LICKER_INVULN_LOCK_BIT;
        sndmgr_queue_actor_sfx(LICKER_SFX_HURT, actor);
        licker_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 0);
        actor->vel.vz = 0;
        actor->vel.vx = 0;
        actor->vel.vy = 0;
        actor->licker_flags |= LICKER_FLAG_AIR;
        actor->anim_cmd.s_word = LICKER_ANIM_CMD_AIR_FALL;
        actor->pos_y += LICKER_CEIL_FALL_Y_OFS;
        actor->routine.bytes.routine_3++;
    case LICKER_CEIL_FALL_DESCEND:
        skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), FX_ONE);
        actor->anim_cmd.sbytes.routine_1 = 0;
        if (actor->pos_y < actor->ceiling_floor_y) {
            break;
        }
        actor->wall_attach_flg = 0;
        licker_set_floor_hitboxes(actor);
        actor->anim_cmd.s_word = LICKER_ANIM_CMD_AIR_FALL;
        actor->be_flg &= ~BE_FLAG_DAMAGEABLE;
        actor->routine.bytes.routine_3++;
    case LICKER_CEIL_FALL_LAND_ANIM:
        actor->routine.bytes.routine_3 += skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), LICKER_ANIM_STEP_QUARTER);
        break;
    case LICKER_CEIL_FALL_CHECK_HP:
        if (actor->hp < 0) {
            actor->posture_mode.s = 3;
            actor->invuln_flags &= ~LICKER_INVULN_LOCK_BIT;
            actor->be_flg &= ~LICKER_BE_FALL_CLEAR;
            actor->routine.bytes.routine_2++;
            break;
        }
        actor->anim_cmd.s_word = LICKER_ANIM_CMD_RECOVER;
        actor->routine.bytes.routine_3++;
    case LICKER_CEIL_FALL_RECOVER_ANIM:
        actor->routine.bytes.routine_3 += skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), FX_ONE);
        break;
    case LICKER_CEIL_FALL_DONE:
        actor->posture_mode.s = 3;
        actor->invuln_flags &= ~LICKER_INVULN_LOCK_BIT;
        actor->be_flg &= ~LICKER_BE_FALL_CLEAR;
        licker_damage_recover_select(actor);
        break;
    }

    if (actor->pos_y + actor->vel.vy + LICKER_GRAVITY_DROP < actor->ceiling_floor_y) {
        actor->vel.vy += LICKER_GRAVITY_FALL;
        actor->pos_y += actor->vel.vy;
        actor->pos_x += actor->vel.vx;
        actor->pos_z += actor->vel.vz;
    } else {
        actor->pos_y = actor->ceiling_floor_y;
    }
}

void licker_select_death_reaction(LickerDamageActor *actor) {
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

void licker_die_dispatch(LickerDamageActor *actor, s32 anim_bank, s32 anim_data) {
    u8 weapon_id;

    weapon_id = actor->routine.bytes.routine_1;
    if (weapon_id != INVALID_IDX_U8) {
        actor->last_weapon_id = weapon_id;
        actor->routine.bytes.routine_1 = BYTE_MASK_U;
        RE2_PTR_SET(actor->target_actor, Re2Actor, (Re2Actor *)g_player_actor);
        actor_set_defeated_flag(actor);
        licker_disable_part_hitboxes(actor);
        licker_select_death_reaction(actor);
    }
    RE2_FPTR_GET(k_licker_die_state_tbl[actor->damage_type], LickerStateFn)(actor, anim_bank, anim_data);
}

void licker_die_front(LickerDamageActor *actor) {
    switch (actor->routine.bytes.routine_2) {
    case LICKER_DIE_FRONT_INIT:
        sndmgr_queue_actor_sfx(LICKER_SFX_DIE, actor);
        licker_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 0);
        actor->be_flg |= BE_FLAG_VISIBLE;
        actor->routine.bytes.routine_2 += 1;

    case LICKER_DIE_FRONT_COLLAPSE:
        actor->routine.bytes.routine_2 += em_util_step_anim_move_surface(actor, LICKER_ANIM_ID_DIE_FRONT, 0, 0);
        if (actor->shadow_ofs_y >= LICKER_DIE_FRONT_SHADOW_MIN) {
            actor->shadow_ofs_y -= LICKER_DIE_FRONT_SHADOW_STEP;
            return;
        }
        return;
    case LICKER_DIE_FRONT_SETTLE_PREP:
        actor->routine.bytes.routine_2 += 1;

    case LICKER_DIE_FRONT_TWITCH_ANIM:
        if (em_util_step_anim_secondary(actor, LICKER_ANIM_ID_TWITCH, LICKER_ANIM_BLEND_15, 0) != 0) {
            actor->blood_pool_flg = 1;
            actor->routine.bytes.routine_2 += 1;
        }
        break;
    case LICKER_DIE_FRONT_BLOOD_POOL:
    case LICKER_DIE_FRONT_DONE:
        break;
    }
}

void licker_die_back(LickerDamageActor *actor) {
    u8 step;

    step = actor->routine.bytes.routine_2;
    switch (step) {                              
    case LICKER_DIE_BACK_INIT:
        sndmgr_queue_actor_sfx(LICKER_SFX_DIE, actor);
        licker_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 1);
        actor->be_flg |= BE_FLAG_VISIBLE;
        actor->routine.bytes.routine_2++;
        
    case LICKER_DIE_BACK_COLLAPSE:
        actor->routine.bytes.routine_2 += em_util_step_anim_move_surface(actor, LICKER_ANIM_ID_DIE_BACK, LICKER_ANIM_BLEND_15, 0);
        if (actor->shadow_ofs_y < LICKER_DIE_BACK_SHADOW_MAX) {
            actor->shadow_ofs_y += LICKER_DIE_BACK_SHADOW_STEP;
            return;
        }
        return;
    case LICKER_DIE_BACK_BLOOD_POOL:
        actor->blood_pool_flg = 1;
        actor->routine.bytes.routine_2++;
        break;
    }
}

void licker_die_from_wall(LickerDamageActor *actor, s32 anim_bank, s32 anim_data) {
    switch (actor->routine.bytes.routine_2) {
    case LICKER_DIE_FALL_DESCEND:
        licker_damage_fall_from_wall(actor, anim_bank, anim_data);
        break;
    case LICKER_DIE_FALL_SFX:
        sndmgr_queue_actor_sfx(LICKER_SFX_DIE, actor);
        actor->routine.bytes.routine_2++;
        break;
    case LICKER_DIE_FALL_TWITCH:
        if (em_util_step_anim_secondary(actor, LICKER_ANIM_ID_TWITCH, LICKER_ANIM_BLEND_15, 0) != 0) {
            actor->blood_pool_flg = 1;
            actor->routine.bytes.routine_2++;
        }
        break;
    }
}

void licker_die_in_air(LickerDamageActor *actor) {
    switch (actor->routine.bytes.routine_2) {
    case LICKER_DIE_AIR_INIT:
        em_util_reset_local_rot_mtx(actor);
        sndmgr_queue_actor_sfx(LICKER_SFX_DIE, actor);
        licker_spawn_damage_fx(actor, &((LickerHitFxParam *)k_licker_hit_fx_param_tbl)[actor->last_weapon_id], 0);
        actor->anim_cmd.sbytes.routine_0 = 0;
        actor->routine.bytes.routine_2++;
    case LICKER_DIE_AIR_FALL_ANIM:
        actor->routine.bytes.routine_2 += em_util_step_anim_secondary(actor, 9, 0, 0);
        break;
    case LICKER_DIE_AIR_SETTLE:
        actor->routine.bytes.routine_2++;
        break;
    case LICKER_DIE_AIR_TWITCH:
        if (em_util_step_anim_secondary(actor, LICKER_ANIM_ID_TWITCH, LICKER_ANIM_BLEND_15, 0) != 0) {
            actor->blood_pool_flg = 1;
            actor->routine.bytes.routine_2++;
        }
        break;
    }
}

void licker_die_from_climb(LickerDamageActor *actor, s32 anim_bank, s32 anim_data) {
    switch (actor->routine.bytes.routine_2) {
    case LICKER_DIE_FALL_DESCEND:
        licker_damage_fall_climb(actor, anim_bank, anim_data);
        break;
    case LICKER_DIE_FALL_SFX:
        sndmgr_queue_actor_sfx(LICKER_SFX_DIE, actor);
        actor->routine.bytes.routine_2++;
        break;
    case LICKER_DIE_FALL_TWITCH:
        if (em_util_step_anim_secondary(actor, LICKER_ANIM_ID_TWITCH, LICKER_ANIM_BLEND_15, 0) != 0) {
            actor->blood_pool_flg = 1;
            actor->routine.bytes.routine_2++;
        }
        break;
    }
}

void licker_noop_a(void) {

}

void licker_noop_b(void) {

}

void licker_pl_attack_dispatch(LickerDamageActor *actor, s32 anim_bank, s32 anim_data) {
    RE2_FPTR_GET(k_licker_pl_attack_state_tbl[actor->routine.bytes.routine_1], LickerPlAttackStateFn)(actor, anim_bank, anim_data);
}

void licker_die_from_ceiling(LickerDamageActor *actor, s32 anim_bank, s32 anim_data) {
    switch (actor->routine.bytes.routine_2) {
    case LICKER_DIE_FALL_DESCEND:
        licker_damage_fall_ceiling(actor, anim_bank, anim_data);
        break;
    case LICKER_DIE_FALL_SFX:
        sndmgr_queue_actor_sfx(LICKER_SFX_DIE, actor);
        actor->routine.bytes.routine_2 += 1;
        break;
    case LICKER_DIE_FALL_TWITCH:
        if (em_util_step_anim_secondary(actor, LICKER_ANIM_ID_TWITCH, LICKER_ANIM_BLEND_15, 0) != 0) {
            actor->blood_pool_flg = 1;
            actor->routine.bytes.routine_2 += 1;
        }
        break;
    }
}

void licker_spawn_esp_world(Re2Actor *actor, s32 esp_id, s32 esp_sub, s32 esp_flags, s32 esp_param, s32 part_idx, s32 local_ofs) {
    Re2SVec sv;
    Re2PartsWork *part;

    part = &RE2_PTR_GET(actor->parts, Re2PartsWork)[part_idx];
    gte_apply_matrix_sv_asm(part->world_mtx, RE2_PTR(void, local_ofs), &sv);
    sv.vx += part->world_x.s.lo;
    sv.vy += part->world_y.s.lo;
    sv.vz += part->world_z.s.lo;
    esp_spawn_basic((esp_id << LICKER_ESP_ID_SHIFT) | (esp_sub << LICKER_ESP_SUB_SHIFT) | esp_flags, (s16) esp_param, &k_gte_identity_mtx, &sv);
}

void licker_spawn_esp_part(Re2Actor *actor, s32 esp_id, s32 esp_sub, s32 esp_flags, s16 esp_param, s32 part_idx, void *local_ofs) {
    esp_spawn_basic((esp_id << LICKER_ESP_ID_SHIFT) | (esp_sub << LICKER_ESP_SUB_SHIFT) | esp_flags, esp_param, RE2_PTR_GET(actor->parts, Re2PartsWork)[part_idx].world_mtx, local_ofs);
}

RE2_RET_ABI(s32, s16) licker_calc_signed_angle_to_player(Re2Actor *actor) {
    s16 signed_angle;
    s16 raw_angle;
    s32 res;
    Re2Actor *g = (Re2Actor *)g_player_actor;

    raw_angle = (actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, g->pos_x.s.lo, g->pos_z.s.lo) - actor->rot_y.u) & ANGLE_MASK;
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
