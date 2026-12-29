/* Merged Pure-C TU: ovl16/ovl16_mod_04 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_enums.h"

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
        PlayerWork *player_ptr;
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
    LickerCombatWork *target;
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
    void *target;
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
    Target *target;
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
    u8 pad1E6[2];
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
    LickerKnockdownTarget *target;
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
    LickerHeavyFlinchTarget *target;
    u16 ai_flags;
    u8 pad2CA;
    u8 hit_weapon_id;
} LickerFlinchHeavyWork;
typedef struct {
    s16 a[4];
} LickerCeilingHitFxParam;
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
    s32 anim_state;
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
    u16 vx;
    u16 vy;
    u16 vz;
    u16 pad;
} LickerEspPosVec;
typedef struct { u8 pad0[0x2A]; s16 x; u8 pad1[6]; s16 z; u8 pad2[0x32]; u16 rot_y; } LickerAngleWork;

extern GameState g_game_state;
extern SVECTOR k_licker_lab_ceiling_drop_vec;
extern s32 k_licker_lab_damage_state_tbl;
extern s32 g_licker_lab_active_tongue_id;
extern s32 k_licker_lab_die_state_tbl;
extern s32 k_licker_lab_pl_attack_tbl;
extern s32 k_gte_identity_mtx;

extern void camutil_rotate_vec_y_mtx(s32, s32, SVECTOR *, SVECTOR *);
extern s32 licker_lab_sense_target_floor(void *);
extern u32 em_util_classify_range_4(u32, u32, u32, u32);
extern s32 actor_calc_turn_step_xz();
extern void actor_apply_local_vel_xz(LickerKnockdownWork *, s32);
extern void actor_extract_anim_root_delta(LickerKnockdownWork *, s32, s32, s32);
extern s32 actor_set_defeated_flag();
extern s32 licker_lab_disable_part_hitboxes();
extern s32 em_util_step_anim_secondary();
extern s32 em_util_step_anim_move_surface();
extern s32 esp_spawn_basic();
extern s32 gte_apply_matrix_sv_asm();
void licker_lab_select_damage_reaction(LickerDamageSelectWork *arg0);

void licker_lab_state_ceiling_drop(LickerCeilingWork *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern void em_util_reset_local_rot_mtx(void *);
    extern s32 skelanim_step_mtx_keyframe(void *, s32, s32, s32);

    SVECTOR sv;

    switch (((LickerRoutineHdr *)arg0)->routine_2) {
    case LICKER_LAB_CEIL_INIT:
        arg0->anim_state = 0x03000000;
        arg0->wall_attach_mode = 0;
        arg0->surface_state = 0;
        arg0->vel_y = 0;
        arg0->ai_flags |= 2;
        ((LickerRoutineHdr *)arg0)->routine_2++;
    case LICKER_LAB_CEIL_WAIT_ALERT:
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        if ((arg0->status_flags & 0xF) == 1) {
            if (arg0->ceiling_trigger != 0) {
                arg0->surface_state = 5;
                arg0->anim_state = 0x0C000000;
                arg0->state_timer = -1;
                ((LickerRoutineHdr *)arg0)->routine_2++;
            }
        } else if (arg0->alert_level == 2 || (arg0->target = licker_lab_sense_target_floor(arg0)) != 0) {
            arg0->surface_state = 5;
            arg0->anim_state = 0x0C000000;
            arg0->state_timer = -1;
            ((LickerRoutineHdr *)arg0)->routine_2++;
        }
        break;
    case LICKER_LAB_CEIL_DETACH:
        arg0->vel_y += 0x48;
        arg0->pos_y += arg0->vel_y;
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000) != 0) {
            arg0->anim_state = 0x0D000000;
            ((LickerRoutineHdr *)arg0)->routine_2++;
        }
        break;
    case LICKER_LAB_CEIL_ORIENT_FALL:
        sv = k_licker_lab_ceiling_drop_vec;
        arg0->pos_y += 0xA8C;
        camutil_rotate_vec_y_mtx(arg0->rot_y, arg0->rot_mtx_ptr, &sv, &sv);
        g_game_state.s18000.player_ptr->rot_y = (actor_atan2_xz(0, 0, sv.vx, sv.vz) + 0x100) & 0xC00;
        em_util_reset_local_rot_mtx(arg0);
        ((LickerRoutineHdr *)arg0)->routine_2++;
    case LICKER_LAB_CEIL_FALLING:
        arg0->anim_state = 0x0D000000;
        arg0->vel_y += 0x48;
        arg0->pos_y += arg0->vel_y;
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        if (arg0->pos_y + arg0->vel_y + 0x48 >= 0) {
            arg0->anim_state = 0x0D000000;
            ((LickerRoutineHdr *)arg0)->routine_2++;
        }
        break;
    case LICKER_LAB_CEIL_LANDING:
        arg0->surface_state = 4;
        arg0->pos_y = 0;
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000) != 0) {
            arg0->routine = 0x01000000;
        }
        break;
    }
    arg0->state_timer++;
}

void licker_lab_state_combat_select(LickerCombatWork *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz(s16, s16, s16, s16);
    extern u32 actor_rand_u8(void);
    extern void (*k_licker_lab_ai_state_tbl[])(LickerCombatWork *, s32, s32);

    LickerCombatWork *target;
    s16 ang;
    s32 dir;

    target = arg0->target;
    if (target->hp < 0 || arg0->rno.b[0] == 7) {
        arg0->rno.w = 0x010E0000;
    } else {
        ang = (actor_atan2_xz(arg0->pos_x, arg0->pos_z, target->pos_x, target->pos_z) - arg0->rot_y) & 0xFFF;
        if (ang >= 0x801) {
            ang = 0x1000 - ang;
        }
        dir = em_util_classify_range_4(ang, 0x100, 0x200, 0x600);
        switch (em_util_classify_range_4(arg0->dist, 2500, 4500, 6500)) {
        case LICKER_LAB_DIST_POINT_BLANK:
            switch ((s16)dir) {
            case LICKER_LAB_ANG_FRONT:
                if (arg0->attack_cooldown != 0) {
                    arg0->rno.w = 0x01060000;
                } else if (actor_rand_u8() & 1) {
                    arg0->rno.w = 0x01060000;
                } else {
                    arg0->rno.w = 0x01090000;
                }
                break;
            case LICKER_LAB_ANG_FRONT_SIDE:
                if (arg0->attack_cooldown != 0) {
                    arg0->rno.w = 0x01060000;
                } else if (actor_rand_u8() & 3) {
                    arg0->rno.w = 0x01060000;
                } else {
                    arg0->rno.w = 0x01090000;
                }
                break;
            case LICKER_LAB_ANG_SIDE:
            case LICKER_LAB_ANG_REAR:
                if (arg0->attack_cooldown != 0) {
                    arg0->rno.w = 0x01060000;
                } else if (actor_rand_u8() & 3) {
                    arg0->rno.w = 0x01020000;
                } else {
                    arg0->rno.w = 0x01090000;
                }
                break;
            }
            break;
        case LICKER_LAB_DIST_CLOSE:
            switch ((s16)dir) {
            case LICKER_LAB_ANG_FRONT:
                if (arg0->attack_cooldown != 0) {
                    arg0->rno.w = 0x01130000;
                } else {
                    arg0->rno.w = 0x01080000;
                }
                break;
            case LICKER_LAB_ANG_FRONT_SIDE:
                if (arg0->attack_cooldown == 0) {
                    arg0->rno.w = 0x01080000;
                } else if (actor_rand_u8() & 1) {
                    arg0->rno.w = 0x01060000;
                } else {
                    arg0->rno.w = 0x01130000;
                }
                break;
            case LICKER_LAB_ANG_SIDE:
            case LICKER_LAB_ANG_REAR:
                arg0->rno.w = 0x01020000;
                break;
            }
            break;
        case LICKER_LAB_DIST_MID:
            switch ((s16)dir) {
            case LICKER_LAB_ANG_FRONT:
                if (arg0->flags & 1) {
                    arg0->rno.w = 0x01130000;
                } else if (!(actor_rand_u8() & 2)) {
                    arg0->rno.w = 0x01130000;
                } else if ((actor_rand_u8() & 7) < 6) {
                    arg0->rno.w = 0x010A0000;
                } else {
                    arg0->rno.w = 0x01080000;
                }
                break;
            case LICKER_LAB_ANG_FRONT_SIDE:
                if (!(actor_rand_u8() & 3)) {
                    arg0->rno.w = 0x01020000;
                } else if (!(actor_rand_u8() & 1)) {
                    arg0->rno.w = 0x01130000;
                } else if (arg0->target->hp < 101) {
                    arg0->rno.w = 0x010A0000;
                } else {
                    arg0->rno.w = 0x01130000;
                }
                break;
            case LICKER_LAB_ANG_SIDE:
            case LICKER_LAB_ANG_REAR:
                arg0->rno.w = 0x01060000;
                break;
            }
            break;
        case LICKER_LAB_DIST_FAR:
            if (arg0->dist < 10000 || arg0->alert_level != 2) {
                arg0->alert_level = 2;
                switch ((s16)dir) {
                case LICKER_LAB_ANG_FRONT:
                case LICKER_LAB_ANG_FRONT_SIDE:
                case LICKER_LAB_ANG_SIDE:
                    if ((actor_rand_u8() & 7) < 5) {
                        arg0->rno.w = 0x010A0000;
                    } else {
                        arg0->rno.w = 0x01140000;
                    }
                    break;
                case LICKER_LAB_ANG_REAR:
                    arg0->rno.w = 0x010C0000;
                    break;
                }
            } else {
                arg0->rno.w = 0x010C0000;
            }
            break;
        }
    }
    if (arg0->rno.b[1] != 15) {
        k_licker_lab_ai_state_tbl[arg0->rno.b[1]](arg0, arg1, arg2);
    }
    arg0->flags &= ~1;
}

void licker_lab_damage_dispatch(LickerDamageDispatchWork *arg0, s32 arg1, s32 arg2) {
    extern s32 g_player_actor;

    if (arg0->routine_1 != 0xFF) {
        if (((u32)arg0 << 1) & 1U) { arg0->routine_1 = 0; }
        arg0->hit_weapon_id = arg0->routine_1;
        arg0->target = &g_player_actor;
        if (g_licker_lab_active_tongue_id == arg0->work_id) {
            g_licker_lab_active_tongue_id = 0;
        }
        arg0->routine_1 = 0xFFU;
        arg0->alert_level = 2;
        licker_lab_select_damage_reaction(arg0);
        if (arg0->damage_react_id != 0) {
            arg0->be_flg &= ~0xE;
            arg0->ai_flags &= 0xFD0F;
        }
    }
    ((s32 (*)(LickerDamageDispatchWork *, s32, s32)) (&k_licker_lab_damage_state_tbl)[arg0->damage_react_id])(arg0, arg1, arg2);
}

void licker_lab_select_damage_reaction(LickerDamageSelectWork *arg0) {
    extern u32 actor_same_facing_hemi(void *, s32);

    s32 res;

    if (arg0->ai_flags & 0x40) {
        arg0->damage_react_id = 0;
        return;
    }
    if (arg0->wall_attach_mode != 0 || arg0->pos_y < arg0->ground_y) {
        arg0->damage_react_id = 5;
        return;
    }
    res = actor_same_facing_hemi(arg0, arg0->target) & 0xFF;
    switch (arg0->hit_weapon_id) {
    case WPN_MAGNUM:
    case WPN_MAGNUM_CUSTOM:
    case WPN_SHOTGUN:
    case WPN_SHOTGUN_CUSTOM:
    case WPN_GRENADE_EXPL:
        if (res != 0) {
            arg0->damage_react_id = 4;
        } else {
            arg0->damage_react_id = 3;
        }
        break;
    case WPN_GRENADE_FLAME:
        if (res != 0) {
            arg0->combat_flags |= 0x20;
        } else {
            arg0->combat_flags &= ~0x20;
        }
        arg0->damage_react_id = 6;
        break;
    case WPN_GRENADE_ACID:
        if (res != 0) {
            arg0->damage_react_id = 4;
        } else {
            arg0->damage_react_id = 3;
        }
        break;
    case WPN_HANDGUN_CUSTOM:
    case WPN_BOWGUN:
    case WPN_SPARK_SHOT:
    case WPN_SMG:
        arg0->damage_react_id = 1;
        break;
    case WPN_ROCKET_LAUNCHER:
        if (res != 0) {
            arg0->combat_flags |= 0x20;
        } else {
            arg0->combat_flags &= ~0x20;
        }
        arg0->damage_react_id = 6;
        break;
    case WPN_KNIFE:
    case WPN_HANDGUN_LEON:
    case WPN_HANDGUN_CLAIRE:
    case WPN_COLT_SAA:
    case WPN_FLAMETHROWER:
    case WPN_GATLING_GUN:
    case WPN_BERETTA:
        arg0->damage_react_id = 0;
        break;
    }
}

void licker_lab_damage_recover_select(void *arg0) {
    extern s32 actor_rand_u8();

    if ((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x9C4U) {
        if (actor_calc_turn_step_xz((*(s32 *)((s8 *)(arg0) + (0x2C4))), (*(s32 *)((s8 *)(arg0) + (0x28))), (*(s32 *)((s8 *)(arg0) + (0x30))), 0x140) == 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01130000;
            (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 1);
        } else if (actor_rand_u8() & 1) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010C0000;
        } else {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010F0000;
        }
    } else {
        if (actor_calc_turn_step_xz((*(s32 *)((s8 *)(arg0) + (0x2C4))), (*(s32 *)((s8 *)(arg0) + (0x28))), (*(s32 *)((s8 *)(arg0) + (0x30))), 0x1E0) == 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01140000;
        } else {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010C0000;
        }
    }
}

void licker_lab_damage_super_armor(void *arg0, s32 arg1, s32 arg2) {
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 licker_lab_spawn_damage_fx();
    extern s32 k_licker_lab_hit_fx_param_tbl;
    extern s32 k_licker_lab_ai_state_tbl;

    if ((*(s16 *)((s8 *)(arg0) + (0x1F2))) >= 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x298)));
        sndmgr_queue_actor_sfx(7, arg0);
        licker_lab_spawn_damage_fx(arg0, (s32 *)((unsigned char *)&k_licker_lab_hit_fx_param_tbl + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 0);
        if ((*(u8 *)((s8 *)(arg0) + (5))) != 0xFF) {
            (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 1);
            ((s32 (*)(void *, s32, s32)) (&k_licker_lab_ai_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
            (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFE);
        }
    } else {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x03000000;
    }
}

void licker_lab_damage_flinch_light(LickerFlinchLightWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_yaw(LickerFlinchLightWork *, s16, s32);
    extern void sndmgr_queue_actor_sfx(s32, LickerFlinchLightWork *);
    extern void camutil_rotate_vec_y(s16, LickerKnockbackVec *, LickerKnockbackVec *);
    extern s32 skelanim_step_mtx_keyframe(LickerFlinchLightWork *, s32, s32, s32);
    extern void licker_lab_spawn_damage_fx(LickerFlinchLightWork *, LickerHitFxParam *, s32);
    extern LickerHitFxParam k_licker_lab_hit_fx_param_tbl[];

    LickerKnockbackVec sp10;

    if (arg0->combat_flags & 0x20) {
        switch (arg0->state.b.b3) {
        case LICKER_LAB_FLINCH_INIT:
            sndmgr_queue_actor_sfx(7, arg0);
            licker_lab_spawn_damage_fx(arg0, &k_licker_lab_hit_fx_param_tbl[arg0->hit_weapon_id], 1);
            arg0->vel.vx = 0x64;
            arg0->vel.vz = 0;
            arg0->vel.vy = 0;
            actor_turn_toward_yaw(arg0, arg0->target->rot_y, 0x80);
            arg0->anim_state = 0x08000300;
            arg0->state.b.b3 = 1;
            arg0->ai_flags &= ~2;
        case LICKER_LAB_FLINCH_SLIDE:
            if (arg0->vel.vx > 0) {
                arg0->vel.vx -= 6;
            }
            camutil_rotate_vec_y(arg0->target->rot_y, &arg0->vel, &sp10);
            arg0->pos_x += sp10.vx;
            arg0->pos_z += sp10.vz;
            arg0->state.b.b3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
            break;
        case LICKER_LAB_FLINCH_RECOVER:
            if (arg0->hp >= 0) {
                licker_lab_damage_recover_select(arg0);
            } else {
                arg0->state.w = 0x03000000;
            }
            break;
        }
    } else {
        switch (arg0->state.b.b3) {
        case LICKER_LAB_FLINCH_INIT:
            sndmgr_queue_actor_sfx(7, arg0);
            licker_lab_spawn_damage_fx(arg0, &k_licker_lab_hit_fx_param_tbl[arg0->hit_weapon_id], 0);
            arg0->vel.vx = 0x64;
            arg0->vel.vz = 0;
            arg0->vel.vy = 0;
            actor_turn_toward_yaw(arg0, arg0->target->rot_y + 0x800, 0x80);
            arg0->anim_state = 0x08000300;
            arg0->state.b.b3 = 1;
            arg0->ai_flags &= ~2;
        case LICKER_LAB_FLINCH_SLIDE:
            if (arg0->vel.vx > 0) {
                arg0->vel.vx -= 6;
            }
            camutil_rotate_vec_y(arg0->target->rot_y, &arg0->vel, &sp10);
            arg0->pos_x += sp10.vx;
            arg0->pos_z += sp10.vz;
            arg0->state.b.b3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
            break;
        case LICKER_LAB_FLINCH_RECOVER:
            if (arg0->hp >= 0) {
                licker_lab_damage_recover_select(arg0);
            } else {
                arg0->state.w = 0x03000000;
            }
            break;
        }
    }
}

void licker_lab_damage_fall_from_wall(LickerWallFallWork *arg0, s32 arg1, s32 arg2) {
    extern void em_util_reset_local_rot_mtx(LickerWallFallWork *);
    extern void sndmgr_queue_actor_sfx(s32, LickerWallFallWork *);
    extern s32 skelanim_step_mtx_keyframe(LickerWallFallWork *, s32, s32, s32);
    extern void licker_lab_set_floor_hitboxes(LickerWallFallWork *);
    extern void licker_lab_spawn_damage_fx(LickerWallFallWork *, LickerWallHitFxParam *, s32);
    extern LickerWallHitFxParam k_licker_lab_hit_fx_param_tbl[];

    s32 pad[2];
    s32 tmp;

    switch (arg0->routine_3) {
    case LICKER_LAB_WFALL_INIT:
        arg0->col_flags |= 0x80;
        sndmgr_queue_actor_sfx(7, arg0);
        licker_lab_spawn_damage_fx(arg0, &k_licker_lab_hit_fx_param_tbl[arg0->hit_weapon_id], 0);
        arg0->vel_z = 0;
        arg0->vel_x = 0;
        arg0->vel_y = 0;
        switch (arg0->hit_side) {
        case DIR_EAST:
            arg0->vel_x = 150;
            break;
        case DIR_SOUTH:
            arg0->vel_z = -150;
            break;
        case DIR_WEST:
            arg0->vel_x = -150;
            break;
        case DIR_NORTH:
            arg0->vel_z = 150;
            break;
        }
        if (arg0->wall_dir == 0) {
            tmp = 4;
        } else {
            tmp = arg0->wall_dir;
        }
        if (arg0->hit_side - tmp < 0) {
            arg0->anim_state = 0x11000000;
        } else {
            arg0->anim_state = 0x12000000;
        }
        arg0->routine_3 = 1;
        arg0->state_timer = 4;
        arg0->ai_flags |= 2;
        goto lbl_anim;
    case LICKER_LAB_WFALL_ORIENT:
        arg0->pos_y += 0x4F5;
        arg0->rot_y = (arg0->wall_dir << 10) - 0x800;
        em_util_reset_local_rot_mtx(arg0);
        arg0->routine_3++;
    case LICKER_LAB_WFALL_AIRBORNE:
        arg0->anim_state = 0x13000000;
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
        if (arg0->pos_y >= 0) {
            arg0->wall_attach_mode = 0;
            licker_lab_set_floor_hitboxes(arg0);
            arg0->anim_state = 0x13000000;
            arg0->be_flg &= ~8;
            arg0->routine_3++;
            goto lbl_anim;
        }
        break;
    case LICKER_LAB_WFALL_CHECK_DEATH:
        if (arg0->hp < 0) {
            arg0->surface_state = 3;
            arg0->col_flags &= 0x7F;
            arg0->be_flg &= ~0xC;
            arg0->routine_2++;
            break;
        }
        arg0->anim_state = 0x10000000;
        arg0->routine_3++;
    case LICKER_LAB_WFALL_DETACH_ANIM:
    case LICKER_LAB_WFALL_IMPACT_ANIM:
    case LICKER_LAB_WFALL_GETUP_ANIM:
    lbl_anim:
        arg0->routine_3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        break;
    case LICKER_LAB_WFALL_RECOVER:
        arg0->surface_state = 3;
        arg0->col_flags &= 0x7F;
        arg0->be_flg &= ~0xC;
        licker_lab_damage_recover_select(arg0);
        break;
    }
    if (arg0->pos_y + arg0->vel_y + 0x48 < 0) {
        arg0->vel_y += 0x30;
        arg0->pos_y += arg0->vel_y;
        arg0->pos_x += arg0->vel_x;
        arg0->pos_z += arg0->vel_z;
    } else {
        arg0->pos_y = arg0->ground_y;
    }
}

void licker_lab_damage_knockdown_front(LickerKnockdownWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_yaw(LickerKnockdownWork *, s16, s32);
    extern u32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, LickerKnockdownWork *);
    extern void camutil_rotate_vec_y(s32, SVECTOR *, SVECTOR *);
    extern s32 skelanim_step_mtx_keyframe(LickerKnockdownWork *, s32, s32, s32);
    extern void licker_lab_spawn_damage_fx(LickerKnockdownWork *, SVECTOR *, s32);
    extern SVECTOR k_licker_lab_hit_fx_param_tbl[];

    s32 pad[8];

    switch (arg0->routine_3) {
        case LICKER_LAB_KD_INIT:
            arg0->col_flags |= 0x80;
            sndmgr_queue_actor_sfx(7, arg0);
            licker_lab_spawn_damage_fx(arg0, &k_licker_lab_hit_fx_param_tbl[arg0->hit_weapon_id], 0);
            arg0->vel.vx = 50;
            arg0->vel.vz = 0;
            arg0->vel.vy = 0;
            camutil_rotate_vec_y(arg0->target->rot_y, &arg0->vel, &arg0->vel);
            actor_turn_toward_yaw(arg0, arg0->target->rot_y + 0x800, 0x80);
            arg0->state_timer = actor_rand_u8() & 0x11;
            arg0->root_ofs_x = -0x2A0;
            arg0->root_ofs_z = 0;
            arg0->anim_state = 0x09000000;
            arg0->routine_3 = 1;
            arg0->ai_flags |= 2;
        case LICKER_LAB_KD_FALL:
            arg0->routine_3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
            if (arg0->body_height_ofs >= -799) {
                arg0->body_height_ofs -= 40;
            }
            arg0->surface_state = 3;
            arg0->pos_x += arg0->vel.vx;
            arg0->pos_z += arg0->vel.vz;
            break;
        case LICKER_LAB_KD_DOWN_WAIT:
            if (arg0->hp < 0) {
                arg0->routine_3 = 0;
                arg0->routine_2++;
            } else {
                arg0->state_timer--;
                if (arg0->state_timer <= 0) {
                    arg0->anim_state = 0x10000300;
                    arg0->state_timer = 0;
                    arg0->routine_3 = 3;
                }
            }
            break;
        case LICKER_LAB_KD_GETUP:
            arg0->state_timer++;
            if (arg0->body_height_ofs < -500) {
                arg0->body_height_ofs += 80;
            }
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400) != 0) {
                arg0->body_height_ofs = -500;
                arg0->surface_state = 3;
                arg0->col_flags &= 0x7F;
                licker_lab_damage_recover_select(arg0);
            }
            actor_apply_local_vel_xz(arg0, 0);
            break;
    }
}

void licker_lab_damage_knockdown_back(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_turn_toward_yaw();
    extern f32 sndmgr_queue_actor_sfx();
    extern void camutil_rotate_vec_y();
    extern s32 skelanim_step_mtx_keyframe();
    extern s32 licker_lab_spawn_damage_fx();
    extern s32 k_licker_lab_hit_fx_param_tbl;

    u8 temp_v1;
    void *temp_a1;
    void *temp_a1_2;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {
    case LICKER_LAB_KD_INIT:
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        sndmgr_queue_actor_sfx(7, arg0);
        licker_lab_spawn_damage_fx(arg0, (s32 *)((unsigned char *)&k_licker_lab_hit_fx_param_tbl + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 1);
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

    case LICKER_LAB_KD_FALL:
        (*(u8 *)((s8 *)(arg0) + (7))) += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) += 1;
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
    case LICKER_LAB_KD_DOWN_WAIT:
        if ((*(s16 *)((s8 *)(arg0) + (0x1F2))) < 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 0U;
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
            return;
        }
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000F00;
        (*(u8 *)((s8 *)(arg0) + (7))) = 3U;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
    case LICKER_LAB_KD_GETUP:
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x10100) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
            licker_lab_damage_recover_select(arg0);
        }
        return;
    }
}

void licker_lab_damage_flinch_heavy(LickerFlinchHeavyWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_yaw(LickerFlinchHeavyWork *, s16, s32);
    extern void sndmgr_queue_actor_sfx(s32, LickerFlinchHeavyWork *);
    extern void camutil_rotate_vec_y(s16, LickerHeavyFlinchVec *, LickerHeavyFlinchVec *);
    extern s32 skelanim_step_mtx_keyframe(LickerFlinchHeavyWork *, s32, s32, s32);
    extern void licker_lab_spawn_damage_fx(LickerFlinchHeavyWork *, LickerHeavyHitFxParam *, s32);
    extern LickerHeavyHitFxParam k_licker_lab_hit_fx_param_tbl[];

    LickerHeavyFlinchVec sp10;

    if (arg0->combat_flags & 0x20) {
        switch (arg0->routine.b.b3) {
        case LICKER_LAB_FLINCH_INIT:
            sndmgr_queue_actor_sfx(7, arg0);
            licker_lab_spawn_damage_fx(arg0, &k_licker_lab_hit_fx_param_tbl[arg0->hit_weapon_id], 1);
            arg0->spd.vx = 0x64;
            arg0->spd.vz = 0;
            arg0->spd.vy = 0;
            actor_turn_toward_yaw(arg0, arg0->target->rot_y, 0x80);
            arg0->anim_state = 0x08000300;
            arg0->routine.b.b3 = 1;
            arg0->ai_flags &= ~2;
        case LICKER_LAB_FLINCH_SLIDE:
            if (arg0->spd.vx > 0) {
                arg0->spd.vx -= 6;
            }
            camutil_rotate_vec_y(arg0->target->rot_y, &arg0->spd, &sp10);
            arg0->pos_x += sp10.vx;
            arg0->pos_z += sp10.vz;
            arg0->routine.b.b3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
            break;
        case LICKER_LAB_FLINCH_RECOVER:
            if (arg0->hp < 0) {
                arg0->routine.w = 0x03000000;
            } else {
                goto recover_select;
            }
            break;
        }
    } else {
        switch (arg0->routine.b.b3) {
        case LICKER_LAB_FLINCH_INIT:
            sndmgr_queue_actor_sfx(7, arg0);
            licker_lab_spawn_damage_fx(arg0, &k_licker_lab_hit_fx_param_tbl[arg0->hit_weapon_id], 0);
            arg0->spd.vx = 0x64;
            arg0->spd.vz = 0;
            arg0->spd.vy = 0;
            actor_turn_toward_yaw(arg0, arg0->target->rot_y + 0x800, 0x80);
            arg0->anim_state = 0x08000300;
            arg0->routine.b.b3 = 1;
            arg0->ai_flags &= ~2;
        case LICKER_LAB_FLINCH_SLIDE:
            if (arg0->spd.vx > 0) {
                arg0->spd.vx -= 6;
            }
            camutil_rotate_vec_y(arg0->target->rot_y, &arg0->spd, &sp10);
            arg0->pos_x += sp10.vx;
            arg0->pos_z += sp10.vz;
            arg0->routine.b.b3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
            break;
        case LICKER_LAB_FLINCH_RECOVER:
            if (arg0->hp >= 0) {
                recover_select:
                licker_lab_damage_recover_select(arg0);
            } else {
                arg0->routine.w = 0x03000000;
            }
            break;
        }
    }
}

void licker_lab_damage_fall_ceiling(LickerCeilingFallWork *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_mtx_keyframe(void *, s32, s32, s32);
    extern void licker_lab_set_floor_hitboxes(void *);
    extern void licker_lab_spawn_damage_fx(void *, void *, s32);
    extern LickerCeilingHitFxParam k_licker_lab_hit_fx_param_tbl[];

    s32 pad[2];

    switch (arg0->routine_3) {
    case LICKER_LAB_CFALL_INIT:
        arg0->col_flags |= 0x80;
        sndmgr_queue_actor_sfx(7, arg0);
        licker_lab_spawn_damage_fx(arg0, &k_licker_lab_hit_fx_param_tbl[arg0->hit_weapon_id], 0);
        arg0->vel_z = 0;
        arg0->vel_x = 0;
        arg0->vel_y = 0;
        arg0->anim_state = 0x13000000;
        arg0->ai_flags |= 2;
        arg0->pos_y += 1350;
        arg0->routine_3++;
    case LICKER_LAB_CFALL_AIRBORNE:
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        *((u8 *)arg0 + 0x1E9) = 0;
        if (arg0->pos_y < 0) {
            break;
        }
        arg0->wall_attach_mode = 0;
        licker_lab_set_floor_hitboxes(arg0);
        arg0->anim_state = 0x13000000;
        arg0->be_flg &= ~8;
        arg0->routine_3++;
    case LICKER_LAB_CFALL_IMPACT:
        arg0->routine_3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
        break;
    case LICKER_LAB_CFALL_CHECK_DEATH:
        if (arg0->hp < 0) {
            arg0->surface_state = 3;
            arg0->col_flags &= 0x7F;
            arg0->be_flg &= ~0xC;
            arg0->routine_2++;
            break;
        }
        arg0->anim_state = 0x10000000;
        arg0->routine_3++;
    case LICKER_LAB_CFALL_GETUP:
        arg0->routine_3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        break;
    case LICKER_LAB_CFALL_RECOVER:
        arg0->surface_state = 3;
        arg0->col_flags &= 0x7F;
        arg0->be_flg &= ~0xC;
        licker_lab_damage_recover_select(arg0);
        break;
    }
    if (arg0->pos_y + arg0->vel_y + 0x48 < arg0->floor_y) {
        arg0->vel_y += 0x30;
        arg0->pos_y += arg0->vel_y;
        arg0->pos_x += arg0->vel_x;
        arg0->pos_z += arg0->vel_z;
    } else {
        arg0->pos_y = arg0->floor_y;
    }
}

void licker_lab_select_death_reaction(void *arg0) {
    extern s32 g_player_actor;

    extern s32 actor_same_facing_hemi();

    if (((*(s32 *)((s8 *)(arg0) + (0x2BC))) != 0) || ((*(s32 *)((s8 *)(arg0) + (0x2C))) < (*(s16 *)((s8 *)(arg0) + (0x25E))))) {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 5;
        return;
    }
    if (actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF) {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 1;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
}

void licker_lab_die_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 g_player_actor;

    u8 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(arg0) + (5)));
    if (temp_v0 != 0xFF) {
        (*(u8 *)((s8 *)(arg0) + (0x2CB))) = temp_v0;
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        (*(s32 **)((s8 *)(arg0) + (0x2C4))) = &g_player_actor;
        actor_set_defeated_flag();
        licker_lab_disable_part_hitboxes(arg0);
        licker_lab_select_death_reaction(arg0);
    }
    ((s32 (*)(void *, s32, s32)) (&k_licker_lab_die_state_tbl)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])(arg0, arg1, arg2);
}

void licker_lab_die_front(void *arg0) {
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 licker_lab_spawn_damage_fx();
    extern u8 k_licker_lab_hit_fx_param_tbl[];

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case LICKER_LAB_DIE_FRONT_INIT:
        g_licker_lab_active_tongue_id = 0;
        sndmgr_queue_actor_sfx(8, arg0);
        licker_lab_spawn_damage_fx(arg0, k_licker_lab_hit_fx_param_tbl + (*(u8 *)((s8 *)arg0 + 0x2CB) * 8), 0);
        *(s32 *)arg0 |= 2;
        *(u8 *)((s8 *)arg0 + 6) += 1;
    case LICKER_LAB_DIE_FRONT_FALL:
        *(u8 *)((s8 *)arg0 + 6) += em_util_step_anim_move_surface(arg0, 0x14, 0, 0);
        if (*(s16 *)((s8 *)arg0 + 0x2D6) >= -0x3E7) {
            *(s16 *)((s8 *)arg0 + 0x2D6) -= 0x32;
        }
        break;
    case LICKER_LAB_DIE_FRONT_TWITCH_INIT:
        *(u8 *)((s8 *)arg0 + 6) += 1;
    case LICKER_LAB_DIE_FRONT_TWITCH:
        if (em_util_step_anim_secondary(arg0, 0xB, 0xF, 0) != 0) {
            *(s8 *)((s8 *)arg0 + 0x2B7) = 1;
            *(u8 *)((s8 *)arg0 + 6) += 1;
        }
        break;
    case LICKER_LAB_DIE_FRONT_SETTLE:
    case LICKER_LAB_DIE_FRONT_DONE:
        break;
    }
}

void licker_lab_die_back(void *arg0) {
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 licker_lab_spawn_damage_fx();
    extern s32 k_licker_lab_hit_fx_param_tbl;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case LICKER_LAB_DIE_BACK_INIT:
        sndmgr_queue_actor_sfx(8, arg0);
        licker_lab_spawn_damage_fx(arg0, (s32 *)((unsigned char *)&k_licker_lab_hit_fx_param_tbl + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 1);
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case LICKER_LAB_DIE_BACK_FALL:
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + em_util_step_anim_move_surface(arg0, 0x15, 0xF, 0));
        if ((*(s16 *)((s8 *)(arg0) + (0x2D6))) < -0x64) {
            (*(s16 *)((s8 *)(arg0) + (0x2D6))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x2D6))) + 0x19);
            return;
        }
        return;
    case LICKER_LAB_DIE_BACK_DONE:
        (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        break;
    }
}

void licker_lab_die_from_ceiling(void *arg0, s32 arg1, s32 arg2) {
    extern f32 sndmgr_queue_actor_sfx();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case LICKER_LAB_DIE_CEIL_FALL:
        licker_lab_damage_fall_ceiling(arg0, arg1, arg2);
        break;
    case LICKER_LAB_DIE_CEIL_SFX:
        sndmgr_queue_actor_sfx(8, arg0);
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;
        break;
    case LICKER_LAB_DIE_CEIL_TWITCH:
        if (em_util_step_anim_secondary(arg0, 0xB, 0xF, 0) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
            (*(u8 *)((s8 *)(arg0) + (6))) += 1;
        }
        break;
    }
}

void licker_lab_pl_attack_dispatch(void *arg0) {
    ((s32 (*)()) (&k_licker_lab_pl_attack_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void licker_lab_spawn_esp_world(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    LickerEspPosVec sv;
    void *temp_s0;

    temp_s0 = (s8 *)(*(s32 *)((s8 *)arg0 + 0x234)) + (arg5 * 0x178);
    gte_apply_matrix_sv_asm((s8 *)temp_s0 + 0x38, arg6, &sv);
    sv.vx += *(u16 *)((s8 *)temp_s0 + 0x4E);
    sv.vy += *(u16 *)((s8 *)temp_s0 + 0x52);
    sv.vz += *(u16 *)((s8 *)temp_s0 + 0x56);
    esp_spawn_basic((arg1 << 0x18) | (arg2 << 0x10) | arg3, (s16)arg4, &k_gte_identity_mtx, &sv);
}

void licker_lab_spawn_esp_part(void *arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4, s32 arg5, s32 arg6) {
    esp_spawn_basic((arg1 << 0x18) | (arg2 << 0x10) | arg3, arg4, (*(s32 *)((s8 *)(arg0) + (0x234))) + (arg5 * 0x178) + 0x38, arg6);
}

s16 licker_lab_calc_signed_angle_to_player(LickerAngleWork *arg0) {
    extern LickerAngleWork g_player_actor;
    extern s32 actor_atan2_xz(s32, s32, s32, s32);

    s16 d;
    s16 r;
    d = (actor_atan2_xz(arg0->x, arg0->z, g_player_actor.x, g_player_actor.z) - arg0->rot_y) & 0xFFF;
    r = d;
    if (d > 0x800) {
        r = d | 0xF000;
    }
    {
        s32 t;
        do {
            t = (s16)r;
        } while (0);
        return t;
    }
}
