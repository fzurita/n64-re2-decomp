/* Merged Pure-C TU: ovl23/ovl23_mod_03 (23 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_enums.h"

typedef enum SuperTyrantDoubleSlashStep {
    ST_DSLASH_INIT = 0,
    ST_DSLASH_SWING = 1,
    ST_DSLASH_DONE = 2
} SuperTyrantDoubleSlashStep;

typedef enum SuperTyrantChargeDashStep {
    ST_DASH_INIT = 0,
    ST_DASH_CHARGE = 1
} SuperTyrantChargeDashStep;

typedef enum SuperTyrantImpaleStep {
    ST_IMPALE_INIT = 0,
    ST_IMPALE_LUNGE = 1,
    ST_IMPALE_LIFT_SKEWER = 2
} SuperTyrantImpaleStep;

typedef enum SuperTyrantFinisherAlignStep {
    ST_FINISHER_ALIGN_INIT = 0,
    ST_FINISHER_ALIGN_PULL = 1,
    ST_FINISHER_ALIGN_HOLD = 2
} SuperTyrantFinisherAlignStep;

typedef enum SuperTyrantIntroStep {
    ST_INTRO_INIT = 0,
    ST_INTRO_WAIT_START = 1,
    ST_INTRO_RISE_PART1 = 2,
    ST_INTRO_RISE_PART2 = 3,
    ST_INTRO_PAUSE = 4,
    ST_INTRO_IDLE_WAIT = 5
} SuperTyrantIntroStep;

typedef enum SuperTyrantFlinchClass {
    ST_FLINCH_CLASS_STANDARD = 0,
    ST_FLINCH_CLASS_NONE = 1,
    ST_FLINCH_CLASS_HEAVY = 2
} SuperTyrantFlinchClass;

typedef enum SuperTyrantLightFlinchStep {
    ST_LIGHT_FLINCH_INIT = 0,
    ST_LIGHT_FLINCH_ANIM = 1,
    ST_LIGHT_FLINCH_DONE = 2
} SuperTyrantLightFlinchStep;

typedef enum SuperTyrantHeavyFlinchStep {
    ST_HEAVY_FLINCH_ANIM = 0,
    ST_HEAVY_FLINCH_DONE = 1
} SuperTyrantHeavyFlinchStep;

typedef enum SuperTyrantRocketCutStep {
    ST_ROCKET_CUT_INIT = 0,
    ST_ROCKET_CUT_WAIT_FIRE = 1,
    ST_ROCKET_CUT_SHOT_FAR = 2,
    ST_ROCKET_CUT_CAM_MID = 3,
    ST_ROCKET_CUT_SHOT_MID = 4,
    ST_ROCKET_CUT_CAM_CLOSE = 5,
    ST_ROCKET_CUT_SHOT_IMPACT = 6,
    ST_ROCKET_CUT_EXPLODE = 7,
    ST_ROCKET_CUT_GIB_BURST = 8,
    ST_ROCKET_CUT_FINISH = 9
} SuperTyrantRocketCutStep;

typedef enum SuperTyrantPlImpaledStep {
    ST_PL_IMPALED_INIT = 0,
    ST_PL_IMPALED_START_ANIM = 1,
    ST_PL_IMPALED_BLEED_LOOP = 2
} SuperTyrantPlImpaledStep;

typedef enum SuperTyrantPlKbFrontStep {
    ST_PL_KBF_INIT = 0,
    ST_PL_KBF_LAUNCH = 1,
    ST_PL_KBF_SLIDE_START = 2,
    ST_PL_KBF_SLIDE_ANIM = 3,
    ST_PL_KBF_DONE = 4,
    ST_PL_KBF_WALL_SLAM_START = 5,
    ST_PL_KBF_WALL_SLAM_ANIM = 6,
    ST_PL_KBF_DOWN_INIT = 7,
    ST_PL_KBF_DOWN_STRUGGLE = 8,
    ST_PL_KBF_GETUP_START = 9,
    ST_PL_KBF_GETUP_ANIM = 10,
    ST_PL_KBF_STAND_BLEND = 11
} SuperTyrantPlKbFrontStep;

typedef enum SuperTyrantPlKbBackStep {
    ST_PL_KBB_INIT = 0,
    ST_PL_KBB_LAUNCH = 1,
    ST_PL_KBB_GETUP_START = 2,
    ST_PL_KBB_GETUP_ANIM = 3,
    ST_PL_KBB_STAND_BLEND = 4
} SuperTyrantPlKbBackStep;

typedef struct {
    u32 be_flg;
    union {
        u32 w;
        struct {
            u8 routine_0;
            u8 routine_1;
            u8 routine_2;
            u8 routine_3;
        } b;
    } st;
    u8 pad08[0x1E0];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_state;
    u8 pad1EC[0x8];
    s16 action_timer;
    u8 pad1F6[0x96];
    u32 dist_to_player;
    u8 pad290[0x28];
    u16 ai_flags;
    u8 pad2BA[0xC];
    u8 attack_cooldown;
    u8 pad2C7;
    s16 claw_hit_x;
    s16 claw_hit_z;
    u8 pad2CC[0x4];
    s16 idle_timer;
} TyrantSlashWork;
typedef struct {
    u8 pad0[0x19A3C];
    u32 system_flg;
    u8 pad1[0x19A60 - 0x19A40];
    u32 stop_flg;
    u8 pad2[0x19AA8 - 0x19A64];
    s32 player_pos_x;
    s32 pad3;
    s32 player_pos_z;
    u8 pad4[0x19BB6 - 0x19AB4];
    u16 player_radius;
    u8 pad5[0x19C72 - 0x19BB8];
    s16 player_hp;
} TyrantSlashGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine;
    u8 pad08[0x5E];
    s16 rot_y;
    u8 pad68[0x181];
    u8 anim_frame;
    s8 anim_subframe;
    u8 pad1EB[9];
    s16 action_timer;
    u8 pad1F6[0xC2];
    u16 ai_flags;
    u8 pad2BA[0xE];
    s16 claw_hit_x;
    s16 claw_hit_z;
    u8 pad2CC[4];
    s16 idle_timer;
} TyrantDashWork;
typedef struct {
    u8 pad00[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
    u8 pad19AB4[0x19BB6 - 0x19AB4];
    u16 player_radius;
} TyrantDashGameState;
typedef struct {
    s16 x, y, z, pad;
} SVec;
typedef struct {
    s32 x, y, z;
} Vec32;
typedef struct EnemyWork EnemyWork;
struct EnemyWork {
    u32 be_flg;
    u32 routine_word;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0xCE];
    u16 body_radius;
    u8 pad138[0xB0];
    s8 anim_id;
    u8 anim_frame;
    u8 pad1EA[0xA];
    s16 action_timer;
    u8 pad1F6[0x2E];
    u32 anim_bank_a;
    u32 anim_bank_b;
    u8 pad22C[0x24];
    EnemyWork *grapple_actor;
    u8 pad254[0x64];
    u16 ai_flags;
    u8 pad2BA[0xC];
    s8 attack_cooldown;
};
typedef struct {
    u8 pad0[0x18538];
    u8 walk_enable_flg;
    u8 pad1[0x1571];
    s16 player_pos_x_lo;
    u8 pad2[6];
    s16 player_pos_z_lo;
} TyrantVictoryGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} TyrantAlignVec16;
typedef struct {
    s32 vx, vy, vz;
} VECTOR;
typedef struct {
    u8 pad0[0x19A80];
    u32 player_be_flg;
    u8 pad19A84[0x24];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} TyrantAlignGameState;
typedef struct {
    u32 be_flg;
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x181];
    s8 anim_frame;
    u8 pad1EA[0xA];
    s16 action_timer;
    s16 align_done;
} TyrantAlignWork;
typedef struct {
    u8 pad0[4];
    s32 routine_word;
    u8 pad8[0x1A2];
    u16 attr_flags;
    u8 pad1AC[0x3C];
    s8 anim_id;
    u8 anim_frame;
    u8 pad1EA[0xA];
    s16 action_timer;
    u8 pad1F6[0x7A];
    s16 phase_step;
    u8 pad272[0x60];
    s8 intro_flag;
} TyrantIntroWork;
typedef struct {
    u8 pad0[0x26C];
    u16 hit_flags;
    s8 react_type;
    u8 pad26F[0x49];
    u16 ai_flags;
    u8 pad2BA;
    s8 last_weapon_id;
    u8 pad2BC[8];
    s8 stagger_cnt;
    u8 pad2C5[0xB];
    s16 idle_timer;
} TyrantDamageWork;
typedef struct {
    u8 pad[0x19AA8];
    s32 player_pos_x;
    s32 pad19AAC;
    s32 player_pos_z;
} TyrantFlinchGameState;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x264];
        u32 cutscene_flags;
        u8 pad268[0x17F4];
        s32 status_flg;
        s32 stop_flg;
        u8 pad1A64[0x1C];
        s32 player_be_flg;
        u8 pad1A84[0x24];
        s32 player_pos_x;
        s32 player_pos_y;
        s32 player_pos_z;
        u8 pad1AB4[0x32];
        u16 player_rot_y;
        u8 pad1AE8[0x1CC];
        u8 *player_parts_ptr;
    } s18000;
    u8 pad_gap[0x8000 - 0x1CB8];
    struct {
        u8 pad0[0x15FC];
        s16 cur_cam_cut;
    } s20000;
} GameState;
typedef struct {
    u8 pad[0xE];
    u8 fade_cmd;
    u8 fade_trigger;
} TyrantFadeCtrl;
typedef struct {
    s32 flags;
    u8 pad04[0x174];
} TyrantPartSlot;
typedef struct {
    u32 flags;
    u8 pad04[2];
    u8 sub_state;
    u8 pad07[0x21];
    union {
        s32 l;
        struct {
            u16 hi, lo;
        } u;
    } pos_x;
    s32 pos_y;
    union {
        s32 l;
        struct {
            u16 hi, lo;
        } u;
    } pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x142];
    u16 attr_flags;
    u8 pad1AC[0x3C];
    s32 anim_state;
    u8 pad1EC[8];
    s16 timer;
    s16 fire_flag;
    u8 pad1F8[0xE];
    s8 rocket_timer;
    u8 pad207[0x2D];
    TyrantPartSlot *parts;
    u8 pad238[0x37];
    u8 invuln_flags;
    u8 pad270[2];
    s16 phase_step;
    u8 pad274[0x44];
    u16 ai_flags;
    u8 pad2BA[0x12];
    s16 saved_x;
    s16 saved_z;
    u8 pad2D0[2];
    s8 cutscene_flag;
} TyrantRocketWork;
typedef struct {
    s16 vx, vy, vz, pad;
} TyrantImpaledVec16;
typedef struct {
    u8 pad00[0x38];
    u8 world_mtx;
} TyrantImpaledPart;
typedef struct {
    u8 pad00[6];
    u8 routine_2;
    u8 pad07[0x5F];
    s16 rot_y;
    u8 pad68[0x180];
    s32 anim_state;
    u8 pad1EC[8];
    s16 blood_side_toggle;
    s16 blood_tick_cnt;
    u8 pad1F8[0x3C];
    TyrantImpaledPart *parts;
} TyrantPlayerImpaledWork;
typedef struct TyrantKnockbackFrontWork TyrantKnockbackFrontWork;
struct TyrantKnockbackFrontWork {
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
    s16 rot_y;
    u8 pad68[0x13C];
    s32 stand_anim_a;
    u8 pad1A8[4];
    u32 coll_flags;
    u8 pad1B0[0x30];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 vel_pad;
    s32 anim_state;
    u8 pad1EC[8];
    s16 action_timer;
    s16 anim_done;
    u8 pad1F8[0xE];
    s8 turn_active;
    u8 pad207[0x11];
    s32 stand_anim_b;
    u8 pad21C[8];
    s32 anim_bank_a;
    s32 anim_bank_b;
    u8 pad22C[0x24];
    TyrantKnockbackFrontWork *attacker;
    u8 pad254[8];
    u8 move_flags;
    u8 pad25D[0x12];
    u8 invuln_flags;
};
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad7[0x1D9];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    s32 anim_state;
    u8 pad1EC[0xA];
    s16 decel_timer;
    u8 pad1F8[0xE];
    s8 turn_active;
    u8 pad207[0x55];
    u8 move_flags;
    u8 pad25D[0x12];
    u8 invuln_flags;
} TyrantKnockbackBackWork;

extern s32 g_super_tyrant_lclaw_prev_x;
extern s32 g_super_tyrant_lclaw_prev_z;
extern s32 g_super_tyrant_rclaw_prev_x;
extern s32 g_super_tyrant_rclaw_prev_z;
extern s32 g_super_tyrant_rclaw_next_x;
extern s32 g_super_tyrant_rclaw_next_z;
extern SVec k_super_tyrant_impale_target_ofs;
extern Vec32 g_super_tyrant_impale_target_pos;
extern TyrantAlignVec16 k_super_tyrant_finisher_align_ofs;
extern s32 g_super_tyrant_flinch_bag_a_rem;
extern s32 g_super_tyrant_flinch_bag_a_bits;
extern s32 g_super_tyrant_flinch_bag_b_rem;
extern s32 g_super_tyrant_flinch_bag_b_bits;
extern s32 k_super_tyrant_damage_react_tbl;
extern s32 k_super_tyrant_move_exec_tbl;
extern s32 k_super_tyrant_death_cb;
extern s32 g_player_pos;
extern s32 k_gte_identity_mtx;
extern s32 g_pad_rumble_stop_req;
extern TyrantFadeCtrl g_screen_fade_ctrl;
extern s16 g_super_tyrant_rocket_saved_pl_x;
extern s16 g_super_tyrant_rocket_saved_pl_z;
extern u16 g_super_tyrant_rocket_saved_pl_rot;
extern s16 g_super_tyrant_rocket_saved_cut_id;
extern s32 k_super_tyrant_pl_grab_tbl;

extern void super_tyrant_damage_player(s32);
extern s32 actor_calc_turn_step_xz(TyrantDashWork *, s32, s32, s32);
extern void actor_extract_anim_root_delta(TyrantDashWork *, s32, s32, s32);
extern void actor_sync_grapple_origin(void *, s32, s32, s32);
extern s32 gte_sqrt_u32(s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void super_tyrant_anchor_foot_pos(void *, s32);
extern void super_tyrant_set_part_tint(void *, s32, s32, s32, s32);
extern s32 actor_atan2_xz();
extern s32 actor_turn_toward_yaw();
extern s32 super_tyrant_roll_flinch_bag(s32, void *, void *);
extern void super_tyrant_spawn_hit_blood(TyrantDamageWork *, s32, s32, s32, s32, s32);
extern void super_tyrant_tick_bleed_fx(TyrantDamageWork *);
extern void super_tyrant_tick_spark_fx(TyrantDamageWork *);
extern s32 rom_voice_play();
extern s32 actor_set_defeated_flag();
extern s32 esp_spawn_ext();
extern s32 esp_kill_by_bank_id();
extern s32 esp_kill_by_tag();
extern s32 camutil_switch_camera_cut();
extern s32 super_tyrant_init_gibs();
extern s32 super_tyrant_update_gibs();
extern void super_tyrant_spawn_gib_blood(void *);
extern s32 super_tyrant_place_gibs();
extern s32 super_tyrant_char_part();
extern s32 super_tyrant_position_player_front();
extern s32 actor_check_struggle_input(void);

void super_tyrant_double_slash_exec(TyrantSlashWork *arg0) {
    extern void actor_turn_toward_xz(TyrantSlashWork *, s32, s32, s32);
    extern s32 em_util_step_anim_move_xz(TyrantSlashWork *, s32, s32, s32);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, TyrantSlashWork *);
    extern s32 super_tyrant_check_claw_hit(TyrantSlashWork *, s32, s32, s32, s32, s32);
    extern void super_tyrant_stagger_player(TyrantSlashWork *);
    extern void super_tyrant_knockback_player(void *, s32, s32, s32);
    extern TyrantSlashGameState g_game_state;

    s32 hit;

    switch (arg0->st.b.routine_2) {
    case ST_DSLASH_INIT:
        arg0->action_timer = 0;
        arg0->anim_state.b.b1 = 0;
        arg0->st.b.routine_2++;
    case ST_DSLASH_SWING:
        arg0->claw_hit_x = g_super_tyrant_rclaw_prev_x;
        arg0->claw_hit_z = g_super_tyrant_rclaw_prev_z;
        hit = super_tyrant_check_claw_hit(arg0, 0xA, 0xF, 0x13, 0xAA, g_game_state.player_radius * 3);
        g_super_tyrant_rclaw_next_x = arg0->claw_hit_x;
        g_super_tyrant_rclaw_next_z = arg0->claw_hit_z;
        arg0->claw_hit_x = g_super_tyrant_lclaw_prev_x;
        arg0->claw_hit_z = g_super_tyrant_lclaw_prev_z;
        hit |= super_tyrant_check_claw_hit(arg0, 0x10, 0xF, 0x13, 0xAA, g_game_state.player_radius * 3) << 1;

        if (hit != 0) {
            pad_rumble_add_small(5, 0);
            pad_rumble_add_ramp(0x12, 0xC8, 0x28, 1);
            super_tyrant_damage_player(0x19);
            sndmgr_queue_actor_sfx(5, arg0);
            arg0->idle_timer = 0;
            arg0->attack_cooldown = 0x30;
            if (g_game_state.player_hp < 0) {
                arg0->ai_flags |= 8;
                g_game_state.system_flg |= 0x04000100;
                arg0->st.w = 0x01070000;
                g_game_state.stop_flg |= 0x01000000;
                super_tyrant_stagger_player(arg0);
            } else if (hit & 1) {
                super_tyrant_knockback_player(arg0, (s16)g_super_tyrant_rclaw_prev_x, (s16)g_super_tyrant_rclaw_prev_z, 0xA);
            } else {
                super_tyrant_knockback_player(arg0, (s16)g_super_tyrant_lclaw_prev_x, (s16)g_super_tyrant_lclaw_prev_z, 0x10);
            }
        }

        g_super_tyrant_rclaw_prev_x = g_super_tyrant_rclaw_next_x;
        g_super_tyrant_rclaw_prev_z = g_super_tyrant_rclaw_next_z;
        g_super_tyrant_lclaw_prev_x = arg0->claw_hit_x;
        g_super_tyrant_lclaw_prev_z = arg0->claw_hit_z;

        if (g_game_state.player_hp > 0x50 && (u32)(arg0->anim_state.b.b1 - 0xA) < 3U && arg0->dist_to_player >= 0xB55U) {
            arg0->st.w = 0x01010000;
            break;
        }
        if (arg0->anim_state.b.b1 == 0x1E && arg0->action_timer == 0) {
            actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x20);
            arg0->st.w = 0x01010000;
            break;
        }
        arg0->st.b.routine_2 += em_util_step_anim_move_xz(arg0, 4, 0xF, 0);
        actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 8);
        break;
    case ST_DSLASH_DONE:
        arg0->st.w = 0x01010000;
        break;
    }
}

void super_tyrant_charge_dash_think(void) {

}

void super_tyrant_charge_dash_exec(TyrantDashWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(TyrantDashWork *, s32, s32, s32);
    extern s32 em_util_step_anim_move_xz(TyrantDashWork *, s32, s32, s32);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, TyrantDashWork *);
    extern s32 super_tyrant_check_claw_hit(TyrantDashWork *, s32, s32, s32, s32, s32);
    extern void super_tyrant_spawn_world_esp(TyrantDashWork *, s32, s32, s32, s32, s32, SVECTOR *);
    extern void super_tyrant_knockback_player(void *, s32, s32, s32);
    extern TyrantDashGameState g_game_state;

    SVECTOR sv;

    switch (arg0->routine.b.b2) {
    case ST_DASH_INIT:
        arg0->action_timer = 0;
        arg0->anim_frame = 0;
        arg0->ai_flags |= 1;
        arg0->routine.b.b2++;
    case ST_DASH_CHARGE:
        if (arg0->anim_frame < 0x1B && actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x2BC) != 0) {
            arg0->anim_frame = 0x1B;
            arg0->anim_subframe = 0;
            arg0->ai_flags &= ~1;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        }
        if (arg0->anim_frame >= 0x16 && arg0->anim_frame <= 0x19) {
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            super_tyrant_spawn_world_esp(arg0, 1, 6, 0x800, arg0->rot_y, 9, &sv);
            super_tyrant_spawn_world_esp(arg0, 1, 6, 0x800, arg0->rot_y, 0xA, &sv);
            super_tyrant_spawn_world_esp(arg0, 1, 6, 0x800, arg0->rot_y, 0xB, &sv);
        }
        if (em_util_step_anim_move_xz(arg0, 8, 0xF, 0) != 0) {
            arg0->routine.w = 0x01010000;
            arg0->ai_flags &= ~1;
        }
        if (super_tyrant_check_claw_hit(arg0, 0xA, 0x1B, 0x21, 0x190, g_game_state.player_radius * 2) != 0) {
            super_tyrant_knockback_player(arg0, arg0->claw_hit_x, arg0->claw_hit_z, 0xA);
            sndmgr_queue_actor_sfx(5, arg0);
            arg0->idle_timer = 0;
            pad_rumble_add_small(4, 0);
            pad_rumble_add_ramp(0x12, 0xDC, 0x28, 1);
            super_tyrant_damage_player(0x1E);
        }
        if (arg0->anim_frame < 0x14) {
            actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x40);
        } else {
            actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x10);
        }
        break;
    }
}

void super_tyrant_impale_think(void) {

}

void super_tyrant_impale_exec(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern void actor_apply_grapple_offset(void *, s32, s32, s32);
    extern void em_util_move_toward_xz(void *, Vec32 *, s32);
    extern s32 em_util_step_anim_primary(void *, s32, s32, s32);
    extern void em_util_step_anim_move_xz(void *, s32, s32, s32);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern void camutil_rotate_vec_y(s16, SVec *, SVec *);
    extern s32 super_tyrant_check_claw_hit(void *, s32, s32, s32, s32, s32);
    extern void super_tyrant_stagger_player(void *);
    extern EnemyWork g_player_actor;

    SVec sp18 = k_super_tyrant_impale_target_ofs;
    EnemyWork *pl = &g_player_actor;
    s32 dx, dz;

    switch (*((u8 *)arg0 + 6)) {
    case ST_IMPALE_INIT:
        arg0->action_timer = 0;
        camutil_rotate_vec_y(arg0->rot_y, &sp18, &sp18);
        g_super_tyrant_impale_target_pos.x = arg0->pos_x + sp18.x;
        g_super_tyrant_impale_target_pos.z = arg0->pos_z + sp18.z;
        *((u8 *)arg0 + 6) += 1;
    case ST_IMPALE_LUNGE:
        if (super_tyrant_check_claw_hit(arg0, 0xA, 6, 0xA, 0xC8, pl->body_radius) != 0) {
            super_tyrant_stagger_player(arg0);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_ramp(0xC, 0xB4, 0x28, 0);
            sndmgr_queue_actor_sfx(5, arg0);
            if (!(arg0->ai_flags & 8)) {
                super_tyrant_damage_player(0xA);
            }
        }
        if (arg0->anim_frame == 0xF && !(arg0->ai_flags & 8)) {
            arg0->routine_word = 0x01010000;
            arg0->attack_cooldown = 0x1E;
        }
        em_util_step_anim_move_xz(arg0, 9, 3, 0);
        actor_turn_toward_xz(arg0, pl->pos_x, pl->pos_z, 0x20);
        if (arg0->ai_flags & 8) {
            em_util_move_toward_xz(&pl->pos_x, &g_super_tyrant_impale_target_pos, 0xC8);
        }
        dx = arg0->pos_x - g_super_tyrant_impale_target_pos.x;
        dz = arg0->pos_z - g_super_tyrant_impale_target_pos.z;
        gte_sqrt_u32(dx * dx + dz * dz);
        if (arg0->anim_frame == 0x29 && (arg0->ai_flags & 8)) {
            arg0->anim_frame = 0xA;
            *((u8 *)arg0 + 6) += 1;
        }
        break;
    case ST_IMPALE_LIFT_SKEWER:
        if (arg0->anim_frame == 0xB) {
            pad_rumble_add_small(6, 2);
            pad_rumble_add_ramp(0x1E, 0xF0, 0x78, 1);
            pad_rumble_add_large(0x32, 0x78, 0x1E);
            pad_rumble_add_ramp(0x14, 0xFF, 0x64, 0x60);
            pad_rumble_add_ramp(0x11, 0xB4, 0x32, 0x74);
            pl->grapple_actor = arg0;
            pl->rot_y = arg0->rot_y + 0x800;
            pl->anim_bank_a = arg0->anim_bank_a;
            pl->anim_bank_b = arg0->anim_bank_b;
            pl->routine_word = 0x05000000;
            actor_sync_grapple_origin(pl, arg1, arg2, 0);
            super_tyrant_set_part_tint(arg0, 8, 0xD0, 0x50, 0x50);
            super_tyrant_set_part_tint(arg0, 9, 0xD0, 0x50, 0x50);
            super_tyrant_set_part_tint(arg0, 0xA, 0xD0, 0x50, 0x50);
            super_tyrant_set_part_tint(arg0, 0xB, 0xD0, 0x50, 0x50);
        }
        arg0->anim_id = 3;
        if (em_util_step_anim_primary(arg0, 3, 3, 0) != 0) {
            if (arg0->ai_flags & 8) {
                arg0->routine_word = 0x01060000;
            } else {
                arg0->routine_word = 0x01010000;
            }
        }
        if (arg0->anim_frame >= 0xCU) {
            actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        } else {
            super_tyrant_anchor_foot_pos(arg0, 0);
        }
        break;
    }
}

void super_tyrant_victory_walk_think(void) {

}

void super_tyrant_victory_walk_exec(s32 arg0) {
    extern s32 em_util_step_anim_move_xz();
    extern TyrantVictoryGameState g_game_state;

    s32 var_v0;

    var_v0 = actor_atan2_xz((s32) g_game_state.player_pos_x_lo, (s32) g_game_state.player_pos_z_lo, (s32) (*(s16 *)((s8 *)(arg0) + (0x2A))), (s32) (*(s16 *)((s8 *)(arg0) + (0x32))));
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        if (g_game_state.walk_enable_flg != 0) {
            em_util_step_anim_move_xz(arg0, 1, 3, 0);
        }
        actor_turn_toward_yaw(arg0, (s16) var_v0, 8);
    }
}

void super_tyrant_finisher_align_think(void) {

}

void super_tyrant_finisher_align_exec(TyrantAlignWork *arg0) {
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern s16 em_util_move_toward_xz(void *, VECTOR *, s32);
    extern void em_util_step_anim_primary(TyrantAlignWork *, s32, s32, s32);
    extern void camutil_rotate_vec_y(s16, TyrantAlignVec16 *, TyrantAlignVec16 *);
    extern TyrantAlignGameState g_game_state;
    extern TyrantAlignWork g_player_actor;

    TyrantAlignVec16 sv = k_super_tyrant_finisher_align_ofs;
    VECTOR pos;

    camutil_rotate_vec_y(arg0->rot_y, &sv, &sv);
    pos.vx = arg0->pos_x + sv.vx;
    pos.vz = arg0->pos_z + sv.vz;
    switch (arg0->state.b.b2) {
    case ST_FINISHER_ALIGN_INIT:
        arg0->action_timer = 0;
        arg0->align_done = 0;
        arg0->be_flg |= 0xA;
        g_game_state.player_be_flg |= 0xA;
        arg0->state.b.b2++;
    case ST_FINISHER_ALIGN_PULL:
        if (++arg0->action_timer == 7) {
            arg0->action_timer = 0;
            arg0->state.b.b2++;
        }
        if (arg0->align_done == 0) {
            arg0->align_done = em_util_move_toward_xz(&g_player_actor.pos_x, &pos, 0x190);
        }
        actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x100);
        actor_turn_toward_xz(&g_player_actor, arg0->pos_x, arg0->pos_z, 0x100);
        arg0->anim_frame = 0;
        em_util_step_anim_primary(arg0, 2, 0xF, 0);
        break;
    case ST_FINISHER_ALIGN_HOLD:
        if (++arg0->action_timer == 0xF) {
            arg0->state.w = 0x01020000;
        }
        arg0->anim_frame = 0;
        em_util_step_anim_primary(arg0, 2, 0xF, 0);
        break;
    }
}

void super_tyrant_intro_think(void) {

}

void super_tyrant_intro_exec(TyrantIntroWork *arg0) {
    extern void em_util_step_anim_primary(void *, s32, s32, s32);
    extern s32 em_util_step_anim_move_xz(void *, s32, s32, s32);

    switch (*((u8 *)arg0 + 6)) {
    case ST_INTRO_INIT:
        arg0->anim_frame = 0;
        arg0->attr_flags |= 0x4000;
        em_util_step_anim_move_xz(arg0, 10, 0, 0);
        arg0->action_timer = 0;
        *((u8 *)arg0 + 6) += 1;
    case ST_INTRO_WAIT_START:
        if (arg0->phase_step == 1) {
            arg0->anim_frame = 1;
            arg0->intro_flag = 1;
            arg0->attr_flags &= 0xBFFF;
            *((u8 *)arg0 + 6) += 1;
        }
        return;
    case ST_INTRO_RISE_PART1:
        arg0->anim_id = 10;
        if (arg0->anim_frame < 16) {
            em_util_step_anim_move_xz(arg0, 10, 0, 0);
            return;
        }
        if (arg0->phase_step == 2) {
            *((u8 *)arg0 + 6) += 1;
        }
        return;
    case ST_INTRO_RISE_PART2:
        arg0->anim_id = 10;
        *((u8 *)arg0 + 6) += em_util_step_anim_move_xz(arg0, 10, 0, 0);
        break;
    case ST_INTRO_PAUSE:
        if (++arg0->action_timer >= 6) {
            *((u8 *)arg0 + 6) += 1;
        }
        break;
    case ST_INTRO_IDLE_WAIT:
        em_util_step_anim_primary(arg0, 10, 3, 1);
        break;
    default:
        return;
    }
    if (arg0->phase_step == 3) {
        arg0->routine_word = 0x01010000;
    }
}

void super_tyrant_select_damage_react(TyrantDamageWork *arg0) {
    u32 mode = 0;

    arg0->idle_timer = 0;
    arg0->stagger_cnt = 0;
    switch (arg0->last_weapon_id) {
    case WPN_HANDGUN_LEON:
    case WPN_HANDGUN_CLAIRE:
    case WPN_HANDGUN_CUSTOM:
        super_tyrant_spawn_hit_blood(arg0, 1, 0, 6, 0x2000, 3);
        mode = 1;
        break;
    case WPN_SHOTGUN:
        super_tyrant_spawn_hit_blood(arg0, 4, 0, 6, 0x2400, 3);
        super_tyrant_spawn_hit_blood(arg0, 2, 0, 6, 0x2300, 2);
        mode = 2;
        break;
    case WPN_SHOTGUN_CUSTOM:
        super_tyrant_spawn_hit_blood(arg0, 4, 0, 6, 0x2600, 3);
        super_tyrant_spawn_hit_blood(arg0, 4, 0, 6, 0x2500, 2);
        mode = 2;
        break;
    case WPN_GRENADE_EXPL:
        super_tyrant_spawn_hit_blood(arg0, 3, 4, 6, 0x1100, 7);
        mode = 2;
        break;
    case WPN_GRENADE_FLAME:
        super_tyrant_spawn_hit_blood(arg0, 5, 4, 6, 0x1100, 7);
        mode = 1;
    case WPN_FLAMETHROWER:
        arg0->react_type = 0;
        break;
    case WPN_GRENADE_ACID:
        super_tyrant_spawn_hit_blood(arg0, 3, 4, 9, 0x1100, 7);
        mode = 2;
        break;
    case WPN_BOWGUN:
        mode = 1;
        break;
    case WPN_MAGNUM:
    case WPN_MAGNUM_CUSTOM:
    case WPN_COLT_SAA:
        super_tyrant_spawn_hit_blood(arg0, 1, 0, 6, 0x2000, 3);
        break;
    case WPN_SPARK_SHOT:
        super_tyrant_tick_spark_fx(arg0);
        mode = 2;
        break;
    case WPN_SMG:
        super_tyrant_tick_bleed_fx(arg0);
        mode = 1;
        break;
    case WPN_GATLING_GUN:
        super_tyrant_tick_bleed_fx(arg0);
        break;
    case WPN_KNIFE:
    case WPN_ROCKET_LAUNCHER:
    case WPN_BERETTA:
        break;
    }

    if (arg0->ai_flags & 1) {
        arg0->react_type = 0;
        return;
    }
    switch (mode) {
    case ST_FLINCH_CLASS_STANDARD:
        if (super_tyrant_roll_flinch_bag(4, &g_super_tyrant_flinch_bag_a_rem, &g_super_tyrant_flinch_bag_a_bits) == 0) {
            arg0->react_type = 0;
            return;
        }
        if (arg0->hit_flags & 0x20) {
            arg0->react_type = 2;
        } else {
            arg0->react_type = 1;
        }
        break;
    case ST_FLINCH_CLASS_NONE:
        arg0->react_type = 0;
        break;
    case ST_FLINCH_CLASS_HEAVY:
        if (super_tyrant_roll_flinch_bag(3, &g_super_tyrant_flinch_bag_b_rem, &g_super_tyrant_flinch_bag_b_bits) == 0) {
            arg0->react_type = 0;
            return;
        }
        if (arg0->hit_flags & 0x20) {
            arg0->react_type = mode;
        } else {
            arg0->react_type = 1;
        }
        break;
    default:
        arg0->react_type = 0;
        break;
    }
}

s32 super_tyrant_damage(s32 arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(arg0) + (5)));
    if (temp_v0 != 0xFF) {
        (*(u8 *)((s8 *)(arg0) + (0x2BB))) = temp_v0;
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        super_tyrant_select_damage_react(arg0);
    }
    return ((s32 (*)(s32, s32, s32)) (&k_super_tyrant_damage_react_tbl)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])(arg0, arg1, arg2);
}

void super_tyrant_damage_ignore(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x298)));
    if ((*(u8 *)((s8 *)(arg0) + (4))) == 1) {
        ((s32 (*)()) (&k_super_tyrant_move_exec_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
        return;
    }
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
}

void super_tyrant_damage_flinch_light(void *arg0) {
    extern s32 actor_turn_toward_xz();
    extern s32 actor_rand_u8();
    extern s32 em_util_step_anim_move_xz();
    extern TyrantFlinchGameState g_game_state;

    switch (*(u8 *)((u8 *)arg0 + 7)) {
    case ST_LIGHT_FLINCH_INIT:
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(s16 *)((u8 *)arg0 + 0x1F4) = actor_rand_u8() & 1;
    case ST_LIGHT_FLINCH_ANIM:
        *(u8 *)((u8 *)arg0 + 7) += em_util_step_anim_move_xz(arg0, *(s16 *)((u8 *)arg0 + 0x1F4) + 6, 3, 0);
        actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 8);
        break;
    case ST_LIGHT_FLINCH_DONE:
        *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
        break;
    }
}

void super_tyrant_damage_flinch_heavy(void *arg0) {
    extern s32 em_util_step_anim_move_xz();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case ST_HEAVY_FLINCH_ANIM:
        (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + em_util_step_anim_move_xz(arg0, 5, 0xF, 0));
        return;
    case ST_HEAVY_FLINCH_DONE:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        return;
    }
}

void super_tyrant_die(void) {
    ((s32 (*)()) k_super_tyrant_death_cb)();
}

void super_tyrant_die_rocket_cutscene(TyrantRocketWork *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern s32 esp_spawn_basic();
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_ramp();
    extern s32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();
    extern GameState g_game_state;

    SVECTOR sp10;
    u8 *pl = g_game_state.s18000.player_parts_ptr;
    TyrantPartSlot *parts = arg0->parts;

    switch (arg0->sub_state) {
    case ST_ROCKET_CUT_INIT: {
        u16 ox = arg0->pos_x.u.lo;
        u16 oz = arg0->pos_z.u.lo;
        u16 px, pz, pr;
        arg0->pos_x.l = -0x38D3;
        arg0->pos_z.l = -0x392C;
        arg0->rot_y = 0x598;
        arg0->fire_flag = 0;
        arg0->rocket_timer = 0;
        arg0->flags |= 0xA;
        arg0->anim_state = 0x050A0000;
        arg0->saved_x = ox;
        arg0->saved_z = oz;
        arg0->invuln_flags |= 0x80;
        arg0->ai_flags |= 4;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
        g_pad_rumble_stop_req = 1;
        px = (u16)g_game_state.s18000.player_pos_x;
        pz = (u16)g_game_state.s18000.player_pos_z;
        g_game_state.s18000.player_pos_x = -0x4A51;
        g_game_state.s18000.player_pos_y = 0xC8;
        g_game_state.s18000.player_pos_z = -0x517D;
        pr = g_game_state.s18000.player_rot_y;
        g_game_state.s18000.player_rot_y = 0x1151;
        g_game_state.s18000.stop_flg |= 0x80000000U;
        g_game_state.s18000.stop_flg |= 0x01000000U;
        g_game_state.s18000.status_flg |= 0x10;
        g_super_tyrant_rocket_saved_pl_x = px;
        g_super_tyrant_rocket_saved_pl_z = pz;
        g_super_tyrant_rocket_saved_pl_rot = pr;
        g_super_tyrant_rocket_saved_cut_id = g_game_state.s20000.cur_cam_cut;
        g_game_state.s18000.status_flg |= 0x100;
        camutil_switch_camera_cut(0xB);
        g_screen_fade_ctrl.fade_trigger = 1;
        arg0->phase_step = 1;
        arg0->timer = 0;
        arg0->sub_state += 1;
    }
    case ST_ROCKET_CUT_WAIT_FIRE:
        if (arg0->fire_flag != 0) {
            g_game_state.s18000.cutscene_flags |= 0x100;
        } else {
            g_game_state.s18000.cutscene_flags |= 0x140;
            arg0->rocket_timer = 1;
        }
        if (arg0->rocket_timer == 8) {
            esp_kill_by_bank_id(2, 0xD, 0);
        }
        if (arg0->rocket_timer > 0) {
            arg0->rocket_timer += 1;
        }
        if (arg0->phase_step == 2) {
            arg0->fire_flag = 1;
            g_game_state.s18000.stop_flg &= ~0x80000000U;
        }
        if (arg0->phase_step != 3) {
            break;
        }
        g_game_state.s18000.stop_flg |= 0x80000000U;
        camutil_switch_camera_cut(8);
        g_screen_fade_ctrl.fade_trigger = 1;
        g_game_state.s18000.player_be_flg |= 0x80400;
        super_tyrant_position_player_front(arg0, 0x2710);
        arg0->timer = 0;
        arg0->sub_state += 1;
    case ST_ROCKET_CUT_SHOT_FAR:
        sp10.vx = 0x258;
        sp10.vz = 0x190;
        sp10.vy = 0;
        if (arg0->timer == 1) {
            esp_spawn_ext(0x020D1000, 0x80, pl + 0x1060, &sp10);
            sndmgr_queue_sfx_3d(0x01000001, &g_player_pos);
        }
        if (arg0->timer == 0xF) {
            g_game_state.s18000.stop_flg |= 0x10000000;
        }
        arg0->timer += 1;
        if (arg0->timer == 0x28) {
            arg0->sub_state += 1;
        }
        break;
    case ST_ROCKET_CUT_CAM_MID:
        g_game_state.s18000.stop_flg &= ~0x10000000;
        esp_kill_by_bank_id(3, 0xA, 0);
        esp_kill_by_tag(0x80);
        camutil_switch_camera_cut(9);
        g_screen_fade_ctrl.fade_trigger = 1;
        super_tyrant_position_player_front(arg0, 0x1388);
        arg0->timer = 0;
        arg0->sub_state += 1;
    case ST_ROCKET_CUT_SHOT_MID:
        sp10.vx = 0x258;
        sp10.vz = 0x190;
        sp10.vy = 0;
        if (arg0->timer == 1) {
            esp_spawn_ext(0x020D1000, 0x81, pl + 0x1060, &sp10);
            sndmgr_queue_sfx_3d(0x01000001, &g_player_pos);
        }
        if (arg0->timer == 7) {
            g_game_state.s18000.stop_flg |= 0x10000000;
        }
        arg0->timer += 1;
        if (arg0->timer == 0x20) {
            arg0->sub_state += 1;
        }
        break;
    case ST_ROCKET_CUT_CAM_CLOSE:
        g_game_state.s18000.stop_flg &= ~0x10000000;
        esp_kill_by_bank_id(3, 0xA, 0);
        esp_kill_by_tag(0x81);
        camutil_switch_camera_cut(0xA);
        g_screen_fade_ctrl.fade_trigger = 1;
        super_tyrant_position_player_front(arg0, 0xBB8);
        arg0->timer = 0;
        arg0->sub_state += 1;
    case ST_ROCKET_CUT_SHOT_IMPACT:
        sp10.vx = 0x258;
        sp10.vz = 0x190;
        sp10.vy = 0;
        if (arg0->timer == 1) {
            esp_spawn_ext(0x270A1000, 0x82, pl + 0x1060, &sp10);
            sndmgr_queue_sfx_3d(0x01000001, &g_player_pos);
        }
        arg0->timer += 1;
        if (arg0->timer == 0xA) {
            arg0->sub_state += 1;
            esp_kill_by_tag(0x82);
            pad_rumble_add_small(6, 3);
            pad_rumble_add_ramp(0x3C, 0xFA, 0, 0);
        }
        break;
    case ST_ROCKET_CUT_EXPLODE:
        esp_kill_by_tag(0x82);
        g_screen_fade_ctrl.fade_cmd = 5;
        g_game_state.s18000.status_flg |= 4;
        arg0->flags |= 0x400;
        sp10.vx = arg0->pos_x.u.lo;
        sp10.vy = -0x708;
        sp10.vz = arg0->pos_z.u.lo;
        esp_spawn_basic(0x031F5000, 0, &k_gte_identity_mtx, &sp10);
        sndmgr_queue_sfx_3d(0x010A0001, &arg0->pos_x);
        sndmgr_queue_sfx_3d(0x020F0001, &arg0->pos_x);
        esp_kill_by_tag(0x90);
        esp_kill_by_tag(0x91);
        esp_kill_by_tag(0x92);
        esp_kill_by_tag(0x93);
        esp_kill_by_tag(0x94);
        esp_kill_by_tag(0x95);
        esp_kill_by_tag(0x96);
        esp_kill_by_tag(0x97);
        esp_kill_by_tag(0x98);
        esp_kill_by_tag(0x99);
        esp_kill_by_tag(0x9A);
        esp_kill_by_tag(0x9B);
        esp_kill_by_tag(0x9C);
        esp_kill_by_tag(0x9D);
        esp_kill_by_tag(0x9E);
        rom_voice_play(0, 3);
        g_game_state.s18000.status_flg |= 0x20;
        super_tyrant_init_gibs(arg0);
        super_tyrant_char_part(arg0, 0);
        super_tyrant_char_part(arg0, 3);
        super_tyrant_char_part(arg0, 5);
        super_tyrant_char_part(arg0, 7);
        super_tyrant_char_part(arg0, 0xD);
        super_tyrant_char_part(arg0, 0x14);
        arg0->timer = 0;
        arg0->attr_flags |= 0x4000;
        arg0->sub_state += 1;
    case ST_ROCKET_CUT_GIB_BURST:
        super_tyrant_update_gibs(arg0);
        if (arg0->timer++ < 0xE) {
            sp10.vx = arg0->pos_x.u.lo + ((s8)actor_rand_u8() * 0x14);
            sp10.vy = ((s8)actor_rand_u8() * 0x14) - 0x9C4;
            sp10.vz = arg0->pos_z.u.lo + ((s8)actor_rand_u8() * 0x14);
            esp_spawn_basic(0x031F5000, 0, &k_gte_identity_mtx, &sp10);
        }
        if (arg0->timer == 0x10) {
            g_game_state.s18000.status_flg &= ~4;
            parts[0].flags = 0;
            parts[3].flags = 0;
            parts[5].flags = 0;
            parts[7].flags = 0;
            parts[13].flags = 0;
            parts[20].flags = 0;
            super_tyrant_spawn_gib_blood(arg0);
        }
        if (!(g_game_state.s18000.status_flg & 0x20)) {
            actor_set_defeated_flag(arg0);
            g_game_state.s18000.player_pos_y = 0;
            g_game_state.s18000.player_pos_x = g_super_tyrant_rocket_saved_pl_x;
            g_game_state.s18000.player_pos_z = g_super_tyrant_rocket_saved_pl_z;
            g_game_state.s18000.player_rot_y = g_super_tyrant_rocket_saved_pl_rot;
            arg0->cutscene_flag = 0;
            arg0->sub_state += 1;
        }
        break;
    case ST_ROCKET_CUT_FINISH:
        if (arg0->phase_step == 4) {
            s32 r;
            g_screen_fade_ctrl.fade_cmd = 2;
            super_tyrant_place_gibs(arg0, arg0->saved_x, arg0->saved_z);
            r = g_super_tyrant_rocket_saved_cut_id;
            arg0->pos_x.l = arg0->saved_x;
            arg0->pos_z.l = arg0->saved_z;
            camutil_switch_camera_cut(r);
            g_screen_fade_ctrl.fade_trigger = 1;
            g_game_state.s18000.stop_flg &= ~0x80000000U;
            g_game_state.s18000.stop_flg &= ~0x01000000U;
            g_game_state.s18000.player_be_flg &= ~0x80400;
            arg0->sub_state += 1;
        }
        break;
    }
}

void super_tyrant_player_grab_update(void *arg0) {
    ((s32 (*)()) (&k_super_tyrant_pl_grab_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void super_tyrant_player_impaled(TyrantPlayerImpaledWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_grapple_offset(TyrantPlayerImpaledWork *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, TyrantImpaledVec16 *);
    extern void skelanim_step_euler_keyframe(TyrantPlayerImpaledWork *, s32, s32, s32);

    TyrantImpaledPart *parts = arg0->parts;
    TyrantImpaledVec16 sv;

    sv.vy = -300;
    sv.vz = 0;
    switch (arg0->routine_2) {
    case ST_PL_IMPALED_INIT:
        arg0->blood_side_toggle = 0;
        arg0->blood_tick_cnt = 0;
        sv.vx = 250;
        esp_spawn_basic(0x62300, 0, &parts->world_mtx, &sv);
        esp_spawn_basic(0x62300, 0, &parts->world_mtx, &sv);
        sv.vx = 250;
        esp_spawn_basic(0x62300, 0x800, &parts->world_mtx, &sv);
        esp_spawn_basic(0x62300, 0x800, &parts->world_mtx, &sv);
        arg0->routine_2++;
    case ST_PL_IMPALED_START_ANIM:
        arg0->anim_state = 0;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
        arg0->rot_y += 0x800;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        arg0->rot_y -= 0x800;
        arg0->routine_2++;
        break;
    case ST_PL_IMPALED_BLEED_LOOP:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
        if (((u8 *)&arg0->anim_state)[1] == 0x6C) {
            arg0->routine_2++;
        }
        if (++arg0->blood_tick_cnt == 2) {
            if (arg0->blood_side_toggle != 0) {
                sv.vx = 250;
            } else {
                sv.vx = -250;
            }
            arg0->blood_tick_cnt = 0;
            arg0->blood_side_toggle ^= 1;
        }
        if (((u8 *)&arg0->anim_state)[1] < 0x50) {
            esp_spawn_basic(0x32000, 0, &parts->world_mtx, &sv);
            esp_spawn_basic(0x62000, 0, &parts->world_mtx, &sv);
        }
        arg0->rot_y += 0x800;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        arg0->rot_y -= 0x800;
        break;
    }
}

void super_tyrant_player_knockback_front(TyrantKnockbackFrontWork *arg0) {
    extern void actor_turn_toward_xz(TyrantKnockbackFrontWork *, s32, s32, s32);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern s32 skelanim_step_euler_keyframe(TyrantKnockbackFrontWork *, s32, s32, s32);
    extern void super_tyrant_spawn_world_esp(TyrantKnockbackFrontWork *, s32, s32, s32, s32, s32, SVECTOR *);
    extern void super_tyrant_apply_knockback_vel(TyrantKnockbackFrontWork *, s16);

    SVECTOR sv;
    TyrantKnockbackFrontWork *tgt = arg0->attacker;
    s16 rot = tgt->rot_y;

    switch (arg0->routine.b.b2) {
    case ST_PL_KBF_INIT:
        arg0->anim_state = 0x03000300;
        sndmgr_queue_sfx_3d(0x04010001, &arg0->pos_x);
        arg0->routine.b.b2 = 1;
        arg0->action_timer = 5;
        arg0->vel_x = 0x2BC;
        arg0->invuln_flags |= 0x80;
        arg0->turn_active = 1;
        arg0->anim_done = 0;
        arg0->vel_z = 0;
        arg0->move_flags |= 0x12;
    case ST_PL_KBF_LAUNCH:
        super_tyrant_apply_knockback_vel(arg0, rot);
        if (arg0->anim_done == 0) {
            arg0->anim_done = skelanim_step_euler_keyframe(arg0, arg0->anim_bank_a, arg0->anim_bank_b, 0x400);
            if (arg0->anim_done == 0) {
                arg0->anim_done = skelanim_step_euler_keyframe(arg0, arg0->anim_bank_a, arg0->anim_bank_b, 0x400);
            }
        }
        if (--arg0->action_timer == 0) {
            arg0->routine.b.b2++;
        }
        arg0->vel_x -= 0x64;
        if (arg0->coll_flags & 1) {
            arg0->routine.b.b2 = 5;
            arg0->turn_active = 0;
        }
        break;
    case ST_PL_KBF_SLIDE_START:
        arg0->anim_state = 0x04000300;
        arg0->action_timer = 0;
        arg0->turn_active = 0;
        sndmgr_queue_sfx_3d(0x022A0001, &arg0->pos_x);
        arg0->routine.b.b2 = 3;
    case ST_PL_KBF_SLIDE_ANIM:
        super_tyrant_apply_knockback_vel(arg0, rot);
        {
            s32 r = skelanim_step_euler_keyframe(arg0, arg0->anim_bank_a, arg0->anim_bank_b, 0x400);
            r += skelanim_step_euler_keyframe(arg0, arg0->anim_bank_a, arg0->anim_bank_b, 0x400);
            arg0->routine.b.b2 += r;
        }
        sv.vz = 0;
        sv.vx = 0;
        sv.vy = 0x64;
        if ((u16)(arg0->action_timer++ - 5) < 8U) {
            super_tyrant_spawn_world_esp(arg0, 4, 0x55, 0x448, 0, 4, &sv);
            super_tyrant_spawn_world_esp(arg0, 4, 0x55, 0x448, 0, 7, &sv);
        }
        arg0->vel_x -= 0xA;
        if (arg0->vel_x < 0) {
            arg0->vel_x = 0;
        }
        break;
    case ST_PL_KBF_DONE:
        arg0->routine.w = 0x01000000;
        arg0->invuln_flags = 0;
        arg0->move_flags &= ~0x12;
        break;
    case ST_PL_KBF_WALL_SLAM_START:
        arg0->anim_state = 0x01000300;
        arg0->routine.b.b2++;
        sndmgr_queue_sfx_3d(0x04020001, &arg0->pos_x);
        sndmgr_queue_sfx_3d(0x02290001, &arg0->pos_x);
    case ST_PL_KBF_WALL_SLAM_ANIM:
        {
            s32 r = skelanim_step_euler_keyframe(arg0, arg0->anim_bank_a, arg0->anim_bank_b, 0x400);
            r += skelanim_step_euler_keyframe(arg0, arg0->anim_bank_a, arg0->anim_bank_b, 0x400);
            if (r != 0) {
                arg0->routine.b.b2++;
            }
        }
        break;
    case ST_PL_KBF_DOWN_INIT:
        arg0->anim_state = 0x05000300;
        arg0->action_timer = 0;
        arg0->routine.b.b2++;
    case ST_PL_KBF_DOWN_STRUGGLE:
        skelanim_step_euler_keyframe(arg0, arg0->anim_bank_a, arg0->anim_bank_b, 0x10400);
        {
            s32 d = actor_check_struggle_input() * 5 + 1;
            arg0->action_timer -= d;
        }
        if (arg0->action_timer < 0) {
            arg0->routine.b.b2 = 9;
        }
        break;
    case ST_PL_KBF_GETUP_START:
        arg0->anim_state = 0x02000300;
        arg0->invuln_flags = 0;
        arg0->routine.b.b2++;
    case ST_PL_KBF_GETUP_ANIM:
        if (skelanim_step_euler_keyframe(arg0, arg0->anim_bank_a, arg0->anim_bank_b, 0x400) != 0) {
            arg0->routine.b.b2 = 0xB;
            arg0->anim_state = 0x06000300;
        }
        break;
    case ST_PL_KBF_STAND_BLEND:
        if (skelanim_step_euler_keyframe(arg0, arg0->stand_anim_a, arg0->stand_anim_b, 0x10400) != 0 ||
            skelanim_step_euler_keyframe(arg0, arg0->stand_anim_a, arg0->stand_anim_b, 0x10400) != 0) {
            arg0->routine.b.b2 = 4;
        }
        break;
    }
    if (arg0->turn_active != 0) {
        actor_turn_toward_xz(arg0, tgt->pos_x, tgt->pos_z, 0x20);
    }
}

void super_tyrant_player_knockback_back(TyrantKnockbackBackWork *arg0) {
    extern f32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();
    extern s32 super_tyrant_apply_knockback_vel();

    s32 r;
    u16 temp_s2;

    temp_s2 = *(u16 *)((u8 *)(*(void **)((u8 *)arg0 + 0x250)) + 0x66);
    switch (arg0->routine_2) {
    case ST_PL_KBB_INIT:
        sndmgr_queue_sfx_3d(0x04020001, (u8 *)arg0 + 0x28);
        arg0->anim_state = 0x06000300;
        arg0->routine_2 = 1;
        arg0->decel_timer = 0xA;
        arg0->vel_x = 0x12C;
        arg0->vel_z = 0;
        arg0->invuln_flags |= 0x80;
        arg0->move_flags |= 0x12;
        arg0->turn_active = 1;
    case ST_PL_KBB_LAUNCH:
        super_tyrant_apply_knockback_vel(arg0, (s16)temp_s2);
        arg0->routine_2 += skelanim_step_euler_keyframe(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        if (--arg0->decel_timer > 0) {
            arg0->vel_x -= 0xF;
        } else {
            arg0->vel_x -= 0x19;
        }
        if (arg0->vel_x < 0) {
            arg0->vel_x = 0;
        }
        break;
    case ST_PL_KBB_GETUP_START:
        arg0->anim_state = 0x02000300;
        arg0->turn_active = 0;
        arg0->invuln_flags = 0;
        arg0->routine_2 += 1;
    case ST_PL_KBB_GETUP_ANIM:
        r = skelanim_step_euler_keyframe(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        r += skelanim_step_euler_keyframe(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        if (r != 0) {
            arg0->anim_state = 0x06000300;
            arg0->routine_2 += 1;
        }
        break;
    case ST_PL_KBB_STAND_BLEND:
        if (skelanim_step_euler_keyframe(arg0, *(s32 *)((u8 *)arg0 + 0x1A4), *(s32 *)((u8 *)arg0 + 0x218), 0x10400) != 0 ||
            skelanim_step_euler_keyframe(arg0, *(s32 *)((u8 *)arg0 + 0x1A4), *(s32 *)((u8 *)arg0 + 0x218), 0x10400) != 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01000000;
            arg0->invuln_flags = 0;
            arg0->move_flags &= 0xED;
        }
        break;
    }
    if (arg0->turn_active != 0) {
        actor_turn_toward_yaw(arg0, (s16)temp_s2, 0x20);
    }
}

void super_tyrant_end_stub(void) {

}
