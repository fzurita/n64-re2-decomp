/* game/player/pl_locomotion.c (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Player arena, actor IDs, stats, and collision/shadow geometry */
#define PL_ARENA_START_OFF          0x17800
#define PL_ARENA_END_OFF            0x3B800
#define PL_ADA_SKIN_BUF_SIZE        0x2800
#define PL_ARENA_MAGIC              0xD2706CA4

#define PL_ACTOR_HAIR_ID_MAX        10
#define PL_ACTOR_TOFU               0xD
#define PL_ACTOR_ADA                0xE
#define PL_ACTOR_SHERRY             0xF
#define PL_RUN_TURN_RATE_FINE       56
#define PL_RUN_TURN_RATE_CAUTION    48
#define PL_RUN_TURN_RATE_DANGER     24
#define PL_TYPE_PLAYER              0x80
#define PL_EQUIP_SLOT_NONE          0x80
#define PL_WPN_ID_MASK              0xFFF

#define PL_MAX_HP_STD               200
#define PL_MAX_HP_TOFU              400
#define PL_CHEAT_HEAL_HP            1000
#define PL_HP_CAUTION_MAX           100
#define PL_HP_CAUTION_THRESH        101
#define PL_HP_DANGER_MAX            20
#define PL_HP_DANGER_THRESH         21

#define PL_COL_HALF_W_STD           450
#define PL_COL_HEIGHT_STD           1530
#define PL_COL_HALF_W_FEMALE        350
#define PL_COL_HEIGHT_FEMALE        1350
#define PL_COL_HALF_W_SHERRY        250
#define PL_COL_HEIGHT_SHERRY        810

#define PL_SHADOW_W_STD             500
#define PL_SHADOW_H_STD             600
#define PL_SHADOW_W_FEMALE          420
#define PL_SHADOW_H_FEMALE          520
#define PL_SHADOW_W_SHERRY          370
#define PL_SHADOW_H_SHERRY          460

/* Part / IK / hair / coat constants */
#define PL_PART_BE_SKIN_OVERLAY     0x4000
#define PL_PART_BE_COAT_TAIL        0x40
#define PL_PART_BE_HAIR_CHAIN       0x41
#define PL_HEAD_IK_PITCH_LIMIT      0x60
#define PL_HEAD_IK_YAW_MAX          0x200
#define PL_HEAD_IK_YAW_LIMIT        0x138
#define PL_ADA_HOLSTER_OFS_X        0x42
#define PL_ADA_HOLSTER_OFS_Y        0x28E
#define PL_SHERRY_JACKET_OFS_Y      0x1AD
#define PL_HAIR_SEG0_OFS_X          0x28
#define PL_HAIR_SEG0_OFS_Y          0x170
#define PL_HAIR_SEG1_OFS_X          0x30
#define PL_HAIR_SEG1_OFS_Y          0x20
#define PL_HAIR_SEG2_OFS_X          0x5B
#define PL_HAIR_SEG2_OFS_Y          0x61
#define PL_HAIR_SEG3_OFS_Y          0x7F

/* Common / scenario / status / HUD / input flags */
#define PL_COMMON_FLAG_BANDAGE      0x3E
#define PL_COMMON_FLAG_SHERRY_COAT  0xFF
#define PL_SCENARIO_FLAG_ADA_HOLST  0x50

#define PL_STATUS_AIM_BIT           0x40
#define PL_STATUS_RECOIL_BIT        0x80
#define PL_STATUS_SLOW_ZONE         0x2000
#define PL_STATUS_ACTION_REQ        0x200000
#define PL_STATUS_NPC_PRESENT       0x10000000
#define PL_HUD_CLEAR_LOWER_BITS     0xFFE0
#define PL_COL_FLG_STAIRS           0x10

#define PL_KEY_FWD                  0x001
#define PL_KEY_RIGHT                0x002
#define PL_KEY_BACK                 0x004
#define PL_KEY_LEFT                 0x008
#define PL_KEY_TURN_LR              0x00A
#define PL_KEY_ACTION               0x080
#define PL_KEY_AIM                  0x100
#define PL_KEY_RUN                  0x200

/* Packed player routine words (r0=1, r1=substate) */
#define PL_RTN_IDLE                 RE2_RTN_MOVE_0
#define PL_RTN_WALK                 RE2_RTN_MOVE_1
#define PL_RTN_RUN                  RE2_RTN_MOVE_2
#define PL_RTN_WALK_BACK            RE2_BE4(0x01030000)
#define PL_RTN_TURN                 RE2_BE4(0x01040000)
#define PL_RTN_AIM                  RE2_BE4(0x01050000)
#define PL_RTN_WALK_SLOW            RE2_BE4(0x010A0000)

/* Animation, sound, water, tofu, and AI targeting constants */
#define PL_ANIM_INIT_POSE           RE2_BE4(0x02000000)
#define PL_ANIM_STEP_INIT           0x100
#define PL_ANIM_STEP_NORMAL         0x200
#define PL_ANIM_STATE_FLAGS_STD     0x700
#define PL_ANIM_SND_FOOTSTEP_BIT    0x4000
#define PL_ANIM_SND_FOOT_SIDE_BIT   0x2000

#define PL_TOFU_BASE_BLUE           0x80
#define PL_TOFU_SPEC_MASK           0x800000FF
#define PL_TOFU_POISON_TINT_MAX     0x40
#define PL_TOFU_POISON_TINT_CAP     0x41
#define PL_POISON_TICK_FRAMES       30
#define PL_WATER_SPLASH_HAND_Y      300
#define PL_WATER_DEEP_THRESH        500
#define PL_RUN_SPD_DAMP             17
#define PL_RUN_TURN_MIN_SPD         51

#define PL_ESP_SPLASH_BASE          0x1A000000
#define PL_ESP_SPLASH_MIN_SCALE     0x60C
#define PL_ESP_TOFU_CRUMB           0x01262000
#define PL_TOFU_CRUMB_XY_BIAS       0x100
#define PL_TOFU_CRUMB_Y_BIAS        0x2E8
#define PL_TOFU_CRUMB_ANG_BIAS      0x900

#define PL_HEAD_LOOK_DIST           7000
#define PL_HEAD_LOOK_HALF_ANG       1500
#define PL_HEAD_LOOK_PERIOD         45
#define PL_BACK_SCAN_DIST           5000
#define PL_BACK_SCAN_HALF_ANG       800
#define PL_BACK_SCAN_COOLDOWN       15
#define PL_ENEMY_UNTARGETABLE_MASK  0xE000
#define PL_LOOK_IGNORE_MASK         0xC000
#define PL_LOOK_LOW_PRIO_BIT        0x2000
#define PL_LOS_SCA_MASK             0x2080

typedef enum PlAnimSubStep {
    PL_ANIM_STEP_ENTER = 0,
    PL_ANIM_STEP_LOOP  = 1
} PlAnimSubStep;

typedef struct PlLocomotionActor {
    u8 pad0[4];
    Re2RoutineState routine;
    u8 actor_id;
    u8 actor_type;
    u8 pad0A[0x5C];
    u16 cdir_y;
    u8 pad68[0x10];
    u8 tex_info[0x40];
    u8 tex_page_a[4];
    u8 tex_page_b[4];
    s32 model_ptr_a;
    s32 model_ptr_b;
    u8 padC8[0x14];
    s32 tex_slot;
    u8 padE0[0x4C];
    s16 col_radius_x;
    s16 col_radius_z;
    s16 col_center_x;
    s16 col_center_z;
    s16 col_y_min;
    s16 col_half_w;
    s16 col_half_d;
    s16 col_y_max;
    u8 pad13C[0x68];
    s32 anim_chunk_ptr;
    u8 pad1A8[2];
    union {
        u16 id;
        struct {
            RE2_BE_PAIR(u8 hi, u8 lo);
        } b;
    } wpn_id;
    RE2_BE_PAIR(u16 col_flg, u16 col_flg_lo);
    u8 pad1B0[0x30];
    s16 move_spd;
    u8 pad1E2[6];
    Re2RoutineState anim_state;
    u8 pad1EC[1];
    s8 health_tier;
    u8 pad1EE[2];
    u16 pl_flg;
    s16 hp;
    u8 pad1F4[0xA];
    s16 max_hp;
    u8 pad200[8];
    u8 shadow_work[16];
    s32 anim_delta_ptr;
    s32 wpn_anim_a;
    s32 wpn_anim_b;
    u8 pad224[0x10];
    RE2_PTR_CELL(Re2PartsWork) parts;
    u8 pad238[0x18];
    RE2_PTR_CELL(void) aim_target;
    RE2_PTR_CELL(void) look_target;
    u8 pad258[4];
    s8 ik_flg;
    s8 head_part_idx;
    u8 pad25E[6];
    s16 neck_rot_x;
    u8 pad266[2];
    s16 neck_rot_y;
    u8 pad26A[2];
    s16 neck_rot_z;
    u8 pad26E[1];
    s8 invuln_timer;
    u8 pad270[0xA];
    s16 scale;
    u8 pad27C[8];
    s32 shadow_enabled;
    u8 pad288[0x18];
    RE2_PTR_CELL(void) pre_draw_cb;
    RE2_PTR_CELL(void) post_draw_cb;
} PlLocomotionActor;
typedef struct {
    u8 v[3];
} PlTurnRateTable;
typedef struct {
    u8 a[3];
} PlBackTurnRateTable;
typedef struct {
    s16 x, y, z;
} PlVec3s;
typedef RE2_PTR_CELL(Re2Actor) PlConeActorPtrCell;
typedef RE2_PTR_CELL(Re2Actor) PlLookActorPtrCell;

extern s32 k_tag_pl;
extern s32 k_tag_pl_tm3;
extern s32 g_arena_asset_work_buf;
extern s32 g_common_flags;
extern u16 k_pl_anim_delta_rom_ids[];
extern u16 k_pl_anim_chunk_rom_ids[];
extern u16 k_pl_model_rom_ids[];
extern u16 k_pl_tex_set_ids[];
extern u8 g_pl_poison_tint_level;
extern s32 g_pl_hand_part_saved_b4;
extern s32 g_pl_hand_part_saved_bc;
extern s32 g_pl_hand_part_saved_b8;
extern s32 g_pl_hand_part_saved_c0;
extern Re2StatusWork g_stat_work;
typedef void (*k_pl_main_state_table_PcFn)(Re2Actor *, s32, s32);
extern RE2_FPTR_CELL(k_pl_main_state_table_PcFn) k_pl_main_state_table[];
extern s32 g_pl_cheat_invincible_flag;
extern s32 g_scenario_flags;
typedef void (*k_pl_normal_input_table_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_pl_normal_input_table_PcFn) k_pl_normal_input_table[];
typedef void (*k_pl_normal_anim_table_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_pl_normal_anim_table_PcFn) k_pl_normal_anim_table[];
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern s8 k_analog_stick_deadzone_pos_y;
extern s8 k_analog_stick_deadzone_neg_y;
extern s8 k_analog_stick_run_thresh_y;
extern s32 g_analog_stick_mag;
extern s32 g_sca_last_hit_col_ptr;
extern u16 k_pl_idle_anim_ids[];
extern PlTurnRateTable k_pl_walk_turn_rates;
extern s16 k_pl_walk_anim_ids[];
extern u8 k_pl_run_anim_ids[];
extern PlBackTurnRateTable k_pl_walk_back_turn_rates;
extern u8 k_pl_walk_back_anim_ids[];
extern RE2_PTR_CELL(Re2Actor) g_enemy_ptr_list[];
extern RE2_PTR_CELL(Re2Actor) g_npc_enemy_ptr_list[];
extern u8 g_pl_head_look_timer;
extern u8 g_game_state[];

extern s32 rom_archive_load_entry(s32, void *, s32, void *);
extern u8 *rom_load_delta_stream(u16, u8 *);
extern u8 *rom_load_chunk_table(u16, u8 *);
extern void *skin_init_torso_limb_joints(PlLocomotionActor *, void *);
extern void wpn_load_model_and_anim(PlLocomotionActor *);
extern void bgm_ctrl_load_weapon_se_bank(u8);
extern void mdlutil_fixup_model_ptrs(void *);
extern s32 bitflag_test(void *, s32);
extern void t64rq_unregister_tex_range(void *, void *, const void *);
extern void *t64rq_load_texture_set(void *, void *, void *, s32, void *);
extern s32 t64rq_validate_mesh_tex_ids(void *, s32);
extern void t64rq_bind_secondary_tex_variant(PlLocomotionActor *, void *, s32);
extern void *skelanim_assign_part_buffer(PlLocomotionActor *, void *);
extern void *skelanim_init_skeleton_full(PlLocomotionActor *, void *, void *, s32);
extern void arena_set_align_mode(s32);
extern s32 statmenu_has_weapon_ammo(s32);
extern void ik_update_hair_chain_all(PlLocomotionActor *);
extern void ik_update_coat_tail_part(PlLocomotionActor *);
extern void skin_update_and_draw_torso(PlLocomotionActor *);
extern void ik_update_head_look_at(Re2Actor *, s32);
extern void pl_heal_hp(s32);
extern void wpn_update_ejected_part(Re2Actor *);
extern void wpn_update_grenade_break_anim(Re2Actor *);
extern void wpn_update_gatling_spin(Re2Actor *);
extern void wpn_bowgun_update_bolts(Re2Actor *);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s32 wpn_bowgun_reset_bolts(PlLocomotionActor *);
extern f32 fmath_rsqrtf(f32);
extern s32 col_pl_check_climb_drop(s32);
extern void analog_cam_update_yaw(void);
extern u8 actor_same_facing_hemi(Re2Actor *, Re2Actor *);
extern u32 gte_sqrt_u32(s32);
extern s32 sca_raycast_los(void *, void *, s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, s32);
extern s32 sca_trigger_stairs(void *, s32, void *);
extern void analog_pl_steer_heading(void *, u8);
extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern u8 actor_rand_u8(void);
extern s32 esp_spawn_basic(u32, s32, void *, void *);
extern void sndmgr_play_footstep_sfx(s32, s32, void *);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
void pl_update_hair_and_skirt(PlLocomotionActor *player);
void pl_post_draw_noop(void);
s32 pl_find_nearest_enemy_in_cone(Re2Actor *player, u32 max_dist, s16 half_angle);
void pl_update_head_look_target(Re2Actor *player, u32 max_dist, s16 half_angle);

void pl_init_model_and_state(PlLocomotionActor *player) {
    s32 buf;
    s32 saved_buf;
    u16 id_val;
    s32 sz;
    Re2PartsWork *p;
    s32 a, b, c, d;

    buf = g_arena_asset_work_buf + PL_ARENA_START_OFF;
    t64rq_unregister_tex_range(RE2_PTR(void, buf), RE2_PTR(void, g_arena_asset_work_buf + PL_ARENA_END_OFF), &k_tag_pl);
    buf = (buf + 7) & ~7;
    arena_set_align_mode(2);
    player->anim_delta_ptr = buf;
    buf = (RE2_PTR_ADDR(rom_load_delta_stream(k_pl_anim_delta_rom_ids[player->actor_id], RE2_PTR(u8, buf))) + 7) & ~7;
    player->anim_chunk_ptr = buf;
    buf = (RE2_PTR_ADDR(rom_load_chunk_table(k_pl_anim_chunk_rom_ids[player->actor_id], RE2_PTR(u8, buf))) + 7) & ~7;
    player->wpn_anim_b = 0;
    player->wpn_anim_a = 0;
    player->model_ptr_b = 0;
    player->model_ptr_a = 0;
    player->model_ptr_b = buf;
    buf += rom_archive_load_entry(k_pl_model_rom_ids[player->actor_id], RE2_PTR(void, buf), 1, &k_tag_pl_tm3);
    buf = (buf + 7) & ~7;
    mdlutil_fixup_model_ptrs(RE2_PTR(void, player->model_ptr_b));
    id_val = k_pl_tex_set_ids[player->actor_id];
    t64rq_validate_mesh_tex_ids(player->tex_info, id_val);
    buf = RE2_PTR_ADDR(t64rq_load_texture_set(RE2_PTR(void, buf), player->tex_page_a, player->tex_page_b, id_val, player->tex_info));
    player->tex_slot = -1;
    if (player->actor_id == PL_ACTOR_ADA) {
        saved_buf = buf;
        buf += PL_ADA_SKIN_BUF_SIZE;
    }
    buf = RE2_PTR_ADDR(skelanim_assign_part_buffer(player, RE2_PTR(void, buf)));
    ((Re2GameState *)g_game_state)->pl_parts_end = buf;
    buf = RE2_PTR_ADDR(skelanim_init_skeleton_full(player, RE2_PTR(void, buf), RE2_PTR(void, player->anim_chunk_ptr), 1));
    if (player->actor_id == PL_ACTOR_ADA) {
        skin_init_torso_limb_joints(player, RE2_PTR(void, saved_buf));
    }
    ((Re2GameState *)g_game_state)->pl_skel_end = buf;
    ((Re2GameState *)g_game_state)->gib_timer_flag = PL_ARENA_MAGIC;
    p = &RE2_PTR_GET(player->parts, Re2PartsWork)[11];
    a = p->tex_param_3;
    b = p->mesh_prim_a;
    c = p->mesh_vtx_b;
    d = p->mesh_prim_b;
    player->max_hp = PL_MAX_HP_STD;
    g_pl_hand_part_saved_b4 = a;
    g_pl_hand_part_saved_bc = b;
    g_pl_hand_part_saved_b8 = c;
    g_pl_hand_part_saved_c0 = d;
    if (player->actor_id == PL_ACTOR_TOFU) {
        player->max_hp = PL_MAX_HP_TOFU;
    }
    player->scale = FX_ONE;
    player->pl_flg = 0;
    if (g_stat_work.equip_slot_idx != PL_EQUIP_SLOT_NONE) {
        player->wpn_id.id = g_stat_work.equip_item_id;
    } else {
        player->wpn_id.id = 0;
    }
    wpn_load_model_and_anim(player);
    player->actor_type = PL_TYPE_PLAYER;
    ((Re2GameState *)g_game_state)->cur_pl_id = player->actor_id;
    ((Re2GameState *)g_game_state)->pl_poison_cnt = 0;
    bgm_ctrl_load_weapon_se_bank(player->wpn_id.b.lo);
    player->shadow_enabled = 1;
    player->col_y_min = -PL_COL_HEIGHT_STD;
    player->col_half_w = PL_COL_HALF_W_STD;
    player->col_half_d = PL_COL_HALF_W_STD;
    player->col_y_max = PL_COL_HEIGHT_STD;
    player->col_radius_x = PL_COL_HALF_W_STD;
    player->col_radius_z = PL_COL_HALF_W_STD;
    RE2_PTR_SET(player->pre_draw_cb, void, (void *)pl_update_hair_and_skirt);
    RE2_PTR_SET(player->post_draw_cb, void, (void *)pl_post_draw_noop);
    player->col_center_x = 0;
    player->col_center_z = 0;
    if (player->actor_id == PL_ACTOR_ADA) {
        RE2_PTR_GET(player->parts, Re2PartsWork)->flags |= PL_PART_BE_SKIN_OVERLAY;
    }
    g_pl_poison_tint_level = 0;
    if ((player->actor_id == 0 || player->actor_id == 2) && bitflag_test(&g_common_flags, PL_COMMON_FLAG_BANDAGE) != 0) {
        t64rq_bind_secondary_tex_variant(player, RE2_PTR_GET(player->parts, Re2PartsWork), 1);
    }
    if (statmenu_has_weapon_ammo(player->wpn_id.id & PL_WPN_ID_MASK) != 0) {
        player->pl_flg |= 1;
    }
}

void pl_update_hair_and_skirt(PlLocomotionActor *player) {
    if (((Re2GameState *)g_game_state)->scenario_flags >= 0) {
        u8 v = player->actor_id;
        if (v < PL_ACTOR_HAIR_ID_MAX && (v & 1)) {
            ik_update_hair_chain_all(player);
            return;
        }
    }
    if (player->actor_id == PL_ACTOR_ADA) {
        skin_update_and_draw_torso(player);
    }
    if (player->actor_id == PL_ACTOR_SHERRY) {
        if (bitflag_test(&g_common_flags, PL_COMMON_FLAG_SHERRY_COAT) != 0) {
            ik_update_coat_tail_part(player);
        }
    }
}

void pl_post_draw_noop(void) {

}

void pl_main_update(Re2Actor *player) {
    s32 pad[2];
    (void)&pad;
    if (g_pl_cheat_invincible_flag != 0) {
        pl_heal_hp(PL_CHEAT_HEAL_HP);
    }
    if (((Re2GameState *)g_game_state)->scenario_flags >= 0) {
        ((Re2GameState *)g_game_state)->status_flg &= ~PL_STATUS_RECOIL_BIT;
        ((Re2GameState *)g_game_state)->hud_flg &= PL_HUD_CLEAR_LOWER_BITS;
        if (player->invuln_timer & BIT_MASK_7) {
            player->invuln_timer--;
        }
        if (player->id == PL_ACTOR_TOFU) {
            Re2PartsWork *p = RE2_PTR_GET(player->parts, Re2PartsWork);
            u32 v = (u32)((player->hp << 15) / player->max_hp) >> 8;
            u32 rgb = (v << 16) | (v << 8);
            p->tint_color = rgb + PL_TOFU_BASE_BLUE;
            p->prim_ptr = rgb | PL_TOFU_SPEC_MASK;
            if (player->hp < 0) {
                p->tint_color = PL_TOFU_BASE_BLUE;
                p->prim_ptr = PL_TOFU_SPEC_MASK;
            }
            if (((Re2GameState *)g_game_state)->poison_flg != 0) {
                if (!(player->anim_state.bytes.routine_1 & 1)) {
                    g_pl_poison_tint_level++;
                }
                if (g_pl_poison_tint_level >= PL_TOFU_POISON_TINT_CAP) {
                    g_pl_poison_tint_level = PL_TOFU_POISON_TINT_MAX;
                }
            } else if (g_pl_poison_tint_level != 0 && !(player->anim_state.bytes.routine_1 & 1)) {
                g_pl_poison_tint_level--;
            }
            p->tint_color += g_pl_poison_tint_level << 16;
        }
        if (((Re2GameState *)g_game_state)->poison_flg != 0) {
            if ((u8)--((Re2GameState *)g_game_state)->player_poison_tick == INVALID_IDX_U8) {
                ((Re2GameState *)g_game_state)->player_poison_tick = PL_POISON_TICK_FRAMES;
                if (player->hp >= 2) {
                    player->hp--;
                }
            }
        }
        RE2_FPTR_GET(k_pl_main_state_table[player->routine.bytes.routine_0], k_pl_main_state_table_PcFn)(player, player->anim_chunk_ptr, player->anim_delta_ptr);
        pl_update_head_look_target((Re2Actor *)player, PL_HEAD_LOOK_DIST, PL_HEAD_LOOK_HALF_ANG);
        ik_update_head_look_at(player, player->rot_y.s);
        if ((player->status_flags & PL_WPN_ID_MASK) == WPN_BOWGUN) {
            wpn_bowgun_update_bolts(player);
        }
        wpn_update_grenade_break_anim(player);
        wpn_update_gatling_spin(player);
        wpn_update_ejected_part(player);
    }
}

void pl_state_init_setup(PlLocomotionActor *player) {
    s32 shadow_w;
    s32 shadow_h;
    Re2PartsWork *b;
    Re2PartsWork *base;
    u8 id;

    player->routine.sbytes.routine_0 = RE2_ROUTINE_MOVE;
    player->neck_rot_z = 0;
    player->neck_rot_y = 0;
    player->neck_rot_x = 0;
    player->invuln_timer = 0;
    RE2_PTR_SET(player->aim_target, void, player);
    RE2_PTR_SET(player->look_target, void, player);
    player->anim_state.s_word = PL_ANIM_INIT_POSE;
    skelanim_step_euler_keyframe(player, RE2_PTR(void, player->wpn_anim_a), RE2_PTR(void, player->wpn_anim_b), PL_ANIM_STEP_INIT);
    shadow_w = PL_SHADOW_W_STD;
    player->head_part_idx = 8;
    player->ik_flg = 0;
    b = &RE2_PTR_GET(player->parts, Re2PartsWork)[8];
    b->cur_rot_z = PL_HEAD_IK_PITCH_LIMIT;
    b->ang_vel_x = PL_HEAD_IK_PITCH_LIMIT;
    b->ik_limit_c = PL_HEAD_IK_YAW_MAX;
    b->col_ofs_x = 0;
    b->vel_y = 0;
    b->ik_limit_d = PL_HEAD_IK_YAW_LIMIT;
    id = player->actor_id;
    shadow_h = PL_SHADOW_H_STD;
    if (id == 1 || id == 3 || id == 5 || id == 7 || id == 9) {
        shadow_w = PL_SHADOW_W_FEMALE;
        shadow_h = PL_SHADOW_H_FEMALE;
        player->col_y_min = -PL_COL_HEIGHT_FEMALE;
        player->col_half_w = PL_COL_HALF_W_FEMALE;
        player->col_y_max = PL_COL_HEIGHT_FEMALE;
        player->col_half_d = PL_COL_HALF_W_FEMALE;
        player->col_radius_x = PL_COL_HALF_W_FEMALE;
        player->col_radius_z = PL_COL_HALF_W_FEMALE;
    }
    if (player->actor_id == PL_ACTOR_ADA) {
        player->col_y_min = -PL_COL_HEIGHT_FEMALE;
        player->col_half_w = PL_COL_HALF_W_FEMALE;
        player->col_y_max = PL_COL_HEIGHT_FEMALE;
        player->col_half_d = PL_COL_HALF_W_FEMALE;
        player->col_radius_x = PL_COL_HALF_W_FEMALE;
        player->col_radius_z = PL_COL_HALF_W_FEMALE;
        b = &RE2_PTR_GET(player->parts, Re2PartsWork)[15];
        base = RE2_PTR_GET(player->parts, Re2PartsWork);
        base[15].flags = 0;
        if (bitflag_test(&g_scenario_flags, PL_SCENARIO_FLAG_ADA_HOLST) != 0) {
            base[15].flags = 1;
        }
        shadow_w = PL_SHADOW_W_FEMALE;
        shadow_h = PL_SHADOW_H_FEMALE;
        RE2_PTR_SET(b->parent_mtx, void, base->world_mtx);
        b->local_tx = PL_ADA_HOLSTER_OFS_X;
        RE2_PTR_SET(b->parent_part, void, base);
        b->local_ty = -PL_ADA_HOLSTER_OFS_Y;
        b->local_tz = 0;
        b->rot_x = 0;
        b->rot_y_5a = 0;
        b->rot_z = 0;
        b->col_ofs_x = 0;
        b->vel_y = 0;
    }
    if (player->actor_id == PL_ACTOR_SHERRY) {
        player->col_y_min = -PL_COL_HEIGHT_SHERRY;
        player->col_half_w = PL_COL_HALF_W_SHERRY;
        player->col_y_max = PL_COL_HEIGHT_SHERRY;
        player->col_half_d = PL_COL_HALF_W_SHERRY;
        player->col_radius_x = PL_COL_HALF_W_SHERRY;
        player->col_radius_z = PL_COL_HALF_W_SHERRY;
        b = &RE2_PTR_GET(player->parts, Re2PartsWork)[15];
        base = RE2_PTR_GET(player->parts, Re2PartsWork);
        base[15].flags = 0;
        RE2_PTR_SET(b->parent_mtx, void, base->world_mtx);
        b->local_tx = 8;
        RE2_PTR_SET(b->parent_part, void, base);
        b->local_ty = -PL_SHERRY_JACKET_OFS_Y;
        b->local_tz = 0;
        b->rot_x = 0;
        b->rot_y_5a = 0;
        b->rot_z = 0;
        b->col_ofs_x = 0;
        b->vel_y = 0;
        base[15].flags |= PL_PART_BE_COAT_TAIL;
        if (bitflag_test(&g_common_flags, PL_COMMON_FLAG_SHERRY_COAT) != 0) {
            base[15].flags |= 1;
        }
        shadow_w = PL_SHADOW_W_SHERRY;
        shadow_h = PL_SHADOW_H_SHERRY;
    }
    if (player->actor_id == 1 || player->actor_id == 3 || player->actor_id == 5 || player->actor_id == 7 || player->actor_id == 9) {
        Re2PartsWork *base = RE2_PTR_GET(player->parts, Re2PartsWork);
        b = &RE2_PTR_GET(player->parts, Re2PartsWork)[15];
        base = RE2_PTR_GET(player->parts, Re2PartsWork);
        b[0].local_tx = -PL_HAIR_SEG0_OFS_X;
        b[0].local_ty = -PL_HAIR_SEG0_OFS_Y;
        b[0].local_tz = 0;
        b[0].col_ofs_x = 0;
        b[0].vel_y = 0;
        b[0].rot_y_5a = 0;
        b[0].flags |= PL_PART_BE_HAIR_CHAIN;
        b[1].local_tx = -PL_HAIR_SEG1_OFS_X;
        b[1].local_ty = -PL_HAIR_SEG1_OFS_Y;
        b[2].local_tx = -PL_HAIR_SEG2_OFS_X;
        b[2].local_ty = PL_HAIR_SEG2_OFS_Y;
        b[3].local_tx = -1;
        b[3].local_ty = PL_HAIR_SEG3_OFS_Y;
        b[1].local_tz = 0;
        b[1].col_ofs_x = 0;
        b[1].vel_y = 0;
        b[1].rot_y_5a = 0;
        b[2].local_tz = 0;
        b[2].col_ofs_x = 0;
        b[2].vel_y = 0;
        b[2].rot_y_5a = 0;
        b[3].local_tz = 0;
        b[3].col_ofs_x = 0;
        b[3].vel_y = 0;
        b[3].rot_y_5a = 0;
        b[1].flags |= PL_PART_BE_HAIR_CHAIN;
        b[2].flags |= PL_PART_BE_HAIR_CHAIN;
        b[3].flags |= PL_PART_BE_HAIR_CHAIN;
    }
    if (!(((Re2GameState *)g_game_state)->room_shadow_flg & 1)) {
        shadow_alloc_slot(player->shadow_work, 0, shadow_w | (shadow_h << 16), 0, &RE2_PTR_GET(player->parts, Re2PartsWork)->world_x.w);
    }
    if ((player->wpn_id.id & PL_WPN_ID_MASK) == WPN_BOWGUN) {
        wpn_bowgun_reset_bolts(player);
    }
}

void pl_state_normal_dispatch(Re2Actor *player) {
    RE2_FPTR_GET(k_pl_normal_input_table[player->routine.bytes.routine_1], k_pl_normal_input_table_PcFn)(player, ((Re2GameState *)g_game_state)->key_held, ((Re2GameState *)g_game_state)->pad_trig_18268);
    RE2_FPTR_GET(k_pl_normal_anim_table[player->routine.bytes.routine_1], k_pl_normal_anim_table_PcFn)(player, player->anim_chunk_ptr, player->anim_delta_ptr);
}

void pl_input_idle(PlLocomotionActor *player, u32 key_held, u32 key_trg) {
    s32 stick_y;

    if (((Re2Actor *)player)->routine.bytes.routine_2 == 0 || ((Re2Actor *)player)->anim_state.bytes.routine_1 == 0) {
        s32 hp = player->hp;
        s32 prev = player->health_tier;
        player->health_tier = 0;
        if (hp < PL_HP_CAUTION_THRESH) {
            player->health_tier = 1;
        }
        if (((Re2GameState *)g_game_state)->poison_flg != 0) {
            player->health_tier = 1;
        }
        if (hp < PL_HP_DANGER_THRESH) {
            player->health_tier = 2;
        }
        if (prev != player->health_tier) {
            ((Re2Actor *)player)->routine.bytes.routine_2 = 0;
        }
    }
    { s32 sx = ((Re2GameState *)g_game_state)->stick_x; if ((key_held & PL_KEY_TURN_LR) || sx < k_analog_stick_deadzone_neg_x || k_analog_stick_deadzone_pos_x < sx) {
        player->routine.word = PL_RTN_TURN;
    } }
    if (((Re2GameState *)g_game_state)->control_mode < 2) {
        stick_y = ((Re2GameState *)g_game_state)->stick_y;
    } else {
        s32 x = ((Re2GameState *)g_game_state)->stick_x;
        s32 xx = x * x;
        f32 f;
        stick_y = ((Re2GameState *)g_game_state)->stick_y;
        f = (f32)(xx + stick_y * stick_y);
        g_analog_stick_mag = (s32)(f * fmath_rsqrtf(f));
        stick_y = g_analog_stick_mag;
    }
    if ((key_held & PL_KEY_BACK) || stick_y < k_analog_stick_deadzone_neg_y) {
        player->routine.word = PL_RTN_WALK_BACK;
    }
    if ((key_held & PL_KEY_FWD) || k_analog_stick_deadzone_pos_y < stick_y) {
        player->routine.word = PL_RTN_WALK;
        if ((key_held & PL_KEY_RUN) || k_analog_stick_run_thresh_y < stick_y) {
            if (!(((Re2GameState *)g_game_state)->status_flg & PL_STATUS_SLOW_ZONE)) {
                player->routine.word = PL_RTN_RUN;
            }
        }
    }
    if ((key_held & PL_KEY_ACTION) || (key_trg & PL_KEY_ACTION)) {
        if (player->col_flg & PL_COL_FLG_STAIRS) {
            sca_trigger_stairs(player, PL_COL_HALF_W_STD, RE2_PTR(void, g_sca_last_hit_col_ptr));
            return;
        }
        if (col_pl_check_climb_drop(player->actor_id + 4) != 0) {
            return;
        }
        if (key_trg & PL_KEY_ACTION) {
            ((Re2GameState *)g_game_state)->status_flg |= PL_STATUS_ACTION_REQ;
        }
    }
    if ((key_held & PL_KEY_AIM) && (player->wpn_id.id & PL_WPN_ID_MASK)) {
        player->routine.word = PL_RTN_AIM;
    }
}

void pl_anim_idle(Re2Actor *player) {
    u32 v;

    switch (player->routine.bytes.routine_2) {
    case PL_ANIM_STEP_ENTER:
        v = k_pl_idle_anim_ids[player->anim_slot];
        player->routine.bytes.routine_2 = 1;
        player->anim_state.s_word = RE2_BE4((v << 24) + PL_ANIM_STATE_FLAGS_STD);
        player->anim_state.sbytes.routine_2 = 7;
        ((Re2GameState *)g_game_state)->status_flg &= ~PL_STATUS_RECOIL_BIT;
        ((Re2GameState *)g_game_state)->status_flg &= ~PL_STATUS_AIM_BIT;
    case PL_ANIM_STEP_LOOP:
        skelanim_step_euler_keyframe(player, RE2_PTR(void, player->anim_tbl), RE2_PTR(void, player->anim_data), PL_ANIM_STEP_NORMAL);
        break;
    }
}

void pl_input_walk(PlLocomotionActor *player, u32 key_held, u32 key_trg) {
    PlTurnRateTable tbl = k_pl_walk_turn_rates;
    s32 joy_y;

    if (player->routine.bytes.routine_2 == 0 || player->anim_state.bytes.routine_1 == 0) {
        s32 hp = player->hp;
        s32 prev = player->health_tier;
        player->health_tier = 0;
        if (hp <= PL_HP_CAUTION_MAX) {
            player->health_tier = 1;
        }
        if (((Re2GameState *)g_game_state)->poison_flg != 0) {
            player->health_tier = 1;
        }
        if (hp <= PL_HP_DANGER_MAX) {
            player->health_tier = 2;
        }
        if (prev != player->health_tier) {
            player->routine.bytes.routine_2 = 0;
        }
    }
    if (((Re2GameState *)g_game_state)->control_mode < 2) {
        joy_y = ((Re2GameState *)g_game_state)->stick_y;
    } else {
        s32 x = ((Re2GameState *)g_game_state)->stick_x;
        s32 xx = x * x;
        f32 f;
        joy_y = ((Re2GameState *)g_game_state)->stick_y;
        f = (f32)(xx + joy_y * joy_y);
        g_analog_stick_mag = (s32)(f * fmath_rsqrtf(f));
        joy_y = g_analog_stick_mag;
    }
    if (!(key_held & PL_KEY_FWD) && !(k_analog_stick_deadzone_pos_y < joy_y)) {
        s32 joy_x;
        analog_cam_update_yaw();
        player->routine.s_word = PL_RTN_IDLE;
        joy_x = ((Re2GameState *)g_game_state)->stick_x;
        if ((key_held & PL_KEY_TURN_LR) || (joy_x < k_analog_stick_deadzone_neg_x) || (k_analog_stick_deadzone_pos_x < joy_x)) {
            player->routine.s_word = PL_RTN_TURN;
        }
        if ((key_held & PL_KEY_BACK) || (joy_y < k_analog_stick_deadzone_neg_y)) {
            player->routine.s_word = PL_RTN_WALK_BACK;
        }
    } else {
        if (key_held & PL_KEY_RIGHT) {
            player->cdir_y += tbl.v[player->health_tier];
        } else if (key_held & PL_KEY_LEFT) {
            player->cdir_y -= tbl.v[player->health_tier];
        } else {
            analog_pl_steer_heading(player, tbl.v[player->health_tier]);
        }
        if ((key_held & PL_KEY_RUN) || (k_analog_stick_run_thresh_y < joy_y)) {
            if (!(((Re2GameState *)g_game_state)->status_flg & PL_STATUS_SLOW_ZONE)) {
                player->routine.s_word = PL_RTN_RUN;
            }
        }
        if (((Re2GameState *)g_game_state)->status_flg & PL_STATUS_SLOW_ZONE) {
            player->routine.s_word = PL_RTN_WALK_SLOW;
        }
        if ((key_held & PL_KEY_ACTION) || (key_trg & PL_KEY_ACTION)) {
            if (player->col_flg & PL_COL_FLG_STAIRS) {
                sca_trigger_stairs(player, PL_COL_HALF_W_STD, RE2_PTR(void, g_sca_last_hit_col_ptr));
                return;
            }
            if (col_pl_check_climb_drop(player->actor_id + 4) != 0) {
                return;
            }
            if (key_trg & PL_KEY_ACTION) {
                ((Re2GameState *)g_game_state)->status_flg |= PL_STATUS_ACTION_REQ;
            }
        }
        if (key_held & PL_KEY_AIM) {
            if (player->wpn_id.id & PL_WPN_ID_MASK) {
                player->routine.s_word = PL_RTN_AIM;
            }
        }
    }
}

void pl_anim_walk(Re2Actor *player) {
    Re2SVec sv;
    u32 flags;
    Re2PartsWork *p;

    switch (player->routine.bytes.routine_2) {
    case PL_ANIM_STEP_ENTER:
        player->anim_state.s_word = RE2_BE4((k_pl_walk_anim_ids[player->anim_slot] << 24) + PL_ANIM_STATE_FLAGS_STD);
        player->routine.bytes.routine_2 = 1;
        player->anim_state.sbytes.routine_2 = 7;
        ((Re2GameState *)g_game_state)->status_flg &= ~PL_STATUS_RECOIL_BIT;
        ((Re2GameState *)g_game_state)->status_flg &= ~PL_STATUS_AIM_BIT;
        ((Re2GameState *)g_game_state)->hud_flg |= 2;
    case PL_ANIM_STEP_LOOP:
        actor_extract_anim_root_delta(player, RE2_PTR(void, player->anim_tbl), RE2_PTR(void, player->anim_data), 0);
        skelanim_step_euler_keyframe(player, RE2_PTR(void, player->anim_tbl), RE2_PTR(void, player->anim_data), PL_ANIM_STEP_NORMAL);
        flags = *RE2_PTR_GET(player->keyframe_flg_ptr, u32);
        if (flags & PL_ANIM_SND_FOOTSTEP_BIT) {
            sndmgr_play_footstep_sfx(0, (((flags & PL_ANIM_SND_FOOT_SIDE_BIT) >> 13) * 3) + 4, player);
            ((Re2GameState *)g_game_state)->hud_flg |= 2;
        }
        if (player->water_y != 0 && (player->anim_state.bytes.routine_1 & 1)) {
            p = RE2_PTR_GET(player->parts, Re2PartsWork);
            sv.vx = 0;
            sv.vy = PL_WATER_SPLASH_HAND_Y;
            sv.vz = 0;
            if (player->water_y < p[11].world_y.w + PL_WATER_SPLASH_HAND_Y) {
                esp_spawn_basic(((actor_rand_u8() * 4) + PL_ESP_SPLASH_MIN_SCALE) | PL_ESP_SPLASH_BASE, player->rot_y.s, p[11].world_mtx, &sv);
            }
            p = RE2_PTR_GET(player->parts, Re2PartsWork);
            if (player->water_y < p[14].world_y.w + PL_WATER_SPLASH_HAND_Y) {
                esp_spawn_basic(((actor_rand_u8() * 4) + PL_ESP_SPLASH_MIN_SCALE) | PL_ESP_SPLASH_BASE, player->rot_y.s, p[14].world_mtx, &sv);
            }
        }
        break;
    }
    if (player->water_y < player->ground_y - PL_WATER_DEEP_THRESH) {
        player->vel_x -= player->vel_x / 3;
    }
    actor_apply_local_vel_xz(player, 0);
}

void pl_input_run(PlLocomotionActor *player, u32 key_held, u32 key_trg) {
    u8 sp[3] = { PL_RUN_TURN_RATE_FINE, PL_RUN_TURN_RATE_CAUTION, PL_RUN_TURN_RATE_DANGER };
    s32 mag;

    if (player->routine.bytes.routine_2 == 0 || player->anim_state.bytes.routine_1 == 0) {
        s32 hp = player->hp;
        s32 prev = player->health_tier;
        player->health_tier = 0;
        if (hp < PL_HP_CAUTION_THRESH) {
            player->health_tier = 1;
        }
        if (((Re2GameState *)g_game_state)->poison_flg != 0) {
            player->health_tier = 1;
        }
        if (hp < PL_HP_DANGER_THRESH) {
            player->health_tier = 2;
        }
        if (prev != player->health_tier) {
            player->routine.bytes.routine_2 = 0;
        }
    }

    if (((Re2GameState *)g_game_state)->control_mode < 2) {
        mag = ((Re2GameState *)g_game_state)->stick_y;
    } else {
        s32 x = ((Re2GameState *)g_game_state)->stick_x;
        f32 sq;
        mag = ((Re2GameState *)g_game_state)->stick_y;
        sq = (f32)(x * x + mag * mag);
        g_analog_stick_mag = (s32)(sq * fmath_rsqrtf(sq));
        mag = g_analog_stick_mag;
    }

    if ((!(key_held & PL_KEY_RUN) && !(k_analog_stick_run_thresh_y < mag)) || (!(key_held & PL_KEY_FWD) && k_analog_stick_deadzone_pos_y >= mag)) {
        s32 sx;
        analog_cam_update_yaw();
        player->routine.word = PL_RTN_IDLE;
        sx = ((Re2GameState *)g_game_state)->stick_x;
        if ((key_held & PL_KEY_TURN_LR) || sx < k_analog_stick_deadzone_neg_x || k_analog_stick_deadzone_pos_x < sx) {
            player->routine.word = PL_RTN_TURN;
        }
        if ((key_held & PL_KEY_BACK) || mag < k_analog_stick_deadzone_neg_y) {
            player->routine.word = PL_RTN_WALK_BACK;
        }
        if ((key_held & PL_KEY_FWD) || k_analog_stick_deadzone_pos_y < mag) {
            player->routine.word = PL_RTN_WALK;
        }
    } else if (((Re2GameState *)g_game_state)->status_flg & PL_STATUS_SLOW_ZONE) {
        player->routine.word = PL_RTN_WALK_SLOW;
    } else {
        if (player->move_spd >= PL_RUN_TURN_MIN_SPD) {
            if (key_held & PL_KEY_RIGHT) {
                player->cdir_y += sp[player->health_tier];
            } else if (key_held & PL_KEY_LEFT) {
                player->cdir_y -= sp[player->health_tier];
            } else {
                analog_pl_steer_heading(player, sp[player->health_tier]);
            }
        }
        if ((key_held & PL_KEY_ACTION) || (key_trg & PL_KEY_ACTION)) {
            if (player->col_flg & PL_COL_FLG_STAIRS) {
                sca_trigger_stairs(player, PL_COL_HALF_W_STD, RE2_PTR(void, g_sca_last_hit_col_ptr));
                return;
            }
            if (col_pl_check_climb_drop(player->actor_id + 4) != 0) {
                return;
            }
            if (key_trg & PL_KEY_ACTION) {
                ((Re2GameState *)g_game_state)->status_flg |= PL_STATUS_ACTION_REQ;
            }
        }
        if ((key_held & PL_KEY_AIM) && (player->wpn_id.id & PL_WPN_ID_MASK)) {
            player->routine.word = PL_RTN_AIM;
        }
    }
}

void pl_anim_run(Re2Actor *player) {
    Re2SVec sv;
    u32 tmp;
    Re2PartsWork *sub2;

    switch (player->routine.bytes.routine_2) {
        case PL_ANIM_STEP_ENTER:
            {
                u8 b = k_pl_run_anim_ids[player->anim_slot];
                player->routine.bytes.routine_2 = 1;
                player->anim_state.s_word = RE2_BE4((b << 24) + PL_ANIM_STATE_FLAGS_STD);
            }
            player->anim_state.sbytes.routine_2 = 7;
            ((Re2GameState *)g_game_state)->status_flg &= ~PL_STATUS_RECOIL_BIT;
            ((Re2GameState *)g_game_state)->status_flg &= ~PL_STATUS_AIM_BIT;
            ((Re2GameState *)g_game_state)->hud_flg |= 4;
        case PL_ANIM_STEP_LOOP:
            actor_extract_anim_root_delta(player, RE2_PTR(void, player->anim_tbl), RE2_PTR(void, player->anim_data), 0);
            skelanim_step_euler_keyframe(player, RE2_PTR(void, player->anim_tbl), RE2_PTR(void, player->anim_data), PL_ANIM_STEP_NORMAL);
            tmp = *RE2_PTR_GET(player->keyframe_flg_ptr, u32);
            if (tmp & PL_ANIM_SND_FOOTSTEP_BIT) {
                sndmgr_play_footstep_sfx(1, (((tmp & PL_ANIM_SND_FOOT_SIDE_BIT) >> 13) * 3) + 4, player);
                ((Re2GameState *)g_game_state)->hud_flg |= 4;
            }
            if (player->water_y != 0 && (player->anim_state.bytes.routine_1 & 1)) {
                Re2PartsWork *sub = RE2_PTR_GET(player->parts, Re2PartsWork);
                sv.vx = 0;
                sv.vy = PL_WATER_SPLASH_HAND_Y;
                sv.vz = 0;
                if (player->water_y < sub[11].world_y.w + PL_WATER_SPLASH_HAND_Y) {
                    esp_spawn_basic(((actor_rand_u8() * 4) + PL_ESP_SPLASH_MIN_SCALE) | PL_ESP_SPLASH_BASE, player->rot_y.s, sub[11].world_mtx, &sv);
                }
                sub = RE2_PTR_GET(player->parts, Re2PartsWork);
                if (player->water_y < sub[14].world_y.w + PL_WATER_SPLASH_HAND_Y) {
                    esp_spawn_basic(((actor_rand_u8() * 4) + PL_ESP_SPLASH_MIN_SCALE) | PL_ESP_SPLASH_BASE, player->rot_y.s, sub[14].world_mtx, &sv);
                }
            }
            if (player->id == PL_ACTOR_TOFU && (player->anim_state.bytes.routine_1 & 7) == 7) {
                s32 ang;
                sub2 = RE2_PTR_GET(player->parts, Re2PartsWork);
                sv.vx = PL_TOFU_CRUMB_XY_BIAS - actor_rand_u8() * 2;
                sv.vy = -PL_TOFU_CRUMB_Y_BIAS - actor_rand_u8() * 2;
                sv.vz = PL_TOFU_CRUMB_XY_BIAS - actor_rand_u8() * 2;
                ang = actor_rand_u8() * 2 - PL_TOFU_CRUMB_ANG_BIAS;
                esp_spawn_basic(PL_ESP_TOFU_CRUMB, (s16)(player->rot_y.s - ang), sub2[0].world_mtx, &sv);
                {
                    u32 p0 = RE2_PTR_ADDR(player);
                    if ((p0 << 1) & 1U) {
                        sub2 = (Re2PartsWork *)((u8 *)sub2 + p0);
                        player->vel_x = (s16)RE2_PTR_ADDR(sub2);
                    }
                }
            }
            break;
    }

    if (player->anim_slot < 2) {
        player->vel_x -= PL_RUN_SPD_DAMP;
    }
    if (player->water_y < player->ground_y - PL_WATER_DEEP_THRESH) {
        player->vel_x -= player->vel_x / 3;
    }
    actor_apply_local_vel_xz(player, 0);
}

void pl_input_walk_back(Re2Actor *player, u32 key_held, u32 key_trg) {
    PlBackTurnRateTable tbl;
    s32 stick_y;

    tbl = k_pl_walk_back_turn_rates;
    if (((Re2Actor *)player)->routine.bytes.routine_2 == 0 || ((Re2Actor *)player)->anim_state.bytes.routine_1 == 0) {
        s32 hp = player->hp;
        s32 prev = player->anim_slot;
        player->anim_slot = 0;
        if (hp < PL_HP_CAUTION_THRESH) {
            player->anim_slot = 1;
        }
        if (((Re2GameState *)g_game_state)->poison_flg != 0) {
            player->anim_slot = 1;
        }
        if (hp < PL_HP_DANGER_THRESH) {
            player->anim_slot = 2;
        }
        if (prev != player->anim_slot) {
            ((Re2Actor *)player)->routine.bytes.routine_2 = 0;
        }
    }
    if (((Re2GameState *)g_game_state)->control_mode < 2) {
        stick_y = ((Re2GameState *)g_game_state)->stick_y;
    } else {
        s32 x = ((Re2GameState *)g_game_state)->stick_x;
        s32 xx = x * x;
        f32 f;
        stick_y = ((Re2GameState *)g_game_state)->stick_y;
        f = (f32)(xx + stick_y * stick_y);
        g_analog_stick_mag = (s32)(f * fmath_rsqrtf(f));
        stick_y = g_analog_stick_mag;
    }
    if (!(key_held & PL_KEY_BACK) && !(stick_y < k_analog_stick_deadzone_neg_y)) {
        analog_cam_update_yaw();
        player->routine.word = PL_RTN_IDLE;
        {
            s32 sx = ((Re2GameState *)g_game_state)->stick_x;
            if ((key_held & PL_KEY_TURN_LR) || sx < k_analog_stick_deadzone_neg_x || k_analog_stick_deadzone_pos_x < sx) {
                player->routine.word = PL_RTN_TURN;
            }
        }
        if ((key_held & PL_KEY_FWD) || k_analog_stick_deadzone_pos_y < stick_y) {
            player->routine.word = PL_RTN_WALK;
        }
    } else {
        if (key_held & PL_KEY_RIGHT) {
            player->rot_y.u += tbl.a[player->anim_slot];
        } else if (key_held & PL_KEY_LEFT) {
            player->rot_y.u -= tbl.a[player->anim_slot];
        } else {
            analog_pl_steer_heading(player, tbl.a[player->anim_slot]);
        }
        if (key_trg & PL_KEY_ACTION) {
            ((Re2GameState *)g_game_state)->status_flg |= PL_STATUS_ACTION_REQ;
        }
        if ((key_held & PL_KEY_AIM) && (player->status_flags & PL_WPN_ID_MASK)) {
            player->routine.word = PL_RTN_AIM;
        }
    }
}

void pl_anim_walk_back(Re2Actor *player, s32 anim_chunk, s32 anim_delta) {
    u8 s0;
    s32 v1;

    switch (player->routine.bytes.routine_2) {
    case PL_ANIM_STEP_ENTER:
        player->anim_state.s_word = RE2_BE4((k_pl_walk_back_anim_ids[player->anim_slot] << 24) + PL_ANIM_STATE_FLAGS_STD);
        player->routine.bytes.routine_2 = 1;
        ((Re2GameState *)g_game_state)->status_flg &= ~PL_STATUS_RECOIL_BIT;
        ((Re2GameState *)g_game_state)->status_flg &= ~PL_STATUS_AIM_BIT;
        player->swing_mode = 0;
        player->swing_hit_flg = 0;
        ((Re2GameState *)g_game_state)->hud_flg |= 2;
    case PL_ANIM_STEP_LOOP:
        if (player->swing_hit_flg == 0) {
            if (player->anim_slot == 0) {
                if (pl_find_nearest_enemy_in_cone(player, PL_BACK_SCAN_DIST, PL_BACK_SCAN_HALF_ANG) != 0) {
                    if (player->swing_mode == 0) {
                        s0 = player->anim_state.bytes.routine_1;
                        player->anim_state.bytes.routine_0 = 1;
                        player->swing_mode = 1;
                        player->anim_state.sbytes.routine_2 = 7;
                        player->anim_state.bytes.routine_1 = 0;
                        actor_extract_anim_root_delta(player, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), 0);
                        player->anim_state.bytes.routine_1 = s0;
                        actor_extract_anim_root_delta(player, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), 0);
                    }
                } else if (player->swing_mode != 0) {
                    player->anim_state.bytes.routine_0 = 0;
                    player->swing_mode = 0;
                    player->anim_state.bytes.routine_1 /= 7;
                    s0 = player->anim_state.bytes.routine_1 * 7;
                    player->anim_state.sbytes.routine_2 = 7;
                    player->anim_state.bytes.routine_1 = 0;
                    actor_extract_anim_root_delta(player, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), 0);
                    player->anim_state.bytes.routine_1 = s0;
                    actor_extract_anim_root_delta(player, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), 0);
                }
                player->swing_hit_flg = PL_BACK_SCAN_COOLDOWN;
            }
        }
        player->swing_hit_flg--;
        actor_extract_anim_root_delta(player, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), 0);
        skelanim_step_euler_keyframe(player, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), PL_ANIM_STEP_NORMAL);
        v1 = *RE2_PTR_GET(player->keyframe_flg_ptr, s32);
        if (v1 & PL_ANIM_SND_FOOTSTEP_BIT) {
            sndmgr_play_footstep_sfx(0, (((u32)(v1 & PL_ANIM_SND_FOOT_SIDE_BIT) >> 13) * 3) + 4, player);
            ((Re2GameState *)g_game_state)->hud_flg |= 2;
        }
        if ((player->water_y != 0) && (player->anim_state.bytes.routine_1 & 1)) {
            PlVec3s sv;
            Re2PartsWork *p;
            p = RE2_PTR_GET(player->parts, Re2PartsWork);
            sv.x = 0;
            sv.y = PL_WATER_SPLASH_HAND_Y;
            sv.z = 0;
            if (player->water_y < p[11].world_y.w + PL_WATER_SPLASH_HAND_Y) {
                esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + PL_ESP_SPLASH_MIN_SCALE) | PL_ESP_SPLASH_BASE, player->rot_y.s, p[11].world_mtx, &sv);
            }
            p = RE2_PTR_GET(player->parts, Re2PartsWork);
            if (player->water_y < p[14].world_y.w + PL_WATER_SPLASH_HAND_Y) {
                esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + PL_ESP_SPLASH_MIN_SCALE) | PL_ESP_SPLASH_BASE, player->rot_y.s, p[14].world_mtx, &sv);
            }
        }
        break;
    }
    if (player->water_y < player->ground_y - PL_WATER_DEEP_THRESH) {
        player->vel_x -= player->vel_x / 3;
    }
    actor_apply_local_vel_xz(player, 0);
}

s32 pl_find_nearest_enemy_in_cone(Re2Actor *player, u32 max_dist, s16 half_angle) {
    Re2Actor *best = NULL;

    if (((Re2GameState *)g_game_state)->enemy_count != 0) {
        u32 min_dist = max_dist;
        PlConeActorPtrCell *pp = g_enemy_ptr_list;
        do {
            Re2Actor *ent = RE2_PTR_GET(*pp, Re2Actor);
            if ((ent->be_flg & 1) && !(ent->status_flags & PL_ENEMY_UNTARGETABLE_MASK)) {
                s32 dx = player->pos_x.w - ent->pos_x.w;
                s32 dz = player->pos_z.w - ent->pos_z.w;
                u32 dist = gte_sqrt_u32(dx * dx + dz * dz);
                s32 ok = 0;
                if (ent->hp >= 0) {
                    if (sca_raycast_los(&RE2_PTR_GET(player->parts, Re2PartsWork)[player->head_part_idx].world_x.w, &RE2_PTR_GET(ent->parts, Re2PartsWork)[ent->head_part_idx].world_x.w, PL_LOS_SCA_MASK, 1) == 0 &&
                        actor_calc_turn_step_xz(player, ent->pos_x.w, ent->pos_z.w, half_angle) == 0) {
                        ok = (actor_same_facing_hemi(player, ent) == 0);
                    }
                }
                if (ok != 0 && dist < min_dist) {
                    min_dist = dist;
                    best = ent;
                }
            }
            pp++;
            if (((u32)RE2_PTR_ADDR(pp) << 1) & 1U) { RE2_PTR_SET(*pp, Re2Actor, ent); }
        } while (pp != RE2_PTR_GET(((Re2GameState *)g_game_state)->enemy_list_end, PlConeActorPtrCell));
        if (best != NULL) {
            goto L_found;
        }
    }
    RE2_PTR_SET(player->target_actor, void, player);
    return 0;
L_found:
    RE2_PTR_SET(player->target_actor, void, best);
    return 1;
}

void pl_update_head_look_target(Re2Actor *player, u32 max_dist, s16 half_angle) {
    Re2GameState *g = (Re2GameState *)g_game_state;
    Re2Actor *best1 = NULL;
    u32 best2_dist = S32_MAX_VAL;
    Re2Actor *best2 = NULL;
    PlLookActorPtrCell *ep;
    u32 best1_dist;

    if (player->ik_flg & 1) {
        return;
    }
    if (--g_pl_head_look_timer != INVALID_IDX_U8) {
        return;
    }
    g_pl_head_look_timer = PL_HEAD_LOOK_PERIOD;
    if (g->enemy_count == 0 && !(g->status_flg & PL_STATUS_NPC_PRESENT)) {
        RE2_PTR_SET(player->hit_col_ptr, void, player);
        return;
    }
    best1_dist = max_dist;
    ep = g_npc_enemy_ptr_list;
    do {
        Re2Actor *e = RE2_PTR_GET(*ep, Re2Actor);
        if (!(e->be_flg & 1)) {
            ep++;
            continue;
        }
        if (!(e->status_flags & PL_LOOK_IGNORE_MASK)) {
            s32 ok = 0;
            u32 d = e->dist_to_player;
            if (sca_raycast_los(&RE2_PTR_GET(player->parts, Re2PartsWork)[player->head_part_idx].world_x.w, &RE2_PTR_GET(e->parts, Re2PartsWork)[e->head_part_idx].world_x.w, PL_LOS_SCA_MASK, 1) == 0) {
                ok = (actor_calc_turn_step_xz(player, e->pos_x.w, e->pos_z.w, half_angle) == 0);
            }
            if (ok != 0) {
                if (!(e->status_flags & PL_LOOK_LOW_PRIO_BIT)) {
                    if (d < best1_dist) {
                        best1_dist = d;
                        best1 = e;
                    }
                } else {
                    if (d < best2_dist) {
                        best2_dist = d;
                        best2 = e;
                    }
                }
            }
        }
        ep++;
    } while (ep != RE2_PTR_GET(g->enemy_list_end, PlLookActorPtrCell));

    if (best1 != NULL) {
        RE2_PTR_SET(player->hit_col_ptr, void, best1);
        return;
    }
    if (best2 != NULL) {
        RE2_PTR_SET(player->hit_col_ptr, void, best2);
        return;
    }
    RE2_PTR_SET(player->hit_col_ptr, void, player);
}
