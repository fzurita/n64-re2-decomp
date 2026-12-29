/* Merged Pure-C TU: ovl14/ovl14_mod_06 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_enums.h"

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
    LickerPlayerRef *player_actor;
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
    void *target_actor;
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
    void *target_actor;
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
    LickerLightFlinchActor *target_actor;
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
    LickerTargetRef *target_actor;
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
    u8 pad1E6[2];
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
    LickerHeavyFlinchActor *target_actor;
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
    s32 anim_cmd;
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
} LickerPlayerPosView;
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
    LickerModelPart *parts;
} LickerEspActor;

extern LickerDropGameState g_game_state;
extern SVECTOR k_licker_ceiling_drop_vec;
extern s32 k_licker_damage_state_tbl;
extern s32 g_licker_active_tongue_id;
extern s32 k_licker_ai_state_tbl;
extern s32 k_licker_die_state_tbl;
extern s32 k_licker_pl_attack_state_tbl;
extern s32 k_gte_identity_mtx;

extern void camutil_rotate_vec_y_mtx(s32, s32, SVECTOR *, SVECTOR *);
extern s32 em_util_turn_surface_to_pos();
extern s32 em_util_approach_s32();
extern s32 actor_calc_turn_step_xz();
extern void actor_apply_local_vel_xz(LickerKnockdownActor *, s32);
extern void actor_extract_anim_root_delta(LickerKnockdownActor *, s32, s32, s32);
extern u32 sca_get_dominant_face(s32);
extern s32 actor_set_defeated_flag();
extern s32 licker_disable_part_hitboxes();
extern s32 esp_spawn_basic();
extern s32 gte_apply_matrix_sv_asm();
void licker_select_damage_reaction(LickerDamageSelectActor *arg0);

void licker_state_scripted_drop(LickerDropActor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);

    extern s32 em_util_step_anim_secondary(LickerDropActor *, s32, s32, s32);
    extern void em_util_step_anim_sec_move_xz(LickerDropActor *, s32, s32, s32);
    extern void em_util_reset_local_rot_mtx(LickerDropActor *);
    extern void skelanim_step_mtx_keyframe(LickerDropActor *, s32, s32, s32);
    extern void licker_set_floor_hitboxes(LickerDropActor *);

    SVECTOR vec;

    switch (arg0->routine.b.r2) {
    case LICKER_DROP_WAIT_TRIGGER:
        arg0->anim_cmd.b.b1 = 0;
        em_util_step_anim_sec_move_xz(arg0, 3, 0, 0);
        if (arg0->script_trigger != 0) {
            arg0->script_trigger = 0;
            arg0->spd_y = 0;
            arg0->spawn_flg &= 0xBFFF;
            arg0->routine.b.r2++;
        }
        break;
    case LICKER_DROP_DETACH_FALL:
        arg0->spd_y += 0x48;
        arg0->pos_y += arg0->spd_y;
        arg0->routine.b.r2 += em_util_step_anim_secondary(arg0, 0x12, 0, 0);
        break;
    case LICKER_DROP_FLIP_ORIENT:
        vec = k_licker_ceiling_drop_vec;
        arg0->pos_y += 0xA8C;
        camutil_rotate_vec_y_mtx(arg0->cdir_y, arg0->surface_mtx, &vec, &vec);
        g_game_state.player_actor->cdir_y = (actor_atan2_xz(0, 0, vec.vx, vec.vz) + 0x100) & 0xC00;
        em_util_reset_local_rot_mtx(arg0);
        arg0->anim_cmd.w = 0x13000000;
        arg0->routine.b.r2++;
    case LICKER_DROP_FALL_TO_FLOOR:
        arg0->anim_cmd.b.b1 = 0;
        arg0->spd_y += 0x48;
        arg0->pos_y += arg0->spd_y;
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100);
        if (arg0->pos_y + arg0->spd_y + 0x48 >= 0) {
            arg0->posture_mode = 3;
            licker_set_floor_hitboxes(arg0);
            arg0->anim_cmd.b.b0 = 0;
            arg0->be_flg &= ~8;
            arg0->routine.b.r2++;
        }
        break;
    case LICKER_DROP_LAND_ANIM:
        arg0->pos_y = 0;
        arg0->routine.b.r2 += em_util_step_anim_secondary(arg0, 0x13, 0, 0);
        break;
    case LICKER_DROP_IDLE_WAIT:
        em_util_step_anim_sec_move_xz(arg0, 3, 3, 0);
        arg0->posture_mode = 4;
        arg0->licker_flags |= 2;
        if (arg0->script_trigger != 0) {
            arg0->routine.w = 0x010E0000;
        }
        break;
    }
}

void licker_state_glass_ambush(void *arg0, s32 arg1, s32 arg2) {
    extern s32 em_util_step_anim_secondary();
    extern s32 em_util_step_anim_sec_move_xz();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_mtx_keyframe();
    extern s32 licker_set_floor_hitboxes();

    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case LICKER_GLASS_WAIT_TRIGGER:
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
        em_util_step_anim_sec_move_xz(arg0, 3, 0, 0);
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) != 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x13000F00;
            (*(s16 *)((s8 *)(arg0) + (0x270))) = 0;
            (*(u16 *)((s8 *)(arg0) + (0x1E2))) = 0U;
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
            return;
        }
        return;
    case LICKER_GLASS_FALL:
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x48;
        (*(u16 *)((s8 *)(arg0) + (0x1E2))) = temp_v0;
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x2C))) + (s16) temp_v0);
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100);
        if (((*(s32 *)((s8 *)(arg0) + (0x2C))) + (s16) (*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x48) >= 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
            sndmgr_queue_actor_sfx(2, arg0);
            licker_set_floor_hitboxes(arg0);
            (*(s8 *)((s8 *)(arg0) + (0x1E8))) = 0;
            (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~8);
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
            return;
        }
        break;
    case LICKER_GLASS_LAND_ANIM:
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = 0;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + em_util_step_anim_secondary(arg0, 0x13, 0, 0));
        return;
    case LICKER_GLASS_IDLE_WAIT:
        em_util_step_anim_sec_move_xz(arg0, 3, 3, 0);
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 4;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010E0000;
        }
        break;
    }
}

void licker_state_scripted_crawl(LickerCrawlActor *arg0) {
    extern void em_util_step_anim_secondary(void *, s32, s32, s32);
    extern void em_util_step_anim_move_surface(void *, s32, s32, s32);

    switch (arg0->routine_2) {
    case LICKER_CRAWL_WAIT_TRIGGER:
        arg0->anim_frame = 0;
        arg0->licker_flags |= 4;
        em_util_step_anim_secondary(arg0, 0, 0, 0);
        if (arg0->script_trigger != 0) {
            arg0->script_trigger = 0;
            arg0->anim_cmd = 0xFF;
            arg0->routine_2++;
        }
        break;
    case LICKER_CRAWL_MOVE:
        em_util_step_anim_move_surface(arg0, 0, 0, 0);
        if (arg0->script_trigger != 0) {
            arg0->routine_2++;
        }
        break;
    case LICKER_CRAWL_DONE:
        break;
    }
}

void licker_state_ceiling_stalk(void *arg0) {
    extern s32 em_util_step_anim_move_surface();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case LICKER_STALK_INIT:
        (*(s8 *)((s8 *)(arg0) + (0x1E8))) = 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0U;
        (*(s8 *)((s8 *)(arg0) + (0x2CC))) = 0;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case LICKER_STALK_TRACK:
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1F4))) + 1);
        em_util_turn_surface_to_pos(arg0, (*(s32 *)((s8 *)(arg0) + (0x2C4))) + 0x28, 0x40);
        em_util_step_anim_move_surface(arg0, 0, 0xF, 0);
        if (((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x9C4U) || ((s16) (*(u16 *)((s8 *)(arg0) + (0x1F4))) >= 0x100)) {
            (*(s8 *)((s8 *)(arg0) + (0x2B5))) = 2;
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010B0000;
        }
        return;
    }
}

void licker_state_vent_emerge(void *arg0) {
    extern s32 em_util_step_anim_secondary();
    extern s32 em_util_step_anim_move_surface();

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case LICKER_VENT_WAIT_TRIGGER:
        *(s32 *)arg0 |= 8;
        em_util_step_anim_secondary(arg0, 0xE, 0, 0);
        *(s8 *)((u8 *)arg0 + 0x1E8) = 0;
        *(u8 *)((u8 *)arg0 + 0x1E9) = 0;
        if (*(s16 *)((u8 *)arg0 + 0x270) != 0) {
            *(u8 *)((u8 *)arg0 + 6) += 1;
        }
        break;
    case LICKER_VENT_EMERGE_ANIM:
        if (*(u8 *)((u8 *)arg0 + 0x1E9) >= 5) {
            em_util_approach_s32((u8 *)arg0 + 0x2C, 0, 0x64);
        }
        if (em_util_step_anim_move_surface(arg0, 0xE, 0, 0) != 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01050000;
            *(s32 *)arg0 &= ~8;
            *(u16 *)((u8 *)arg0 + 0x1AA) &= 0xFFF;
        }
        break;
    case LICKER_VENT_DONE:
        break;
    }
}

void licker_damage_dispatch(LickerDamageDispatchActor *arg0, s32 arg1, s32 arg2) {
    extern s32 g_player_actor;

    if (arg0->routine_1 != 0xFF) {
        if (((u32)arg1 << 1) & 1U) {
            arg0->routine_1 = 0;
        }
        arg0->last_weapon_id = arg0->routine_1;
        arg0->target_actor = &g_player_actor;
        if (g_licker_active_tongue_id == arg0->actor_attr) {
            g_licker_active_tongue_id = 0;
        }
        arg0->alert_state = 2;
        arg0->routine_1 = 0xFF;
        licker_select_damage_reaction(arg0);
        if (arg0->damage_type != 0) {
            arg0->be_flg &= ~0xE;
            arg0->licker_flags &= 0xFD0F;
        }
    }
    ((s32 (*)(LickerDamageDispatchActor *, s32, s32)) (&k_licker_damage_state_tbl)[arg0->damage_type])(arg0, arg1, arg2);
}

void licker_select_damage_reaction(LickerDamageSelectActor *arg0) {
    extern s32 actor_same_facing_hemi(LickerDamageSelectActor *, void *);
    extern u32 actor_rand_u8(void);

    s32 dir;

    if (arg0->licker_flags & 0x40) {
        arg0->damage_type = 0;
        return;
    }
    if (arg0->licker_flags & 0x200) {
        arg0->damage_type = 7;
        return;
    }
    if (arg0->wall_attach_flg != 0 || arg0->pos_y < arg0->ground_y) {
        if (arg0->licker_flags & 0x80) {
            arg0->damage_type = 5;
        } else {
            arg0->damage_type = 2;
        }
        return;
    }
    dir = actor_same_facing_hemi(arg0, arg0->target_actor) & 0xFF;
    switch (arg0->last_weapon_id) {
    case WPN_MAGNUM:
    case WPN_MAGNUM_CUSTOM:
    case WPN_SHOTGUN:
    case WPN_SHOTGUN_CUSTOM:
    case WPN_GRENADE_EXPL:
        if ((actor_rand_u8() & 0xFU) < 5U) {
            arg0->damage_type = 1;
        } else if (dir != 0) {
            arg0->damage_type = 4;
        } else {
            arg0->damage_type = 3;
        }
        break;
    case WPN_GRENADE_FLAME:
        if (dir != 0) {
            arg0->hit_dir_flags |= 0x20;
        } else {
            arg0->hit_dir_flags &= ~0x20;
        }
        arg0->damage_type = 6;
        break;
    case WPN_GRENADE_ACID:
        if ((actor_rand_u8() & 0xFU) < 5U) {
            arg0->damage_type = 1;
        } else if (dir != 0) {
            arg0->damage_type = 4;
        } else {
            arg0->damage_type = 3;
        }
        break;
    case WPN_HANDGUN_CUSTOM:
    case WPN_BOWGUN:
    case WPN_SPARK_SHOT:
    case WPN_SMG:
        arg0->damage_type = 1;
        break;
    case WPN_ROCKET_LAUNCHER:
        if (dir != 0) {
            arg0->hit_dir_flags |= 0x20;
        } else {
            arg0->hit_dir_flags &= ~0x20;
        }
        arg0->damage_type = 6;
        break;
    case WPN_KNIFE:
    case WPN_HANDGUN_LEON:
    case WPN_HANDGUN_CLAIRE:
    case WPN_COLT_SAA:
    case WPN_FLAMETHROWER:
    case WPN_GATLING_GUN:
    case WPN_BERETTA:
        arg0->damage_type = 0;
        break;
    }
}

void licker_damage_recover_select(void *arg0) {
    extern s32 actor_rand_u8();

    if (*(u32 *)((u8 *)arg0 + 0x28C) < 0x9C4U) {
        if (actor_calc_turn_step_xz(*(s32 *)((u8 *)arg0 + 0x2C4), *(s32 *)((u8 *)arg0 + 0x28), *(s32 *)((u8 *)arg0 + 0x30), 0x140) == 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01130000;
            *(u16 *)((u8 *)arg0 + 0x2C8) |= 1;
        } else if (actor_rand_u8() & 1) {
            *(s32 *)((u8 *)arg0 + 4) = 0x010C0000;
        } else {
            *(s32 *)((u8 *)arg0 + 4) = 0x010F0000;
        }
    } else {
        if (actor_calc_turn_step_xz(*(s32 *)((u8 *)arg0 + 0x2C4), *(s32 *)((u8 *)arg0 + 0x28), *(s32 *)((u8 *)arg0 + 0x30), 0x1E0) == 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01140000;
        } else {
            *(s32 *)((u8 *)arg0 + 4) = 0x010C0000;
        }
    }
}

void licker_damage_super_armor(void *arg0, s32 arg1, s32 arg2) {
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 licker_spawn_damage_fx();
    extern s32 k_licker_hit_fx_param_tbl;

    if ((*(s16 *)((s8 *)(arg0) + (0x1F2))) >= 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x298)));
        sndmgr_queue_actor_sfx(7, arg0);
        licker_spawn_damage_fx(arg0, (s32 *)((unsigned char *)&k_licker_hit_fx_param_tbl + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 0);
        if ((*(u8 *)((s8 *)(arg0) + (5))) != 0xFF) {
            (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 1);
            ((s32 (*)(void *, s32, s32)) (&k_licker_ai_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
            (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFE);
        }
    } else {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x03000000;
    }
}

void licker_damage_flinch_light(LickerLightFlinchActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_yaw(LickerLightFlinchActor *, s16, s32);
    extern void sndmgr_queue_actor_sfx(s32, LickerLightFlinchActor *);
    extern void camutil_rotate_vec_y(s16, s16 *, SVECTOR *);
    extern s32 skelanim_step_mtx_keyframe(LickerLightFlinchActor *, s32, s32, s32);
    extern void licker_spawn_damage_fx(LickerLightFlinchActor *, LickerHitFxParam *, s32);
    extern LickerHitFxParam k_licker_hit_fx_param_tbl[];

    SVECTOR sv;

    if (arg0->hit_dir_flags & 0x20) {
        switch (arg0->routine.b.b3) {
        case LICKER_FLINCH_INIT:
            sndmgr_queue_actor_sfx(7, arg0);
            licker_spawn_damage_fx(arg0, &k_licker_hit_fx_param_tbl[arg0->last_weapon_id], 1);
            arg0->spd_x = 0x64;
            arg0->spd_z = 0;
            arg0->spd_y = 0;
            actor_turn_toward_yaw(arg0, arg0->target_actor->cdir_y, 0x80);
            arg0->anim_cmd = 0x08000300;
            arg0->routine.b.b3 = 1;
            arg0->licker_flags &= ~2;
        case LICKER_FLINCH_SLIDE:
            if (arg0->spd_x > 0) {
                arg0->spd_x -= 6;
            }
            camutil_rotate_vec_y(arg0->target_actor->cdir_y, &arg0->spd_x, &sv);
            arg0->pos_x += sv.vx;
            arg0->pos_z += sv.vz;
            arg0->routine.b.b3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
            break;
        case LICKER_FLINCH_DONE:
            if (arg0->hp >= 0) {
                licker_damage_recover_select(arg0);
            } else {
                arg0->routine.w = 0x03000000;
            }
            break;
        }
    } else {
        switch (arg0->routine.b.b3) {
        case LICKER_FLINCH_INIT:
            sndmgr_queue_actor_sfx(7, arg0);
            licker_spawn_damage_fx(arg0, &k_licker_hit_fx_param_tbl[arg0->last_weapon_id], 0);
            arg0->spd_x = 0x64;
            arg0->spd_z = 0;
            arg0->spd_y = 0;
            actor_turn_toward_yaw(arg0, (s16)(arg0->target_actor->cdir_y + 0x800), 0x80);
            arg0->anim_cmd = 0x08000300;
            arg0->routine.b.b3 = 1;
            arg0->licker_flags &= ~2;
        case LICKER_FLINCH_SLIDE:
            if (arg0->spd_x > 0) {
                arg0->spd_x -= 6;
            }
            camutil_rotate_vec_y(arg0->target_actor->cdir_y, &arg0->spd_x, &sv);
            arg0->pos_x += sv.vx;
            arg0->pos_z += sv.vz;
            arg0->routine.b.b3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
            break;
        case LICKER_FLINCH_DONE:
            if (arg0->hp >= 0) {
                licker_damage_recover_select(arg0);
            } else {
                arg0->routine.w = 0x03000000;
            }
            break;
        }
    }
}

void licker_damage_fall_from_wall(LickerWallFallActor *arg0, s32 arg1, s32 arg2) {
    extern void em_util_reset_local_rot_mtx(LickerWallFallActor *);
    extern void sndmgr_queue_actor_sfx(s32, LickerWallFallActor *);
    extern s32 skelanim_step_mtx_keyframe(LickerWallFallActor *, s32, s32, s32);
    extern void licker_set_floor_hitboxes(LickerWallFallActor *);
    extern void licker_spawn_damage_fx(LickerWallFallActor *, LickerWallFallHitFxParam *, s32);
    extern LickerWallFallHitFxParam k_licker_hit_fx_param_tbl[];

    s32 pad[2];
    u8 dir;

    switch (arg0->routine_3) {
    case LICKER_WALL_FALL_INIT:
        arg0->invuln_flags |= 0x80;
        sndmgr_queue_actor_sfx(7, arg0);
        licker_spawn_damage_fx(arg0, &k_licker_hit_fx_param_tbl[arg0->last_weapon_id], 0);
        arg0->spd_z = 0;
        arg0->spd_x = 0;
        arg0->spd_y = 0;
        switch (arg0->wall_move_dir) {
        case DIR_EAST:
            arg0->spd_x = 0x96;
            break;
        case DIR_SOUTH:
            arg0->spd_z = -0x96;
            break;
        case DIR_WEST:
            arg0->spd_x = -0x96;
            break;
        case DIR_NORTH:
            arg0->spd_z = 0x96;
            break;
        }
        dir = 4;
        if (arg0->wall_face_dir != 0) {
            dir = arg0->wall_face_dir;
        }
        if ((s32)arg0->wall_move_dir - (s32)dir < 0) {
            arg0->anim_cmd = 0x17000000;
        } else {
            arg0->anim_cmd = 0x18000000;
        }
        arg0->routine_3 = 1;
        arg0->phase_timer = 4;
        arg0->licker_flags |= 2;
        goto do_anim;
    case LICKER_WALL_FALL_FLIP_FLOOR:
        arg0->pos_y += 0x4F5;
        arg0->cdir_y = (arg0->wall_face_dir << 10) - 0x800;
        em_util_reset_local_rot_mtx(arg0);
        arg0->routine_3++;
    case LICKER_WALL_FALL_DESCEND:
        arg0->anim_cmd = 0x19000000;
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
        if (arg0->pos_y >= 0) {
            arg0->wall_attach_flg = 0;
            licker_set_floor_hitboxes(arg0);
            arg0->anim_cmd = 0x19000000;
            arg0->be_flg &= ~8;
            arg0->routine_3++;
            goto do_anim;
        }
        break;
    case LICKER_WALL_FALL_CHECK_HP:
        if (arg0->hp < 0) {
            arg0->posture_mode = 3;
            arg0->invuln_flags &= ~0x80;
            arg0->be_flg &= ~0xC;
            arg0->routine_2++;
        } else {
            arg0->anim_cmd = 0x16000000;
            arg0->routine_3++;
            goto do_anim;
        }
        break;
    case LICKER_WALL_FALL_DETACH_ANIM:
    case LICKER_WALL_FALL_LAND_ANIM:
    case LICKER_WALL_FALL_RECOVER_ANIM:
    do_anim:
        arg0->routine_3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        break;
    case LICKER_WALL_FALL_DONE:
        arg0->posture_mode = 3;
        arg0->invuln_flags &= ~0x80;
        arg0->be_flg &= ~0xC;
        licker_damage_recover_select(arg0);
        break;
    }
    if (arg0->pos_y + arg0->spd_y + 0x48 < 0) {
        arg0->spd_y += 0x30;
        arg0->pos_y += arg0->spd_y;
        arg0->pos_x += arg0->spd_x;
        arg0->pos_z += arg0->spd_z;
    } else {
        arg0->pos_y = 0;
    }
}

void licker_damage_knockdown_front(LickerKnockdownActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_yaw(LickerKnockdownActor *, s16, s32);
    extern u32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, LickerKnockdownActor *);
    extern void camutil_rotate_vec_y(s16, LickerKnockdownVec *, LickerKnockdownVec *);
    extern s32 skelanim_step_mtx_keyframe(LickerKnockdownActor *, s32, s32, s32);
    extern void licker_spawn_damage_fx(LickerKnockdownActor *, LickerKnockdownHitFxParam *, s32);
    extern LickerKnockdownHitFxParam k_licker_hit_fx_param_tbl[];

    s32 pad[8];
    switch (arg0->routine_3) {
    case LICKER_KDF_INIT:
        arg0->invuln_flags |= 0x80;
        sndmgr_queue_actor_sfx(7, arg0);
        licker_spawn_damage_fx(arg0, &k_licker_hit_fx_param_tbl[arg0->last_weapon_id], 0);
        arg0->vel.vx = 0x32;
        arg0->vel.vz = 0;
        arg0->vel.vy = 0;
        camutil_rotate_vec_y(arg0->target_actor->cdir_y, &arg0->vel, &arg0->vel);
        actor_turn_toward_yaw(arg0, arg0->target_actor->cdir_y + 0x800, 0x80);
        arg0->phase_timer = actor_rand_u8() & 0x11;
        arg0->body_ofs_x = -0x2A0;
        arg0->body_ofs_z = 0;
        arg0->anim_cmd = 0x09000000;
        arg0->routine_3 = 1;
        arg0->licker_flags |= 2;
    case LICKER_KDF_FALL_SLIDE:
        arg0->routine_3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        if (arg0->shadow_ofs_y >= -0x31F) {
            arg0->shadow_ofs_y -= 0x28;
        }
        arg0->posture_mode = 3;
        arg0->pos_x += arg0->vel.vx;
        arg0->pos_z += arg0->vel.vz;
        break;
    case LICKER_KDF_DOWN_WAIT:
        if (arg0->hp < 0) {
            arg0->routine_3 = 0;
            arg0->routine_2++;
            return;
        }
        if (--arg0->phase_timer <= 0) {
            arg0->anim_cmd = 0x16000300;
            arg0->phase_timer = 0;
            arg0->routine_3 = 3;
        }
        break;
    case LICKER_KDF_GETUP:
        arg0->phase_timer++;
        if (arg0->shadow_ofs_y < -0x1F4) {
            arg0->shadow_ofs_y += 0x50;
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->shadow_ofs_y = -0x1F4;
            arg0->posture_mode = 3;
            arg0->invuln_flags &= ~0x80;
            licker_damage_recover_select(arg0);
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void licker_damage_knockdown_back(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_turn_toward_yaw();
    extern f32 sndmgr_queue_actor_sfx();
    extern void camutil_rotate_vec_y();
    extern s32 skelanim_step_mtx_keyframe();
    extern s32 licker_spawn_damage_fx();
    extern s32 k_licker_hit_fx_param_tbl;

    u8 temp_v1;
    void *temp_a1;
    void *temp_a1_2;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {
    case LICKER_KDB_INIT:
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        sndmgr_queue_actor_sfx(7, arg0);
        licker_spawn_damage_fx(arg0, (s32 *)((unsigned char *)&k_licker_hit_fx_param_tbl + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 1);
        temp_a1 = (unsigned char *)(arg0) + 0x1E0;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x64;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        camutil_rotate_vec_y((*(s16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x2C4)))) + (0x66))), temp_a1, temp_a1);
        actor_turn_toward_yaw(arg0, (*(s16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x2C4)))) + (0x66))), 0x80);
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0A000300;
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
    case LICKER_KDB_FALL_SLIDE:
        (*(u8 *)((s8 *)(arg0) + (7))) += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) += 1;
        if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) == 4) {
            temp_a1_2 = (unsigned char *)(arg0) + 0x1E0;
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x32;
            (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
            (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
            camutil_rotate_vec_y((*(s16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x2C4)))) + (0x66))), temp_a1_2, temp_a1_2);
        }
        (*(s32 *)((s8 *)(arg0) + (0x28))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x28))) + (*(s16 *)((s8 *)(arg0) + (0x1E0))));
        (*(s32 *)((s8 *)(arg0) + (0x30))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x30))) + (*(s16 *)((s8 *)(arg0) + (0x1E4))));
        return;
    case LICKER_KDB_CHECK_HP:
        if ((*(s16 *)((s8 *)(arg0) + (0x1F2))) < 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 0U;
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
            return;
        }
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000F00;
        (*(u8 *)((s8 *)(arg0) + (7))) = 3U;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
    case LICKER_KDB_GETUP:
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x10100) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
            licker_damage_recover_select(arg0);
        }
        return;
    }
}

void licker_damage_fall_climb(LickerClimbFallActor *arg0, s32 arg1, s32 arg2) {
    extern void em_util_reset_local_rot_mtx(void *);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_mtx_keyframe(void *, s32, s32, s32);
    extern void licker_set_floor_hitboxes(void *);
    extern void licker_spawn_damage_fx(void *, void *, s32);
    extern s32 k_licker_hit_fx_param_tbl[][2];

    s32 pad[2];
    s32 y;

    switch (arg0->routine_3) {
    case LICKER_CLIMB_FALL_INIT:
        arg0->invuln_flags |= 0x80;
        sndmgr_queue_actor_sfx(7, arg0);
        licker_spawn_damage_fx(arg0, k_licker_hit_fx_param_tbl[arg0->last_weapon_id], 0);
        arg0->anim_cmd = 0x22000000;
        arg0->routine_3 = 1;
        arg0->spd_z = 0;
        arg0->spd_x = 0;
        arg0->spd_y = 0;
        arg0->phase_timer = 4;
        arg0->licker_flags |= 2;
    case LICKER_CLIMB_FALL_DETACH_ANIM:
        arg0->routine_3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        if (((LickerAnimFrameView *)arg0)->anim_frame < 6) {
            arg0->spd_y = 0;
        }
        break;
    case LICKER_CLIMB_FALL_PUSH_OFF:
        arg0->pos_y += 0x4F5;
        switch (sca_get_dominant_face(arg0->surface_mtx)) {
        case LICKER_FACE_FLOOR:
        case LICKER_FACE_CEILING:
            break;
        case LICKER_FACE_WALL_NEG_X:
            arg0->pos_x -= 0x258;
            break;
        case LICKER_FACE_WALL_POS_X:
            arg0->pos_x += 0x258;
            break;
        case LICKER_FACE_WALL_NEG_Z:
            arg0->pos_z -= 0x258;
            break;
        case LICKER_FACE_WALL_POS_Z:
            arg0->pos_z += 0x258;
            break;
        }
        em_util_reset_local_rot_mtx(arg0);
        arg0->routine_3++;
    case LICKER_CLIMB_FALL_DESCEND:
        arg0->anim_cmd = 0x19000000;
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
        if (arg0->pos_y >= 0) {
            arg0->wall_attach_flg = 0;
            licker_set_floor_hitboxes(arg0);
            arg0->anim_cmd = 0x19000000;
            arg0->be_flg &= ~8;
            arg0->routine_3++;
            goto do_anim;
        }
        break;
    case LICKER_CLIMB_FALL_CHECK_HP:
        if (arg0->hp < 0) {
            arg0->posture_mode = 3;
            arg0->invuln_flags &= 0x7F;
            arg0->be_flg &= ~0xC;
            arg0->routine_2++;
            break;
        } else {
            arg0->anim_cmd = 0x16000000;
            arg0->routine_3++;
        }
    case LICKER_CLIMB_FALL_LAND_ANIM:
    case LICKER_CLIMB_FALL_RECOVER_ANIM:
    do_anim:
        arg0->routine_3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        break;
    case LICKER_CLIMB_FALL_DONE:
        arg0->posture_mode = 3;
        arg0->invuln_flags &= 0x7F;
        arg0->be_flg &= ~0xC;
        licker_damage_recover_select(arg0);
        break;
    }
    y = arg0->pos_y + arg0->spd_y;
    if (y + 0x48 < 0) {
        arg0->pos_y = y;
        arg0->pos_x += arg0->spd_x;
        arg0->pos_z += arg0->spd_z;
        arg0->spd_y += 0x30;
    } else {
        arg0->pos_y = arg0->ground_y;
    }
}

void licker_damage_flinch_heavy(LickerHeavyFlinchActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_yaw(LickerHeavyFlinchActor *, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, LickerHeavyFlinchActor *);
    extern void camutil_rotate_vec_y(s32, s16 *, LickerHeavyFlinchVec *);
    extern s32 skelanim_step_mtx_keyframe(LickerHeavyFlinchActor *, s32, s32, s32);
    extern void licker_spawn_damage_fx(LickerHeavyFlinchActor *, LickerHeavyFlinchHitFxParam *, s32);
    extern LickerHeavyFlinchHitFxParam k_licker_hit_fx_param_tbl[];

    LickerHeavyFlinchVec sv;

    if (arg0->hit_dir_flags & 0x20) {
        switch (arg0->routine.b.b3) {
        case LICKER_FLINCH_INIT:
            sndmgr_queue_actor_sfx(7, arg0);
            licker_spawn_damage_fx(arg0, &k_licker_hit_fx_param_tbl[arg0->last_weapon_id], 1);
            arg0->spd_x = 0x64;
            arg0->spd_z = 0;
            arg0->spd_y = 0;
            actor_turn_toward_yaw(arg0, arg0->target_actor->cdir_y, 0x80);
            arg0->anim_cmd = 0x08000300;
            arg0->routine.b.b3 = 1;
            arg0->licker_flags &= ~2;
        case LICKER_FLINCH_SLIDE:
            if (arg0->spd_x > 0) {
                arg0->spd_x -= 6;
            }
            camutil_rotate_vec_y(arg0->target_actor->cdir_y, &arg0->spd_x, &sv);
            arg0->pos_x += sv.vx;
            arg0->pos_z += sv.vz;
            arg0->routine.b.b3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
            break;
        case LICKER_FLINCH_DONE:
            if (arg0->hp >= 0) {
                licker_damage_recover_select(arg0);
            } else {
                arg0->routine.w = 0x03000000;
            }
            break;
        }
    } else {
        switch (arg0->routine.b.b3) {
        case LICKER_FLINCH_INIT:
            sndmgr_queue_actor_sfx(7, arg0);
            licker_spawn_damage_fx(arg0, &k_licker_hit_fx_param_tbl[arg0->last_weapon_id], 0);
            arg0->spd_x = 0x64;
            arg0->spd_z = 0;
            arg0->spd_y = 0;
            actor_turn_toward_yaw(arg0, (s16)(arg0->target_actor->cdir_y + 0x800), 0x80);
            arg0->anim_cmd = 0x08000300;
            arg0->routine.b.b3 = 1;
            arg0->licker_flags &= ~2;
        case LICKER_FLINCH_SLIDE:
            if (arg0->spd_x > 0) {
                arg0->spd_x -= 6;
            }
            camutil_rotate_vec_y(arg0->target_actor->cdir_y, &arg0->spd_x, &sv);
            arg0->pos_x += sv.vx;
            arg0->pos_z += sv.vz;
            arg0->routine.b.b3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
            break;
        case LICKER_FLINCH_DONE:
            if (arg0->hp >= 0) {
                licker_damage_recover_select(arg0);
            } else {
                arg0->routine.w = 0x03000000;
            }
            break;
        }
    }
}

void licker_damage_fall_ceiling(LickerCeilingFallActor *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_queue_actor_sfx(s32, LickerCeilingFallActor *);
    extern s32 skelanim_step_mtx_keyframe(LickerCeilingFallActor *, s32, s32, s32);
    extern void licker_set_floor_hitboxes(LickerCeilingFallActor *);
    extern void licker_spawn_damage_fx(LickerCeilingFallActor *, LickerCeilingHitFxParam *, s32);
    extern LickerCeilingHitFxParam k_licker_hit_fx_param_tbl[];

    s32 pad[2];

    switch (arg0->routine_3) {
    case LICKER_CEIL_FALL_INIT:
        arg0->invuln_flags |= 0x80;
        sndmgr_queue_actor_sfx(7, arg0);
        licker_spawn_damage_fx(arg0, &k_licker_hit_fx_param_tbl[arg0->last_weapon_id], 0);
        arg0->spd_z = 0;
        arg0->spd_x = 0;
        arg0->spd_y = 0;
        arg0->licker_flags |= 2;
        arg0->anim_cmd = 0x19000000;
        arg0->pos_y += 0x546;
        arg0->routine_3++;
    case LICKER_CEIL_FALL_DESCEND:
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        *((s8 *)&arg0->anim_cmd + 1) = 0;
        if (arg0->pos_y < arg0->ceiling_floor_y) {
            break;
        }
        arg0->wall_attach_flg = 0;
        licker_set_floor_hitboxes(arg0);
        arg0->anim_cmd = 0x19000000;
        arg0->be_flg &= ~8;
        arg0->routine_3++;
    case LICKER_CEIL_FALL_LAND_ANIM:
        arg0->routine_3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
        break;
    case LICKER_CEIL_FALL_CHECK_HP:
        if (arg0->hp < 0) {
            arg0->posture_mode = 3;
            arg0->invuln_flags &= ~0x80;
            arg0->be_flg &= ~0xC;
            arg0->routine_2++;
            break;
        }
        arg0->anim_cmd = 0x16000000;
        arg0->routine_3++;
    case LICKER_CEIL_FALL_RECOVER_ANIM:
        arg0->routine_3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        break;
    case LICKER_CEIL_FALL_DONE:
        arg0->posture_mode = 3;
        arg0->invuln_flags &= ~0x80;
        arg0->be_flg &= ~0xC;
        licker_damage_recover_select(arg0);
        break;
    }

    if (arg0->pos_y + arg0->spd_y + 0x48 < arg0->ceiling_floor_y) {
        arg0->spd_y += 0x30;
        arg0->pos_y += arg0->spd_y;
        arg0->pos_x += arg0->spd_x;
        arg0->pos_z += arg0->spd_z;
    } else {
        arg0->pos_y = arg0->ceiling_floor_y;
    }
}

void licker_select_death_reaction(void *arg0) {
    extern s32 g_player_actor;

    extern s32 actor_same_facing_hemi();

    u16 temp_a0;

    temp_a0 = (*(u16 *)((s8 *)(arg0) + (0x2C8)));
    if (temp_a0 & 0x40) {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 3;
        return;
    }
    if (temp_a0 & 0x200) {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 5;
        return;
    }
    if (((*(s32 *)((s8 *)(arg0) + (0x2BC))) != 0) || ((*(s32 *)((s8 *)(arg0) + (0x2C))) < (*(s16 *)((s8 *)(arg0) + (0x25E))))) {
        if (temp_a0 & 0x80) {
            (*(s8 *)((s8 *)(arg0) + (0x26E))) = 4;
            return;
        }
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 2;
        return;
    }
    if (actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF) {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 1;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
}

void licker_die_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 g_player_actor;

    u8 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(arg0) + (5)));
    if (temp_v0 != 0xFF) {
        (*(u8 *)((s8 *)(arg0) + (0x2CB))) = temp_v0;
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        (*(s32 **)((s8 *)(arg0) + (0x2C4))) = &g_player_actor;
        actor_set_defeated_flag();
        licker_disable_part_hitboxes(arg0);
        licker_select_death_reaction(arg0);
    }
    ((s32 (*)(void *, s32, s32)) (&k_licker_die_state_tbl)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])(arg0, arg1, arg2);
}

void licker_die_front(void *arg0) {
    extern s32 em_util_step_anim_secondary();
    extern s32 em_util_step_anim_move_surface();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 licker_spawn_damage_fx();
    extern s32 k_licker_hit_fx_param_tbl;

    switch (*(u8 *)((s8 *)(arg0) + (6))) {
    case LICKER_DIE_FRONT_INIT:
        sndmgr_queue_actor_sfx(8, arg0);
        licker_spawn_damage_fx(arg0, (s32 *)((unsigned char *)&k_licker_hit_fx_param_tbl + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 0);
        (*(s32 *)(arg0)) |= 2;
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;

    case LICKER_DIE_FRONT_COLLAPSE:
        (*(u8 *)((s8 *)(arg0) + (6))) += em_util_step_anim_move_surface(arg0, 0x1C, 0, 0);
        if ((*(s16 *)((s8 *)(arg0) + (0x2D6))) >= -0x3E7) {
            (*(s16 *)((s8 *)(arg0) + (0x2D6))) -= 0x32;
            return;
        }
        return;
    case LICKER_DIE_FRONT_SETTLE_PREP:
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;

    case LICKER_DIE_FRONT_TWITCH_ANIM:
        if (em_util_step_anim_secondary(arg0, 0xB, 0xF, 0) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
            (*(u8 *)((s8 *)(arg0) + (6))) += 1;
        }
        break;
    case LICKER_DIE_FRONT_BLOOD_POOL:
    case LICKER_DIE_FRONT_DONE:
        break;
    }
}

void licker_die_back(void *arg0) {
    extern s32 em_util_step_anim_move_surface();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 licker_spawn_damage_fx();
    extern s32 k_licker_hit_fx_param_tbl;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case LICKER_DIE_BACK_INIT:
        sndmgr_queue_actor_sfx(8, arg0);
        licker_spawn_damage_fx(arg0, (s32 *)((unsigned char *)&k_licker_hit_fx_param_tbl + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 1);
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case LICKER_DIE_BACK_COLLAPSE:
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + em_util_step_anim_move_surface(arg0, 0x1D, 0xF, 0));
        if ((*(s16 *)((s8 *)(arg0) + (0x2D6))) < -0x64) {
            (*(s16 *)((s8 *)(arg0) + (0x2D6))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x2D6))) + 0x19);
            return;
        }
        return;
    case LICKER_DIE_BACK_BLOOD_POOL:
        (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        break;
    }
}

void licker_die_from_wall(void *arg0, s32 arg1, s32 arg2) {
    extern s32 em_util_step_anim_secondary();
    extern f32 sndmgr_queue_actor_sfx();

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case LICKER_DIE_FALL_DESCEND:
        licker_damage_fall_from_wall(arg0, arg1, arg2);
        break;
    case LICKER_DIE_FALL_SFX:
        sndmgr_queue_actor_sfx(8, arg0);
        (*(u8 *)((u8 *)arg0 + 6))++;
        break;
    case LICKER_DIE_FALL_TWITCH:
        if (em_util_step_anim_secondary(arg0, 0xB, 0xF, 0) != 0) {
            *(s8 *)((u8 *)arg0 + 0x2B7) = 1;
            (*(u8 *)((u8 *)arg0 + 6))++;
        }
        break;
    }
}

void licker_die_in_air(void *arg0) {
    extern s32 k_licker_hit_fx_param_tbl;
    extern s32 em_util_step_anim_secondary();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 em_util_reset_local_rot_mtx();
    extern s32 licker_spawn_damage_fx();

    switch ((*(u8 *)((s8 *)(arg0) + (6)))) {
    case LICKER_DIE_AIR_INIT:
        em_util_reset_local_rot_mtx(arg0);
        sndmgr_queue_actor_sfx(8, arg0);
        licker_spawn_damage_fx(arg0, (s32 *)((unsigned char *)&k_licker_hit_fx_param_tbl + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 0);
        (*(s8 *)((s8 *)(arg0) + (0x1E8))) = 0;
        (*(u8 *)((s8 *)(arg0) + (6)))++;
    case LICKER_DIE_AIR_FALL_ANIM:
        (*(u8 *)((s8 *)(arg0) + (6))) += em_util_step_anim_secondary(arg0, 9, 0, 0);
        break;
    case LICKER_DIE_AIR_SETTLE:
        (*(u8 *)((s8 *)(arg0) + (6)))++;
        break;
    case LICKER_DIE_AIR_TWITCH:
        if (em_util_step_anim_secondary(arg0, 0xB, 0xF, 0) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
            (*(u8 *)((s8 *)(arg0) + (6)))++;
        }
        break;
    }
}

void licker_die_from_climb(void *arg0, s32 arg1, s32 arg2) {
    extern s32 em_util_step_anim_secondary();
    extern f32 sndmgr_queue_actor_sfx();

    switch (*(u8 *)((s8 *)(arg0) + (6))) {
    case LICKER_DIE_FALL_DESCEND:
        licker_damage_fall_climb(arg0, arg1, arg2);
        break;
    case LICKER_DIE_FALL_SFX:
        sndmgr_queue_actor_sfx(8, arg0);
        (*(u8 *)((s8 *)(arg0) + (6)))++;
        break;
    case LICKER_DIE_FALL_TWITCH:
        if (em_util_step_anim_secondary(arg0, 0xB, 0xF, 0) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
            (*(u8 *)((s8 *)(arg0) + (6)))++;
        }
        break;
    }
}

void licker_noop_a(void) {

}

void licker_noop_b(void) {

}

void licker_pl_attack_dispatch(void *arg0) {
    ((s32 (*)()) (&k_licker_pl_attack_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void licker_die_from_ceiling(void *arg0, s32 arg1, s32 arg2) {
    extern s32 em_util_step_anim_secondary();
    extern f32 sndmgr_queue_actor_sfx();

    switch ((*(u8 *)((s8 *)(arg0) + (6)))) {
    case LICKER_DIE_FALL_DESCEND:
        licker_damage_fall_ceiling(arg0, arg1, arg2);
        break;
    case LICKER_DIE_FALL_SFX:
        sndmgr_queue_actor_sfx(8, arg0);
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;
        break;
    case LICKER_DIE_FALL_TWITCH:
        if (em_util_step_anim_secondary(arg0, 0xB, 0xF, 0) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
            (*(u8 *)((s8 *)(arg0) + (6))) += 1;
        }
        break;
    }
}

void licker_spawn_esp_world(LickerEspActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    SVECTOR sv;
    LickerModelPart *part;

    part = &arg0->parts[arg5];
    gte_apply_matrix_sv_asm(part->world_mtx, arg6, &sv);
    sv.vx += part->world_x;
    sv.vy += part->world_y;
    sv.vz += part->world_z;
    esp_spawn_basic((arg1 << 0x18) | (arg2 << 0x10) | arg3, (s16) arg4, &k_gte_identity_mtx, &sv);
}

void licker_spawn_esp_part(void *arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4, s32 arg5, s32 arg6) {
    esp_spawn_basic((arg1 << 0x18) | (arg2 << 0x10) | arg3, arg4, (*(s32 *)((s8 *)(arg0) + (0x234))) + (arg5 * 0x178) + 0x38, arg6);
}

s16 licker_calc_signed_angle_to_player(void *arg0) {
    extern LickerPlayerPosView g_player_actor;
    extern s32 actor_atan2_xz();

    s16 var_v1;
    s16 temp_a0;
    s32 res;
    LickerPlayerPosView *g = &g_player_actor;

    temp_a0 = (actor_atan2_xz((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32))), g->pos_x_lo, g->pos_z_lo) - (*(u16 *)((s8 *)(arg0) + (0x66)))) & 0xFFF;
    var_v1 = temp_a0;
    if (temp_a0 >= 0x801) {
        var_v1 = temp_a0 | 0xF000;
    }
    do {
        do {
            res = (s32)var_v1 << 16;
        } while (0);
    } while (0);
    return res >> 16;
}
