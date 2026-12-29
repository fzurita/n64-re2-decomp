/* game/player/pl_locomotion.c (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef enum PlAnimSubStep {
    PL_ANIM_STEP_ENTER = 0,
    PL_ANIM_STEP_LOOP  = 1
} PlAnimSubStep;

typedef struct {
    s32 be_flg;
    u8 pad04[0xB0];
    s32 mesh_b4;
    s32 mesh_b8;
    s32 mesh_bc;
    s32 mesh_c0;
    u8 padC4[0xB4];
} PlInitPart;
typedef struct {
    u8 pad0[8];
    u8 actor_id;
    u8 actor_type;
    u8 pad0A[0x6E];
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
            u8 hi;
            u8 lo;
        } b;
    } wpn_id;
    u8 pad1AC[0x44];
    u16 pl_flg;
    u8 pad1F2[0xC];
    s16 max_hp;
    u8 pad200[0x18];
    s32 anim_delta_ptr;
    s32 wpn_anim_a;
    s32 wpn_anim_b;
    u8 pad224[0x10];
    PlInitPart *parts;
    u8 pad238[0x42];
    s16 scale;
    u8 pad27C[8];
    s32 shadow_enabled;
    u8 pad288[0x18];
    void *pre_draw_cb;
    void *post_draw_cb;
} PlInitWork;
typedef struct {
    u8 pad0[0x18270];
    u32 pl_arena_magic;
    s32 pl_parts_end;
    s32 pl_skel_end;
    u8 pad1827C[0x19AC];
    s16 pl_poison_cnt;
    u8 pad19C2A[0x79DE];
    s16 cur_pl_id;
} PlInitGameState;
typedef struct {
    u8 pad0[8];
    u8 equip_slot;
    u8 pad09;
    u8 equip_wpn_id;
} PlStatWork;
typedef struct {
    u8 pad0[0xB4];
    s32 mesh_b4;
    s32 mesh_b8;
    s32 mesh_bc;
    s32 mesh_c0;
} PlHandPartData;
typedef struct {
    u8 pad0[8];
    u8 actor_id;
} PlHairSkirtActor;
typedef struct {
    u8 pad0[0x19A60];
    s32 event_flg;
} PlHairSkirtGameState;
typedef struct {
    u8 pad0[0x19A5C];
    u32 status_flg;
    s32 event_flg;
    u8 pad19A64[0x16];
    u16 hud_flg;
    u8 pad19A7C[0x2B8];
    u16 poison_flg;
    u8 poison_timer;
} PlMainGameState;
typedef struct {
    u8 pad0[0x60];
    s32 tint_rgb;
    u8 pad64[0x68];
    u32 spec_rgba;
} PlTofuParts;
typedef struct {
    u8 pad0[4];
    u8 routine_0;
    u8 pad5[3];
    u8 actor_id;
    u8 pad9[0x5D];
    s16 cdir_y;
    u8 pad68[0x13C];
    s32 anim_chunk_ptr;
    u8 pad1A8[2];
    u16 wpn_id;
    u8 pad1AC[0x3D];
    u8 anim_frame;
    u8 pad1EA[8];
    s16 hp;
    u8 pad1F4[0xA];
    s16 max_hp;
    u8 pad200[0x18];
    s32 anim_delta_ptr;
    u8 pad21C[0x18];
    PlTofuParts *parts;
    u8 pad238[0x37];
    u8 invuln_timer;
} PlMainWork;
typedef struct {
    s32 be_flg;
    u8 pad04[0x18];
    s32 ofs_x;
    s32 ofs_y;
    s32 ofs_z;
    u8 pad28[0x10];
    u8 world_mat[0x14];
    u8 world_pos[0xC];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad5E[6];
    void *parent_mat;
    u8 pad68[0xC4];
    void *parent_part;
    s16 ik_angle_x;
    s16 ik_angle_y;
    s16 ik_min_x;
    s16 ik_max_x;
    s16 ik_max_y;
    s16 ik_limit_y;
    u8 pad13C[0x3C];
} PlPartWork;
typedef struct {
    u8 pad0[4];
    s8 routine_0;
    u8 pad05[3];
    u8 actor_id;
    u8 pad09[0x123];
    s16 col_radius_x;
    s16 col_radius_z;
    u8 pad130[4];
    s16 col_y_min;
    s16 col_half_w;
    s16 col_half_d;
    s16 col_y_max;
    u8 pad13C[0x6E];
    u16 wpn_id;
    u8 pad1AC[0x3C];
    s32 anim_state;
    u8 pad1EC[0x1C];
    u8 shadow_work[0x14];
    s32 wpn_anim_a;
    s32 wpn_anim_b;
    u8 pad224[0x10];
    PlPartWork *parts;
    u8 pad238[0x18];
    void *aim_target;
    void *look_target;
    u8 pad258[4];
    s8 ik_flg;
    s8 head_part_idx;
    u8 pad25E[6];
    s16 neck_rot_x;
    u8 pad266[2];
    s16 neck_rot_y;
    u8 pad26A[2];
    s16 neck_rot_z;
    u8 pad26E;
    s8 invuln_timer;
} PlSetupWork;
typedef struct {
    u8 pad0[0x18572];
    u8 room_shadow_flg;
} PlSetupGameState;
typedef struct {
    u8 pad0[0x18264];
    s32 key_held;
    s32 key_trg;
} PlDispatchGameState;
typedef struct {
    u8 pad0[5];
    u8 routine_1;
    u8 pad1[0x19E];
    s32 anim_chunk_ptr;
    u8 pad2[0x70];
    s32 anim_delta_ptr;
} PlDispatchWork;
typedef struct {
    u8 pad0[4];
    u32 routine_word;
    u8 actor_id;
    u8 pad09[0x1A1];
    u16 wpn_id;
    u16 col_flg;
    u8 pad1AE[0x3F];
    s8 health_tier;
    u8 pad1EE[4];
    s16 hp;
} PlIdleWork;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad07[0x1E2];
    u8 anim_frame;
} PlIdleSubWork;
typedef struct {
    u8 pad0[0x18210];
    s8 stick_x;
    s8 stick_y;
    u8 pad18212[0x184A];
    u32 status_flg;
    u8 pad19A60[0x2D4];
    u16 poison_flg;
    u8 pad19D36[0x7758];
    u8 analog_mode;
} PlInputGameState;
typedef struct {
    u8 pad[0x19A5C];
    s32 status_flg;
} PlAnimIdleGameState;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad1[0x1E1];
    union {
        s32 w;
        struct {
            u8 anim_id;
            u8 anim_frame;
            s8 hokan_flg;
            u8 mplay_flg;
        } b;
    } anim_state;
    u8 pad2[1];
    s8 health_tier;
    u8 pad3[0x2E];
    s32 wpn_anim_a;
    s32 wpn_anim_b;
} PlAnimIdleWork;
typedef struct {
    u8 pad0[4];
    union {
        s32 word;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 actor_id;
    u8 pad09[0x5D];
    u16 cdir_y;
    u8 pad68[0x142];
    u16 wpn_id;
    u16 col_flg;
    u8 pad1AE[0x3B];
    u8 anim_frame;
    u8 pad1EA[3];
    s8 health_tier;
    u8 pad1EE[4];
    s16 hp;
} PlWalkInputWork;
typedef struct {
    u8 pad0[0x18210];
    s8 stick_x;
    s8 stick_y;
    u8 pad18212[0x184A];
    s32 status_flg;
    u8 pad19A60[0x2D4];
    u16 poison_flg;
    u8 pad19D36[0x7758];
    u8 analog_mode;
} PlWalkGameState;
typedef struct {
    u8 v[3];
} PlTurnRateTable;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x19A5C];
    u32 status_flg;
    u8 pad19A60[0x1A];
    u16 hud_flg;
} PlWalkAnimGameState;
typedef struct {
    u8 pad0[0x38];
    u8 world_mat[0x18];
    s32 pos_y;
    u8 pad54[0x124];
} PlWalkPart;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad7[0x5F];
    s16 cdir_y;
    u8 pad68[0x140];
    s16 water_y;
    u8 pad1AA[0x36];
    s16 move_spd;
    u8 pad1E2[6];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            s8 b2;
            u8 b3;
        } b;
    } anim_state;
    u8 pad1EC;
    s8 health_tier;
    u8 pad1EE[0x26];
    u32 *anim_snd_flags;
    u8 pad218[4];
    s32 wpn_anim_a;
    s32 wpn_anim_b;
    u8 pad224[0x10];
    PlWalkPart *parts;
    u8 pad238[0x26];
    s16 ground_y;
} PlWalkAnimWork;
typedef struct {
    u8 pad0[4];
    union {
        u32 word;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 actor_id;
    u8 pad09[0x5D];
    u16 cdir_y;
    u8 pad68[0x142];
    u16 wpn_id;
    u16 col_flg;
    u8 pad1AE[0x32];
    s16 move_spd;
    u8 pad1E2[7];
    u8 anim_frame;
    u8 pad1EA[3];
    s8 health_tier;
    u8 pad1EE[4];
    s16 hp;
} PlRunInputWork;
typedef struct {
    u8 pad0[0x19A5C];
    u32 status_flg;
    u8 pad19A60[0x1A];
    u16 hud_flg;
} PlRunAnimGameState;
typedef struct {
    u8 pad0[0x38];
    u8 world_mat[0x1028];
    u8 rhand_world[0x18];
    s32 rhand_pos_y;
    u8 pad107C[0x44C];
    u8 lhand_world[0x18];
    s32 lhand_pos_y;
} PlRunParts;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 routine_3;
    u8 actor_id;
    u8 pad09[0x5D];
    s16 cdir_y;
    u8 pad68[0x140];
    s16 water_y;
    u8 pad1AA[0x36];
    s16 move_spd;
    u8 pad1E2[6];
    union {
        s32 w;
        struct {
            u8 anim_id;
            u8 anim_frame;
            s8 hokan_flg;
            u8 mplay_flg;
        } b;
    } anim_state;
    u8 pad1EC;
    s8 health_tier;
    u8 pad1EE[0x26];
    u32 *anim_snd_flags;
    u8 pad218[4];
    s32 wpn_anim_a;
    s32 wpn_anim_b;
    u8 pad224[0x10];
    PlRunParts *parts;
    u8 pad238[0x26];
    s16 ground_y;
} PlRunAnimWork;
typedef struct {
    u8 a[3];
} PlBackTurnRateTable;
typedef struct {
    u8 pad0[4];
    u32 routine_word;
    u8 pad08[0x5E];
    u16 cdir_y;
    u8 pad68[0x142];
    u16 wpn_id;
    u8 pad1AC[0x41];
    s8 health_tier;
    u8 pad1EE[4];
    s16 hp;
} PlWalkBackInputWork;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad07[0x1E2];
    u8 anim_frame;
} PlWalkBackSubWork;
typedef struct {
    s16 x, y, z;
} PlVec3s;
typedef struct {
    u8 pad0[0x1060];
    u8 rhand_world[0x18];
    s32 rhand_pos_y;
    u8 pad107C[0x44C];
    u8 lhand_world[0x18];
    s32 lhand_pos_y;
} PlWalkBackParts;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad07[0x5F];
    s16 cdir_y;
    u8 pad68[0x140];
    s16 water_y;
    u8 pad1AA[0x36];
    s16 move_spd;
    u8 pad1E2[6];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 anim_frame;
            s8 hokan_flg;
            u8 mplay_flg;
        } b;
    } u1E8;
    u8 pad1EC[1];
    s8 health_tier;
    u8 pad1EE[0x18];
    s8 enemy_near_flg;
    s8 scan_cooldown;
    u8 pad208[0xC];
    s32 *anim_snd_flags;
    u8 pad218[0x1C];
    PlWalkBackParts *parts;
    u8 pad238[0x26];
    s16 ground_y;
} PlWalkBackAnimWork;
typedef struct {
    u8 pad0[0x19A5C];
    s32 status_flg;
    u8 pad19A60[0x1A];
    u16 hud_flg;
} PlWalkBackGameState;
typedef struct {
    u8 pad0[0x4C];
    u8 world_pos[0x12C];
} PlConePart;
typedef struct {
    u32 be_flg;
    u8 pad4[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x176];
    u16 wpn_id;
    u8 pad1AC[0x46];
    s16 hp;
    u8 pad1F4[0x40];
    PlConePart *parts;
    u8 pad238[0x18];
    void *aim_target;
    u8 pad254[9];
    u8 head_part_idx;
} PlConeActor;
typedef struct {
    u8 pad0[0x1828C];
    PlConeActor **end;
    u8 pad18290[0x17E6];
    u8 enemy_count;
} PlConeGameState;
typedef struct {
    u8 pad0[0x4C];
    u8 world_pos[0x178 - 0x4C];
} PlLookPart;
typedef struct {
    u32 be_flg;
    u8 pad04[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x1AA - 0x34];
    u16 wpn_id;
    u8 pad1AC[0x234 - 0x1AC];
    PlLookPart *parts;
    u8 pad238[0x254 - 0x238];
    void *look_target;
    u8 pad258[4];
    u8 ik_flg;
    u8 head_part_idx;
    u8 pad25E[0x28C - 0x25E];
    u32 dist_to_pl;
} PlLookActor;
typedef struct {
    u8 pad0[0x1828C];
    PlLookActor **enemy_list_end;
    u8 pad18290[0x19A5C - 0x18290];
    u32 status_flg;
    u8 pad19A60[0x19A76 - 0x19A60];
    u8 enemy_count;
} PlLookGameState;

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
extern PlStatWork g_stat_work;
extern void (*k_pl_main_state_table[])(PlMainWork *, s32, s32);
extern s32 g_pl_cheat_invincible_flag;
extern s32 g_scenario_flags;
extern void (*k_pl_normal_input_table[])(void *, s32, s32);
extern void (*k_pl_normal_anim_table[])(void *, s32, s32);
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
extern PlConeActor *g_enemy_ptr_list[];
extern PlLookActor *g_npc_enemy_ptr_list[];
extern u8 g_pl_head_look_timer;
extern u8 g_game_state[];

extern s32 rom_archive_load_entry(u16, s32, s32, void *);
extern s32 rom_load_delta_stream(u16, s32);
extern s32 rom_load_chunk_table(u16, s32);
extern void skin_init_torso_limb_joints(PlInitWork *, s32);
extern void wpn_load_model_and_anim(PlInitWork *);
extern void bgm_ctrl_load_weapon_se_bank(u8);
extern void mdlutil_fixup_model_ptrs(s32);
extern s32 bitflag_test(void *, s32);
extern void t64rq_unregister_tex_range(s32, s32, void *);
extern s32 t64rq_load_texture_set(s32, void *, void *, u16, void *);
extern void t64rq_validate_mesh_tex_ids(void *, u16);
extern void t64rq_bind_secondary_tex_variant(PlInitWork *, void *, s32);
extern s32 skelanim_assign_part_buffer(PlInitWork *, s32);
extern s32 skelanim_init_skeleton_full(PlInitWork *, s32, s32, s32);
extern void arena_set_align_mode(s32);
extern s32 statmenu_has_weapon_ammo(s32);
extern void ik_update_hair_chain_all(PlHairSkirtActor *);
extern void ik_update_coat_tail_part(PlHairSkirtActor *);
extern void skin_update_and_draw_torso(PlHairSkirtActor *);
extern void ik_update_head_look_at(PlMainWork *, s32);
extern void pl_heal_hp(s32);
extern void wpn_update_ejected_part(PlMainWork *);
extern void wpn_update_grenade_break_anim(PlMainWork *);
extern void wpn_update_gatling_spin(PlMainWork *);
extern void wpn_bowgun_update_bolts(PlMainWork *);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void wpn_bowgun_reset_bolts(PlSetupWork *);
extern f32 fmath_rsqrtf(f32);
extern s32 col_pl_check_climb_drop(s32);
extern void analog_cam_update_yaw(void);
extern u8 actor_same_facing_hemi(PlConeActor *, PlConeActor *);
extern u32 gte_sqrt_u32(s32);
extern s32 sca_raycast_los(void *, void *, s32, s32);
extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void sca_trigger_stairs(void *, s32, s32);
extern void analog_pl_steer_heading(void *, u8);
extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
extern u8 actor_rand_u8(void);
extern void esp_spawn_basic(u32, s32, void *, void *);
extern void sndmgr_play_footstep_sfx(s32, s32, void *);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
void pl_update_hair_and_skirt(PlHairSkirtActor *player);
void pl_post_draw_noop(void);
s32 pl_find_nearest_enemy_in_cone(PlConeActor *player, u32 max_dist, s16 half_angle);
void pl_update_head_look_target(PlLookActor *player, u32 max_dist, s16 half_angle);

void pl_init_model_and_state(PlInitWork *player) {
    s32 buf;
    s32 saved_buf;
    u16 id_val;
    s32 sz;
    PlInitPart *p;
    s32 a, b, c, d;

    buf = g_arena_asset_work_buf + 0x17800;
    t64rq_unregister_tex_range(buf, g_arena_asset_work_buf + 0x3B800, &k_tag_pl);
    buf = (buf + 7) & ~7;
    arena_set_align_mode(2);
    player->anim_delta_ptr = buf;
    buf = (rom_load_delta_stream(k_pl_anim_delta_rom_ids[player->actor_id], buf) + 7) & ~7;
    player->anim_chunk_ptr = buf;
    buf = (rom_load_chunk_table(k_pl_anim_chunk_rom_ids[player->actor_id], buf) + 7) & ~7;
    player->wpn_anim_b = 0;
    player->wpn_anim_a = 0;
    player->model_ptr_b = 0;
    player->model_ptr_a = 0;
    player->model_ptr_b = buf;
    buf += rom_archive_load_entry(k_pl_model_rom_ids[player->actor_id], buf, 1, &k_tag_pl_tm3);
    buf = (buf + 7) & ~7;
    mdlutil_fixup_model_ptrs(player->model_ptr_b);
    id_val = k_pl_tex_set_ids[player->actor_id];
    t64rq_validate_mesh_tex_ids(player->tex_info, id_val);
    buf = t64rq_load_texture_set(buf, player->tex_page_a, player->tex_page_b, id_val, player->tex_info);
    player->tex_slot = -1;
    if (player->actor_id == 0xE) {
        saved_buf = buf;
        buf += 0x2800;
    }
    buf = skelanim_assign_part_buffer(player, buf);
    ((PlInitGameState *)g_game_state)->pl_parts_end = buf;
    buf = skelanim_init_skeleton_full(player, buf, player->anim_chunk_ptr, 1);
    if (player->actor_id == 0xE) {
        skin_init_torso_limb_joints(player, saved_buf);
    }
    ((PlInitGameState *)g_game_state)->pl_skel_end = buf;
    ((PlInitGameState *)g_game_state)->pl_arena_magic = 0xD2706CA4;
    p = &player->parts[11];
    a = p->mesh_b4;
    b = p->mesh_bc;
    c = p->mesh_b8;
    d = p->mesh_c0;
    player->max_hp = 0xC8;
    g_pl_hand_part_saved_b4 = a;
    g_pl_hand_part_saved_bc = b;
    g_pl_hand_part_saved_b8 = c;
    g_pl_hand_part_saved_c0 = d;
    if (player->actor_id == 0xD) {
        player->max_hp = 0x190;
    }
    player->scale = 0x1000;
    player->pl_flg = 0;
    if (g_stat_work.equip_slot != 0x80) {
        player->wpn_id.id = g_stat_work.equip_wpn_id;
    } else {
        player->wpn_id.id = 0;
    }
    wpn_load_model_and_anim(player);
    player->actor_type = 0x80;
    ((PlInitGameState *)g_game_state)->cur_pl_id = player->actor_id;
    ((PlInitGameState *)g_game_state)->pl_poison_cnt = 0;
    bgm_ctrl_load_weapon_se_bank(player->wpn_id.b.lo);
    player->shadow_enabled = 1;
    player->col_y_min = -0x5FA;
    player->col_half_w = 0x1C2;
    player->col_half_d = 0x1C2;
    player->col_y_max = 0x5FA;
    player->col_radius_x = 0x1C2;
    player->col_radius_z = 0x1C2;
    player->pre_draw_cb = pl_update_hair_and_skirt;
    player->post_draw_cb = pl_post_draw_noop;
    player->col_center_x = 0;
    player->col_center_z = 0;
    if (player->actor_id == 0xE) {
        player->parts->be_flg |= 0x4000;
    }
    g_pl_poison_tint_level = 0;
    if ((player->actor_id == 0 || player->actor_id == 2) && bitflag_test(&g_common_flags, 0x3E) != 0) {
        t64rq_bind_secondary_tex_variant(player, player->parts, 1);
    }
    if (statmenu_has_weapon_ammo(player->wpn_id.id & 0xFFF) != 0) {
        player->pl_flg |= 1;
    }
}

void pl_update_hair_and_skirt(PlHairSkirtActor *player) {
    if (((PlHairSkirtGameState *)g_game_state)->event_flg >= 0) {
        u8 v = player->actor_id;
        if (v < 10 && (v & 1)) {
            ik_update_hair_chain_all(player);
            return;
        }
    }
    if (player->actor_id == 14) {
        skin_update_and_draw_torso(player);
    }
    if (player->actor_id == 15) {
        if (bitflag_test(&g_common_flags, 0xFF) != 0) {
            ik_update_coat_tail_part(player);
        }
    }
}

void pl_post_draw_noop(void) {

}

void pl_main_update(PlMainWork *player) {
    s32 pad[2];
    (void)&pad;
    if (g_pl_cheat_invincible_flag != 0) {
        pl_heal_hp(1000);
    }
    if (((PlMainGameState *)g_game_state)->event_flg >= 0) {
        ((PlMainGameState *)g_game_state)->status_flg &= ~0x80;
        ((PlMainGameState *)g_game_state)->hud_flg &= 0xFFE0;
        if (player->invuln_timer & 0x7F) {
            player->invuln_timer--;
        }
        if (player->actor_id == 0xD) {
            PlTofuParts *p = player->parts;
            u32 v = (u32)((player->hp << 15) / player->max_hp) >> 8;
            u32 rgb = (v << 16) | (v << 8);
            p->tint_rgb = rgb + 0x80;
            p->spec_rgba = rgb | 0x800000FF;
            if (player->hp < 0) {
                p->tint_rgb = 0x80;
                p->spec_rgba = 0x800000FF;
            }
            if (((PlMainGameState *)g_game_state)->poison_flg != 0) {
                if (!(player->anim_frame & 1)) {
                    g_pl_poison_tint_level++;
                }
                if (g_pl_poison_tint_level >= 0x41) {
                    g_pl_poison_tint_level = 0x40;
                }
            } else if (g_pl_poison_tint_level != 0 && !(player->anim_frame & 1)) {
                g_pl_poison_tint_level--;
            }
            p->tint_rgb += g_pl_poison_tint_level << 16;
        }
        if (((PlMainGameState *)g_game_state)->poison_flg != 0) {
            if (--((PlMainGameState *)g_game_state)->poison_timer == 0xFF) {
                ((PlMainGameState *)g_game_state)->poison_timer = 0x1E;
                if (player->hp >= 2) {
                    player->hp--;
                }
            }
        }
        k_pl_main_state_table[player->routine_0](player, player->anim_chunk_ptr, player->anim_delta_ptr);
        pl_update_head_look_target(player, 0x1B58, 0x5DC);
        ik_update_head_look_at(player, player->cdir_y);
        if ((player->wpn_id & 0xFFF) == 0xC) {
            wpn_bowgun_update_bolts(player);
        }
        wpn_update_grenade_break_anim(player);
        wpn_update_gatling_spin(player);
        wpn_update_ejected_part(player);
    }
}

void pl_state_init_setup(PlSetupWork *player) {
    s32 shadow_w;
    s32 shadow_h;
    PlPartWork *b;
    PlPartWork *base;
    u8 id;

    player->routine_0 = 1;
    player->neck_rot_z = 0;
    player->neck_rot_y = 0;
    player->neck_rot_x = 0;
    player->invuln_timer = 0;
    player->aim_target = player;
    player->look_target = player;
    player->anim_state = 0x02000000;
    skelanim_step_euler_keyframe(player, player->wpn_anim_a, player->wpn_anim_b, 0x100);
    shadow_w = 0x1F4;
    player->head_part_idx = 8;
    player->ik_flg = 0;
    b = &player->parts[8];
    b->ik_min_x = 0x60;
    b->ik_max_x = 0x60;
    b->ik_max_y = 0x200;
    b->ik_angle_x = 0;
    b->ik_angle_y = 0;
    b->ik_limit_y = 0x138;
    id = player->actor_id;
    shadow_h = 0x258;
    if (id == 1 || id == 3 || id == 5 || id == 7 || id == 9) {
        shadow_w = 0x1A4;
        shadow_h = 0x208;
        player->col_y_min = -0x546;
        player->col_half_w = 0x15E;
        player->col_y_max = 0x546;
        player->col_half_d = 0x15E;
        player->col_radius_x = 0x15E;
        player->col_radius_z = 0x15E;
    }
    if (player->actor_id == 0xE) {
        player->col_y_min = -0x546;
        player->col_half_w = 0x15E;
        player->col_y_max = 0x546;
        player->col_half_d = 0x15E;
        player->col_radius_x = 0x15E;
        player->col_radius_z = 0x15E;
        b = &player->parts[15];
        base = player->parts;
        base[15].be_flg = 0;
        if (bitflag_test(&g_scenario_flags, 0x50) != 0) {
            base[15].be_flg = 1;
        }
        shadow_w = 0x1A4;
        shadow_h = 0x208;
        b->parent_mat = base->world_mat;
        b->ofs_x = 0x42;
        b->parent_part = base;
        b->ofs_y = -0x28E;
        b->ofs_z = 0;
        b->rot_x = 0;
        b->rot_y = 0;
        b->rot_z = 0;
        b->ik_angle_x = 0;
        b->ik_angle_y = 0;
    }
    if (player->actor_id == 0xF) {
        player->col_y_min = -0x32A;
        player->col_half_w = 0xFA;
        player->col_y_max = 0x32A;
        player->col_half_d = 0xFA;
        player->col_radius_x = 0xFA;
        player->col_radius_z = 0xFA;
        b = &player->parts[15];
        base = player->parts;
        base[15].be_flg = 0;
        b->parent_mat = base->world_mat;
        b->ofs_x = 8;
        b->parent_part = base;
        b->ofs_y = -0x1AD;
        b->ofs_z = 0;
        b->rot_x = 0;
        b->rot_y = 0;
        b->rot_z = 0;
        b->ik_angle_x = 0;
        b->ik_angle_y = 0;
        base[15].be_flg |= 0x40;
        if (bitflag_test(&g_common_flags, 0xFF) != 0) {
            base[15].be_flg |= 1;
        }
        shadow_w = 0x172;
        shadow_h = 0x1CC;
    }
    if (player->actor_id == 1 || player->actor_id == 3 || player->actor_id == 5 || player->actor_id == 7 || player->actor_id == 9) {
        PlPartWork *base = player->parts;
        b = &player->parts[15];
        base = player->parts;
        b[0].ofs_x = -0x28;
        b[0].ofs_y = -0x170;
        b[0].ofs_z = 0;
        b[0].ik_angle_x = 0;
        b[0].ik_angle_y = 0;
        b[0].rot_y = 0;
        b[0].be_flg |= 0x41;
        b[1].ofs_x = -0x30;
        b[1].ofs_y = -0x20;
        b[2].ofs_x = -0x5B;
        b[2].ofs_y = 0x61;
        b[3].ofs_x = -1;
        b[3].ofs_y = 0x7F;
        b[1].ofs_z = 0;
        b[1].ik_angle_x = 0;
        b[1].ik_angle_y = 0;
        b[1].rot_y = 0;
        b[2].ofs_z = 0;
        b[2].ik_angle_x = 0;
        b[2].ik_angle_y = 0;
        b[2].rot_y = 0;
        b[3].ofs_z = 0;
        b[3].ik_angle_x = 0;
        b[3].ik_angle_y = 0;
        b[3].rot_y = 0;
        b[1].be_flg |= 0x41;
        b[2].be_flg |= 0x41;
        b[3].be_flg |= 0x41;
    }
    if (!(((PlSetupGameState *)g_game_state)->room_shadow_flg & 1)) {
        shadow_alloc_slot(player->shadow_work, 0, shadow_w | (shadow_h << 16), 0, player->parts->world_pos);
    }
    if ((player->wpn_id & 0xFFF) == 0xC) {
        wpn_bowgun_reset_bolts(player);
    }
}

void pl_state_normal_dispatch(PlDispatchWork *player) {
    k_pl_normal_input_table[player->routine_1](player, ((PlDispatchGameState *)g_game_state)->key_held, ((PlDispatchGameState *)g_game_state)->key_trg);
    k_pl_normal_anim_table[player->routine_1](player, player->anim_chunk_ptr, player->anim_delta_ptr);
}

void pl_input_idle(PlIdleWork *player, u32 key_held, u32 key_trg) {
    s32 stick_y;

    if (((PlIdleSubWork *)player)->routine_2 == 0 || ((PlIdleSubWork *)player)->anim_frame == 0) {
        s32 hp = player->hp;
        s32 prev = player->health_tier;
        player->health_tier = 0;
        if (hp < 101) {
            player->health_tier = 1;
        }
        if (((PlInputGameState *)g_game_state)->poison_flg != 0) {
            player->health_tier = 1;
        }
        if (hp < 21) {
            player->health_tier = 2;
        }
        if (prev != player->health_tier) {
            ((PlIdleSubWork *)player)->routine_2 = 0;
        }
    }
    { s32 sx = ((PlInputGameState *)g_game_state)->stick_x; if ((key_held & 0xA) || sx < k_analog_stick_deadzone_neg_x || k_analog_stick_deadzone_pos_x < sx) {
        player->routine_word = 0x01040000;
    } }
    if (((PlInputGameState *)g_game_state)->analog_mode < 2) {
        stick_y = ((PlInputGameState *)g_game_state)->stick_y;
    } else {
        s32 x = ((PlInputGameState *)g_game_state)->stick_x;
        s32 xx = x * x;
        f32 f;
        stick_y = ((PlInputGameState *)g_game_state)->stick_y;
        f = (f32)(xx + stick_y * stick_y);
        g_analog_stick_mag = (s32)(f * fmath_rsqrtf(f));
        stick_y = g_analog_stick_mag;
    }
    if ((key_held & 4) || stick_y < k_analog_stick_deadzone_neg_y) {
        player->routine_word = 0x01030000;
    }
    if ((key_held & 1) || k_analog_stick_deadzone_pos_y < stick_y) {
        player->routine_word = 0x01010000;
        if ((key_held & 0x200) || k_analog_stick_run_thresh_y < stick_y) {
            if (!(((PlInputGameState *)g_game_state)->status_flg & 0x2000)) {
                player->routine_word = 0x01020000;
            }
        }
    }
    if ((key_held & 0x80) || (key_trg & 0x80)) {
        if (player->col_flg & 0x10) {
            sca_trigger_stairs(player, 0x1C2, g_sca_last_hit_col_ptr);
            return;
        }
        if (col_pl_check_climb_drop(player->actor_id + 4) != 0) {
            return;
        }
        if (key_trg & 0x80) {
            ((PlInputGameState *)g_game_state)->status_flg |= 0x200000;
        }
    }
    if ((key_held & 0x100) && (player->wpn_id & 0xFFF)) {
        player->routine_word = 0x01050000;
    }
}

void pl_anim_idle(PlAnimIdleWork *player) {
    u32 v;

    switch (player->routine_2) {
    case PL_ANIM_STEP_ENTER:
        v = k_pl_idle_anim_ids[player->health_tier];
        player->routine_2 = 1;
        player->anim_state.w = (v << 24) + 0x700;
        player->anim_state.b.hokan_flg = 7;
        ((PlAnimIdleGameState *)g_game_state)->status_flg &= ~0x80;
        ((PlAnimIdleGameState *)g_game_state)->status_flg &= ~0x40;
    case PL_ANIM_STEP_LOOP:
        skelanim_step_euler_keyframe(player, player->wpn_anim_a, player->wpn_anim_b, 0x200);
        break;
    }
}

void pl_input_walk(PlWalkInputWork *player, u32 key_held, u32 key_trg) {
    PlTurnRateTable tbl = k_pl_walk_turn_rates;
    s32 joy_y;

    if (player->routine.b.r2 == 0 || player->anim_frame == 0) {
        s32 hp = player->hp;
        s32 prev = player->health_tier;
        player->health_tier = 0;
        if (hp <= 100) {
            player->health_tier = 1;
        }
        if (((PlWalkGameState *)g_game_state)->poison_flg != 0) {
            player->health_tier = 1;
        }
        if (hp <= 20) {
            player->health_tier = 2;
        }
        if (prev != player->health_tier) {
            player->routine.b.r2 = 0;
        }
    }
    if (((PlWalkGameState *)g_game_state)->analog_mode < 2) {
        joy_y = ((PlWalkGameState *)g_game_state)->stick_y;
    } else {
        s32 x = ((PlWalkGameState *)g_game_state)->stick_x;
        s32 xx = x * x;
        f32 f;
        joy_y = ((PlWalkGameState *)g_game_state)->stick_y;
        f = (f32)(xx + joy_y * joy_y);
        g_analog_stick_mag = (s32)(f * fmath_rsqrtf(f));
        joy_y = g_analog_stick_mag;
    }
    if (!(key_held & 1) && !(k_analog_stick_deadzone_pos_y < joy_y)) {
        s32 joy_x;
        analog_cam_update_yaw();
        player->routine.word = 0x01000000;
        joy_x = ((PlWalkGameState *)g_game_state)->stick_x;
        if ((key_held & 0xA) || (joy_x < k_analog_stick_deadzone_neg_x) || (k_analog_stick_deadzone_pos_x < joy_x)) {
            player->routine.word = 0x01040000;
        }
        if ((key_held & 4) || (joy_y < k_analog_stick_deadzone_neg_y)) {
            player->routine.word = 0x01030000;
        }
    } else {
        if (key_held & 2) {
            player->cdir_y += tbl.v[player->health_tier];
        } else if (key_held & 8) {
            player->cdir_y -= tbl.v[player->health_tier];
        } else {
            analog_pl_steer_heading(player, tbl.v[player->health_tier]);
        }
        if ((key_held & 0x200) || (k_analog_stick_run_thresh_y < joy_y)) {
            if (!(((PlWalkGameState *)g_game_state)->status_flg & 0x2000)) {
                player->routine.word = 0x01020000;
            }
        }
        if (((PlWalkGameState *)g_game_state)->status_flg & 0x2000) {
            player->routine.word = 0x010A0000;
        }
        if ((key_held & 0x80) || (key_trg & 0x80)) {
            if (player->col_flg & 0x10) {
                sca_trigger_stairs(player, 0x1C2, g_sca_last_hit_col_ptr);
                return;
            }
            if (col_pl_check_climb_drop(player->actor_id + 4) != 0) {
                return;
            }
            if (key_trg & 0x80) {
                ((PlWalkGameState *)g_game_state)->status_flg |= 0x200000;
            }
        }
        if (key_held & 0x100) {
            if (player->wpn_id & 0xFFF) {
                player->routine.word = 0x01050000;
            }
        }
    }
}

void pl_anim_walk(PlWalkAnimWork *player) {
    SVECTOR sv;
    u32 flags;
    PlWalkPart *p;

    switch (player->routine_2) {
    case PL_ANIM_STEP_ENTER:
        player->anim_state.w = (k_pl_walk_anim_ids[player->health_tier] << 24) + 0x700;
        player->routine_2 = 1;
        player->anim_state.b.b2 = 7;
        ((PlWalkAnimGameState *)g_game_state)->status_flg &= ~0x80;
        ((PlWalkAnimGameState *)g_game_state)->status_flg &= ~0x40;
        ((PlWalkAnimGameState *)g_game_state)->hud_flg |= 2;
    case PL_ANIM_STEP_LOOP:
        actor_extract_anim_root_delta(player, player->wpn_anim_a, player->wpn_anim_b, 0);
        skelanim_step_euler_keyframe(player, player->wpn_anim_a, player->wpn_anim_b, 0x200);
        flags = *player->anim_snd_flags;
        if (flags & 0x4000) {
            sndmgr_play_footstep_sfx(0, (((flags & 0x2000) >> 13) * 3) + 4, player);
            ((PlWalkAnimGameState *)g_game_state)->hud_flg |= 2;
        }
        if (player->water_y != 0 && (player->anim_state.b.b1 & 1)) {
            p = player->parts;
            sv.vx = 0;
            sv.vy = 300;
            sv.vz = 0;
            if (player->water_y < p[11].pos_y + 300) {
                esp_spawn_basic(((actor_rand_u8() * 4) + 0x60C) | 0x1A000000, player->cdir_y, p[11].world_mat, &sv);
            }
            p = player->parts;
            if (player->water_y < p[14].pos_y + 300) {
                esp_spawn_basic(((actor_rand_u8() * 4) + 0x60C) | 0x1A000000, player->cdir_y, p[14].world_mat, &sv);
            }
        }
        break;
    }
    if (player->water_y < player->ground_y - 500) {
        player->move_spd -= player->move_spd / 3;
    }
    actor_apply_local_vel_xz(player, 0);
}

void pl_input_run(PlRunInputWork *player, u32 key_held, u32 key_trg) {
    u8 sp[3] = { 56, 48, 24 };
    s32 mag;

    if (player->routine.b.r2 == 0 || player->anim_frame == 0) {
        s32 hp = player->hp;
        s32 prev = player->health_tier;
        player->health_tier = 0;
        if (hp < 101) {
            player->health_tier = 1;
        }
        if (((PlInputGameState *)g_game_state)->poison_flg != 0) {
            player->health_tier = 1;
        }
        if (hp < 21) {
            player->health_tier = 2;
        }
        if (prev != player->health_tier) {
            player->routine.b.r2 = 0;
        }
    }

    if (((PlInputGameState *)g_game_state)->analog_mode < 2) {
        mag = ((PlInputGameState *)g_game_state)->stick_y;
    } else {
        s32 x = ((PlInputGameState *)g_game_state)->stick_x;
        f32 sq;
        mag = ((PlInputGameState *)g_game_state)->stick_y;
        sq = (f32)(x * x + mag * mag);
        g_analog_stick_mag = (s32)(sq * fmath_rsqrtf(sq));
        mag = g_analog_stick_mag;
    }

    if ((!(key_held & 0x200) && !(k_analog_stick_run_thresh_y < mag)) || (!(key_held & 1) && k_analog_stick_deadzone_pos_y >= mag)) {
        s32 sx;
        analog_cam_update_yaw();
        player->routine.word = 0x01000000;
        sx = ((PlInputGameState *)g_game_state)->stick_x;
        if ((key_held & 0xA) || sx < k_analog_stick_deadzone_neg_x || k_analog_stick_deadzone_pos_x < sx) {
            player->routine.word = 0x01040000;
        }
        if ((key_held & 4) || mag < k_analog_stick_deadzone_neg_y) {
            player->routine.word = 0x01030000;
        }
        if ((key_held & 1) || k_analog_stick_deadzone_pos_y < mag) {
            player->routine.word = 0x01010000;
        }
    } else if (((PlInputGameState *)g_game_state)->status_flg & 0x2000) {
        player->routine.word = 0x010A0000;
    } else {
        if (player->move_spd >= 51) {
            if (key_held & 2) {
                player->cdir_y += sp[player->health_tier];
            } else if (key_held & 8) {
                player->cdir_y -= sp[player->health_tier];
            } else {
                analog_pl_steer_heading(player, sp[player->health_tier]);
            }
        }
        if ((key_held & 0x80) || (key_trg & 0x80)) {
            if (player->col_flg & 0x10) {
                sca_trigger_stairs(player, 0x1C2, g_sca_last_hit_col_ptr);
                return;
            }
            if (col_pl_check_climb_drop(player->actor_id + 4) != 0) {
                return;
            }
            if (key_trg & 0x80) {
                ((PlInputGameState *)g_game_state)->status_flg |= 0x200000;
            }
        }
        if ((key_held & 0x100) && (player->wpn_id & 0xFFF)) {
            player->routine.word = 0x01050000;
        }
    }
}

void pl_anim_run(PlRunAnimWork *player) {
    SVECTOR sv;
    u32 tmp;
    PlRunParts *sub2;

    switch (player->routine_2) {
        case PL_ANIM_STEP_ENTER:
            {
                u8 b = k_pl_run_anim_ids[player->health_tier];
                player->routine_2 = 1;
                player->anim_state.w = (b << 24) + 0x700;
            }
            player->anim_state.b.hokan_flg = 7;
            ((PlRunAnimGameState *)g_game_state)->status_flg &= ~0x80;
            ((PlRunAnimGameState *)g_game_state)->status_flg &= ~0x40;
            ((PlRunAnimGameState *)g_game_state)->hud_flg |= 4;
        case PL_ANIM_STEP_LOOP:
            actor_extract_anim_root_delta(player, player->wpn_anim_a, player->wpn_anim_b, 0);
            skelanim_step_euler_keyframe(player, player->wpn_anim_a, player->wpn_anim_b, 0x200);
            tmp = *player->anim_snd_flags;
            if (tmp & 0x4000) {
                sndmgr_play_footstep_sfx(1, (((tmp & 0x2000) >> 13) * 3) + 4, player);
                ((PlRunAnimGameState *)g_game_state)->hud_flg |= 4;
            }
            if (player->water_y != 0 && (player->anim_state.b.anim_frame & 1)) {
                PlRunParts *sub = player->parts;
                sv.vx = 0;
                sv.vy = 0x12C;
                sv.vz = 0;
                if (player->water_y < sub->rhand_pos_y + 0x12C) {
                    esp_spawn_basic(((actor_rand_u8() * 4) + 0x60C) | 0x1A000000, player->cdir_y, sub->rhand_world, &sv);
                }
                sub = player->parts;
                if (player->water_y < sub->lhand_pos_y + 0x12C) {
                    esp_spawn_basic(((actor_rand_u8() * 4) + 0x60C) | 0x1A000000, player->cdir_y, sub->lhand_world, &sv);
                }
            }
            if (player->actor_id == 0xD && (player->anim_state.b.anim_frame & 7) == 7) {
                s32 ang;
                sub2 = player->parts;
                sv.vx = 0x100 - actor_rand_u8() * 2;
                sv.vy = -0x2E8 - actor_rand_u8() * 2;
                sv.vz = 0x100 - actor_rand_u8() * 2;
                ang = actor_rand_u8() * 2 - 0x900;
                esp_spawn_basic(0x01262000, (s16)(player->cdir_y - ang), sub2->world_mat, &sv);
                {
                    u32 p0 = (u32)player;
                    if ((p0 << 1) & 1U) {
                        sub2 = (PlRunParts *)((u8 *)sub2 + p0);
                        player->move_spd = (s16)(u32)sub2;
                    }
                }
            }
            break;
    }

    if (player->health_tier < 2) {
        player->move_spd -= 0x11;
    }
    if (player->water_y < player->ground_y - 0x1F4) {
        player->move_spd -= player->move_spd / 3;
    }
    actor_apply_local_vel_xz(player, 0);
}

void pl_input_walk_back(PlWalkBackInputWork *player, u32 key_held, u32 key_trg) {
    PlBackTurnRateTable tbl;
    s32 stick_y;

    tbl = k_pl_walk_back_turn_rates;
    if (((PlWalkBackSubWork *)player)->routine_2 == 0 || ((PlWalkBackSubWork *)player)->anim_frame == 0) {
        s32 hp = player->hp;
        s32 prev = player->health_tier;
        player->health_tier = 0;
        if (hp < 101) {
            player->health_tier = 1;
        }
        if (((PlInputGameState *)g_game_state)->poison_flg != 0) {
            player->health_tier = 1;
        }
        if (hp < 21) {
            player->health_tier = 2;
        }
        if (prev != player->health_tier) {
            ((PlWalkBackSubWork *)player)->routine_2 = 0;
        }
    }
    if (((PlInputGameState *)g_game_state)->analog_mode < 2) {
        stick_y = ((PlInputGameState *)g_game_state)->stick_y;
    } else {
        s32 x = ((PlInputGameState *)g_game_state)->stick_x;
        s32 xx = x * x;
        f32 f;
        stick_y = ((PlInputGameState *)g_game_state)->stick_y;
        f = (f32)(xx + stick_y * stick_y);
        g_analog_stick_mag = (s32)(f * fmath_rsqrtf(f));
        stick_y = g_analog_stick_mag;
    }
    if (!(key_held & 4) && !(stick_y < k_analog_stick_deadzone_neg_y)) {
        analog_cam_update_yaw();
        player->routine_word = 0x01000000;
        {
            s32 sx = ((PlInputGameState *)g_game_state)->stick_x;
            if ((key_held & 0xA) || sx < k_analog_stick_deadzone_neg_x || k_analog_stick_deadzone_pos_x < sx) {
                player->routine_word = 0x01040000;
            }
        }
        if ((key_held & 1) || k_analog_stick_deadzone_pos_y < stick_y) {
            player->routine_word = 0x01010000;
        }
    } else {
        if (key_held & 2) {
            player->cdir_y += tbl.a[player->health_tier];
        } else if (key_held & 8) {
            player->cdir_y -= tbl.a[player->health_tier];
        } else {
            analog_pl_steer_heading(player, tbl.a[player->health_tier]);
        }
        if (key_trg & 0x80) {
            ((PlInputGameState *)g_game_state)->status_flg |= 0x200000;
        }
        if ((key_held & 0x100) && (player->wpn_id & 0xFFF)) {
            player->routine_word = 0x01050000;
        }
    }
}

void pl_anim_walk_back(PlWalkBackAnimWork *player, s32 anim_chunk, s32 anim_delta) {
    u8 s0;
    s32 v1;

    switch (player->routine_2) {
    case PL_ANIM_STEP_ENTER:
        player->u1E8.word = (k_pl_walk_back_anim_ids[player->health_tier] << 24) + 0x700;
        player->routine_2 = 1;
        ((PlWalkBackGameState *)g_game_state)->status_flg &= ~0x80;
        ((PlWalkBackGameState *)g_game_state)->status_flg &= ~0x40;
        player->enemy_near_flg = 0;
        player->scan_cooldown = 0;
        ((PlWalkBackGameState *)g_game_state)->hud_flg |= 2;
    case PL_ANIM_STEP_LOOP:
        if (player->scan_cooldown == 0) {
            if (player->health_tier == 0) {
                if (pl_find_nearest_enemy_in_cone(player, 0x1388, 0x320) != 0) {
                    if (player->enemy_near_flg == 0) {
                        s0 = player->u1E8.b.anim_frame;
                        player->u1E8.b.anim_id = 1;
                        player->enemy_near_flg = 1;
                        player->u1E8.b.hokan_flg = 7;
                        player->u1E8.b.anim_frame = 0;
                        actor_extract_anim_root_delta(player, anim_chunk, anim_delta, 0);
                        player->u1E8.b.anim_frame = s0;
                        actor_extract_anim_root_delta(player, anim_chunk, anim_delta, 0);
                    }
                } else if (player->enemy_near_flg != 0) {
                    player->u1E8.b.anim_id = 0;
                    player->enemy_near_flg = 0;
                    player->u1E8.b.anim_frame /= 7;
                    s0 = player->u1E8.b.anim_frame * 7;
                    player->u1E8.b.hokan_flg = 7;
                    player->u1E8.b.anim_frame = 0;
                    actor_extract_anim_root_delta(player, anim_chunk, anim_delta, 0);
                    player->u1E8.b.anim_frame = s0;
                    actor_extract_anim_root_delta(player, anim_chunk, anim_delta, 0);
                }
                player->scan_cooldown = 0xF;
            }
        }
        player->scan_cooldown--;
        actor_extract_anim_root_delta(player, anim_chunk, anim_delta, 0);
        skelanim_step_euler_keyframe(player, anim_chunk, anim_delta, 0x200);
        v1 = *player->anim_snd_flags;
        if (v1 & 0x4000) {
            sndmgr_play_footstep_sfx(0, (((u32)(v1 & 0x2000) >> 13) * 3) + 4, player);
            ((PlWalkBackGameState *)g_game_state)->hud_flg |= 2;
        }
        if ((player->water_y != 0) && (player->u1E8.b.anim_frame & 1)) {
            PlVec3s sv;
            PlWalkBackParts *p;
            p = player->parts;
            sv.x = 0;
            sv.y = 0x12C;
            sv.z = 0;
            if (player->water_y < p->rhand_pos_y + 0x12C) {
                esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x60C) | 0x1A000000, player->cdir_y, p->rhand_world, &sv);
            }
            p = player->parts;
            if (player->water_y < p->lhand_pos_y + 0x12C) {
                esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x60C) | 0x1A000000, player->cdir_y, p->lhand_world, &sv);
            }
        }
        break;
    }
    if (player->water_y < player->ground_y - 0x1F4) {
        player->move_spd -= player->move_spd / 3;
    }
    actor_apply_local_vel_xz(player, 0);
}

s32 pl_find_nearest_enemy_in_cone(PlConeActor *player, u32 max_dist, s16 half_angle) {
    PlConeActor *best = NULL;

    if (((PlConeGameState *)g_game_state)->enemy_count != 0) {
        u32 min_dist = max_dist;
        PlConeActor **pp = g_enemy_ptr_list;
        do {
            PlConeActor *ent = *pp;
            if ((ent->be_flg & 1) && !(ent->wpn_id & 0xE000)) {
                s32 dx = player->x - ent->x;
                s32 dz = player->z - ent->z;
                u32 dist = gte_sqrt_u32(dx * dx + dz * dz);
                s32 ok = 0;
                if (ent->hp >= 0) {
                    if (sca_raycast_los(player->parts[player->head_part_idx].world_pos, ent->parts[ent->head_part_idx].world_pos, 0x2080, 1) == 0 &&
                        actor_calc_turn_step_xz(player, ent->x, ent->z, half_angle) == 0) {
                        ok = (actor_same_facing_hemi(player, ent) == 0);
                    }
                }
                if (ok != 0 && dist < min_dist) {
                    min_dist = dist;
                    best = ent;
                }
            }
            pp++;
            if (((u32)pp << 1) & 1U) { *pp = ent; }
        } while (pp != ((PlConeGameState *)g_game_state)->end);
        if (best != NULL) {
            goto L_found;
        }
    }
    player->aim_target = player;
    return 0;
L_found:
    player->aim_target = best;
    return 1;
}

void pl_update_head_look_target(PlLookActor *player, u32 max_dist, s16 half_angle) {
    PlLookGameState *g = (PlLookGameState *)g_game_state;
    PlLookActor *best1 = NULL;
    u32 best2_dist = 0x7FFFFFFF;
    PlLookActor *best2 = NULL;
    PlLookActor **ep;
    u32 best1_dist;

    if (player->ik_flg & 1) {
        return;
    }
    if (--g_pl_head_look_timer != 0xFF) {
        return;
    }
    g_pl_head_look_timer = 45;
    if (g->enemy_count == 0 && !(g->status_flg & 0x10000000)) {
        player->look_target = player;
        return;
    }
    best1_dist = max_dist;
    ep = g_npc_enemy_ptr_list;
    do {
        PlLookActor *e = *ep;
        if (!(e->be_flg & 1)) {
            ep++;
            continue;
        }
        if (!(e->wpn_id & 0xC000)) {
            s32 ok = 0;
            u32 d = e->dist_to_pl;
            if (sca_raycast_los(player->parts[player->head_part_idx].world_pos, e->parts[e->head_part_idx].world_pos, 0x2080, 1) == 0) {
                ok = (actor_calc_turn_step_xz(player, e->x, e->z, half_angle) == 0);
            }
            if (ok != 0) {
                if (!(e->wpn_id & 0x2000)) {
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
    } while (ep != g->enemy_list_end);

    if (best1 != NULL) {
        player->look_target = best1;
        return;
    }
    if (best2 != NULL) {
        player->look_target = best2;
        return;
    }
    player->look_target = player;
}
