/* enemies/zombie/em_zombie_main.c (27 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Game, room, player, and actor bitflags */
#define ZMB_STATUS_PARTNER_ACTIVE   0x10000000
#define ZMB_GAME_STATUS_PAUSE       0x20000000
#define ZMB_GAME_FLAG_KILL_LOCK     0x100
#define ZMB_DIFFICULTY_EASY_BIT     0x20
#define ZMB_ROOM_ALERT_BIT          0x100
#define ZMB_ROOM_FLAG_PLAY_DEAD_CLR 0xFE
#define ZMB_PARTNER_DIST_MODE_MASK  0xC0000000
#define ZMB_PARTNER_DIST_VALID      0x40000000
#define ZMB_DIST_VALUE_MASK         0x3FFFFFFF
#define ZMB_WEAPON_ID_MASK          0xFFF
#define ZMB_PL_AIM_DOWN_BIT         0x8000
#define ZMB_PL_AIM_MID_BIT          0x4000
#define ZMB_PL_ACT_NOISY_MASK       0x15
#define ZMB_PL_ACT_MOVE_MASK        0x17
#define ZMB_CHAR_ID_STOMP_LIMIT     0xC
#define ZMB_CHAR_ID_STOMP_ALT       0xD
#define ZMB_CHAR_ID_SPECIAL         0xF
#define ZMB_WATER_DEPTH_PRONE       (-0x8000)
#define ZMB_INVULN_LOCK_BIT         0x80
#define ZMB_SIGHT_FLAG_VISIBLE      0x800
#define ZMB_PATH_FLAG_STAIR_MASK    0xC000

/* Zombie be_flag, attr_flags, ai_flags, and part flags */
#define ZMB_BE_FLAG_GRAPPLE         0x1000
#define ZMB_BE_FLAG_LOW_TARGET      0x04000000
#define ZMB_BE_FLAG_LOW_TARGET_U    0x04000000U
#define ZMB_BE_FLAG_TARGET_MASK     0x0C000000
#define ZMB_BE_FLAG_TARGET_MASK_U   0x0C000000U
#define ZMB_BE_FLAG_TARGET_CLR      0xF3FFFFFF
#define ZMB_ATTR_BURNING            0x80
#define ZMB_ATTR_PRONE              0x2000
#define ZMB_ATTR_NO_TARGET          0x4000
#define ZMB_ATTR_CORPSE_UP          0x4002
#define ZMB_ATTR_CORPSE_DOWN        0x4004
#define ZMB_AI_FLAG_RISING          0x10
#define ZMB_AI_FLAG_PRONE_OR_RISING 0x12
#define ZMB_AI_FLAG_NO_LEFT_ARM     0x20
#define ZMB_AI_FLAG_NO_RIGHT_ARM    0x40
#define ZMB_AI_FLAG_NO_ARMS_MASK    0x60
#define ZMB_AI_FLAG_ALT_KICKED      0x80
#define ZMB_AI_FLAG_DOWNED          0x200
#define ZMB_AI_FLAG_KNOCKED_DOWN    0x202
#define ZMB_AI_FLAG_WANDER          0x400
#define ZMB_AI_FLAG_WANDER_CLR      0xFBFF
#define ZMB_AI_FLAG_BURN_TICK       0x800
#define ZMB_AI_FLAG_POISON_CONFUSE  0x1000
#define ZMB_AI_FLAG_BURN_DEAD       0x2000
#define ZMB_AI_FLAG_FAST_WALK       0x8000
#define ZMB_PART_FLAG_HEAD_CRUSH    0x4A
#define ZMB_PART_FLAG_HEAD_LOCK     0x4000

/* Packed routine state words */
#define ZMB_RTN_GRAB_ATTACK         RE2_BE4(0x01030000)
#define ZMB_RTN_KNOCKDOWN           RE2_BE4(0x01050000)
#define ZMB_RTN_BITE_RELEASE        RE2_BE4(0x01060000)
#define ZMB_RTN_PLAY_DEAD           RE2_BE4(0x01070000)
#define ZMB_RTN_FEAST               RE2_BE4(0x01080000)
#define ZMB_RTN_FEAST_WATER         RE2_BE4(0x01080600)
#define ZMB_RTN_CHAIN_STAGGER       RE2_BE4(0x01090000)
#define ZMB_RTN_STAIR_CLIMB         RE2_BE4(0x010A0000)
#define ZMB_RTN_TURN_ALERT          RE2_BE4(0x010C0000)
#define ZMB_RTN_VOMIT_ATTACK        RE2_BE4(0x010E0000)
#define ZMB_RTN_CRAWL_AMBUSH        RE2_BE4(0x010F0000)
#define ZMB_RTN_DIE_BURN            RE2_BE4(0x030A0000)
#define ZMB_RTN_DIE_CONFUSE         RE2_BE4(0x030B0000)
#define ZMB_RTN_HEAD_STOMP_DEAD     RE2_BE4(0x07000000)
#define ZMB_PL_RTN_GRABBED          RE2_BE4(0x05000000)
#define ZMB_PL_RTN_BITE_DEATH       RE2_BE4(0x06000000)

/* Animation commands, event codes, speeds, and frame cues */
#define ZMB_ANIM_EVT_CODE_MASK      0xF8000000
#define ZMB_ANIM_EVT_STEP_A         0x08000000
#define ZMB_ANIM_EVT_STEP_B         0x48000000
#define ZMB_ANIM_FLAGS_FAST_BLEND   0x700
#define ZMB_ANIM_FLAGS_BLEND        0xF00
#define ZMB_ANIM_SPEED_NORMAL       0x100
#define ZMB_ANIM_SPEED_DOUBLE       0x200
#define ZMB_ANIM_IDLE_STAND         RE2_BE4(0x01000000)
#define ZMB_ANIM_SHOVE_FALL_BASE    RE2_BE4(0x02000A00)
#define ZMB_ANIM_CRAWL_LOOP         RE2_BE4(0x05000F00)
#define ZMB_ANIM_RISE_PRONE         RE2_BE4(0x08000F00)
#define ZMB_ANIM_RISE_SUPINE        RE2_BE4(0x09000F00)
#define ZMB_ANIM_FEAST_LOOP         RE2_BE4(0x12000000)
#define ZMB_ANIM_LYING_FACE_UP      RE2_BE4(0x16000000)
#define ZMB_ANIM_LYING_FACE_DOWN    RE2_BE4(0x17000000)
#define ZMB_ANIM_ID_DOWN_SUPINE     22
#define ZMB_ANIM_ID_DOWN_PRONE      23
#define ZMB_SHOVE_FALL_FRM_STEP     10
#define ZMB_SHOVE_FALL_FRM_BASE     10
#define ZMB_KNOCKDOWN_FRM_BASE      10
#define ZMB_INIT_MODE_CRAWL_AMBUSH  10
#define ZMB_FALL_COL_MORPH_STEP     10
#define ZMB_DOWN_WAIT_MIN           10
#define ZMB_DOWN_WAIT_BRIEF         20
#define ZMB_DOWN_WAIT_SHORT         30
#define ZMB_DOWN_WAIT_SHORT_PLUS    35
#define ZMB_DOWN_WAIT_LOW           40
#define ZMB_DOWN_WAIT_MED_LOW       50
#define ZMB_DOWN_WAIT_MED           60
#define ZMB_DOWN_WAIT_MED_HIGH      70
#define ZMB_DOWN_WAIT_LONG_LOW      90
#define ZMB_DOWN_WAIT_LONG          100
#define ZMB_DOWN_WAIT_LONG_PLUS     110
#define ZMB_DOWN_WAIT_EXT_LOW       160
#define ZMB_DOWN_WAIT_EXT           170
#define ZMB_DOWN_WAIT_MAX           180
#define ZMB_ANIM_BITE_RELEASE       RE2_BE4(0x18000F00)
#define ZMB_FRAME_HEAD_STOMP        0x16
#define ZMB_FRAME_BLOOD_START       0x17
#define ZMB_FRAME_SHOVE_HIT_END     0x19
#define ZMB_FRAME_ALT_KICK          0x1B
#define ZMB_FRAME_BLOOD_END         0x2A
#define ZMB_FRAME_RISE_TARGET_RESTORE 0x37

/* Collision, combat, AI range, timer, SFX, and visual parameters */
#define ZMB_BG_COL_RADIUS           0x400
#define ZMB_AIM_DOWN_Y_DIFF         0x5DC
#define ZMB_AIM_MID_Y_DIFF          0x3E8
#define ZMB_WATER_SPLASH_Y_OFS      0x1F4
#define ZMB_WATER_SPLASH_MIN_VEL    0xB
#define ZMB_EARLY_STAGE_HP_BONUS    15
#define ZMB_BRAD_HP                 250
#define ZMB_NECK_BONE_IDX           13
#define ZMB_HEAD_COL_SIZE           0x60
#define ZMB_HEAD_COL_DEPTH          0x200
#define ZMB_HEAD_COL_HEIGHT         0x138
#define ZMB_STAND_COL_RAD           500
#define ZMB_STAND_COL_RAD_U         0x1F4U
#define ZMB_STAND_COL_HEIGHT        1500
#define ZMB_CRAWL_COL_RAD           200
#define ZMB_CRAWL_COL_HEIGHT        350
#define ZMB_FALL_COL_SHRINK_MIN_U   0x15U
#define ZMB_FALL_COL_RAD_MIN_U      0xC9U
#define ZMB_RISE_COL_Y_MIN          (-0x5DB)
#define ZMB_SCALE_FEMALE_Y          0xE66
#define ZMB_SHADOW_SIZE_PACKED      0x02580190
#define ZMB_CLUT_VARIANT_A          0x1E2
#define ZMB_CLUT_VARIANT_B          0x1E3
#define ZMB_TEX_VARIANT_LOCK_MASK   0xC0
#define ZMB_FALL_THRESH_NORMAL      0x10
#define ZMB_FALL_THRESH_FAST        0x20
#define ZMB_TURN_CONE_NARROW        0x320
#define ZMB_CONE_WIDE_CHECK         0x514
#define ZMB_CONE_PLAYER_RUN         0x52C
#define ZMB_DIST_WATER_FEAST_U      0x3E8U
#define ZMB_DIST_GRAB_RANGE_U       0x4B0U
#define ZMB_DIST_CRAWL_AMBUSH_U     0x514U
#define ZMB_DIST_CRAWL_GRAB         1300
#define ZMB_DIST_REACT_NEAR_U       0x7D0U
#define ZMB_DIST_WALK_ALERT_MID_U   0x9C4U
#define ZMB_DIST_REACT_MID_U        0xBB8U
#define ZMB_DIST_WALK_ALERT_FAR_U   0xDACU
#define ZMB_DIST_SIGHT_IDLE_U       0x1388U
#define ZMB_DIST_SWAY_FAR_U         0x1389U
#define ZMB_DIST_WAKE_SIGHT_U       0x1D4CU
#define ZMB_TIMER_IDLE_BASE         0x96
#define ZMB_VOICE_COOLDOWN          0x96
#define ZMB_VOICE_COOLDOWN_U        0x96U
#define ZMB_TIMER_MOAN_BASE         0x12C
#define ZMB_SWAY_TIMER_BASE         0x1E
#define ZMB_SWAY_TBL_LEN            0x20
#define ZMB_LUNGE_CHECK_TIMER_BASE  0x64
#define ZMB_LUNGE_DURATION_BASE     0xB4
#define ZMB_LUNGE_SWAY_BASE         0x2D
#define ZMB_LUNGE_ABORT_TIME_THRESH 0x78
#define ZMB_TURN_SPEED_NORMAL       0x10
#define ZMB_BURN_YAW_JITTER         0x40
#define ZMB_GRAB_INVULN_FRAMES      0xF
#define ZMB_BITE_STRUGGLE_INIT      0x94
#define ZMB_SHOVE_VEL_DECEL         0x1E
#define ZMB_CRAWL_TURN_MIN_VEL      0x15
#define ZMB_CRAWL_TURN_SPEED        0x18
#define ZMB_FALL_INIT_VEL           0xB
#define ZMB_SFX_MOAN_A              0xA
#define ZMB_SFX_MOAN_B              0xB
#define ZMB_SFX_FALL_A              0xC
#define ZMB_SFX_FALL_B              0xD
#define ZMB_RUMBLE_GRAB_DUR         0x14
#define ZMB_RUMBLE_BITE_POWER       0xFA
#define ZMB_RUMBLE_BITE_SMALL_DUR   0xA
#define ZMB_RUMBLE_BITE2_LARGE_DELAY 0xF
#define ZMB_RUMBLE_BITE2_SMALL_DELAY 0xD
#define ZMB_RUMBLE_RELEASE_DELAY    0xA
#define ZMB_GIB_HEAD_PARAMS         0x101040
#define ZMB_HEAD_BLOOD_Y_OFS        (-0x258)
#define ZMB_NECK_SPRAY_Y_OFS        0x64
#define ZMB_ESP_BLOOD_SPRAY         0x1000
#define ZMB_ESP_RISE_DUST           0x1F40
#define ZMB_ESP_HEAD_CRUSH          0x08001000

typedef struct {
    RE2_BE_PAIR(s16 pos_x_hi, s16 pos_x_lo);
    RE2_BE_PAIR(s16 pos_y_hi, s16 pos_y_lo);
    RE2_BE_PAIR(s16 pos_z_hi, s16 pos_z_lo);
} ZombiePosBox;
typedef struct {
    u8 b[8];
} ZombieGaitTable;
typedef struct {
    u8 v[4][2];
} ZombieGrabAnimTable;
typedef struct ZombieMainActor ZombieMainActor;
struct ZombieMainActor {
    u32 flags;
    union {
        u32 w;
        s32 sw;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 actor_id;
    u8 pad09[4];
    u8 col_slot;
    u8 pad0E[0x1A];
    union {
        ZombiePosBox box;
        struct {
            s32 x;
            s32 y;
            s32 z;
        } w;
    } pos;
    u8 pad34[0x32];
    Re2I16 rot_y;
    u8 pad68[0xC4];
    u16 col_rad_x;
    u16 col_rad_z;
    s16 col_ofs_x;
    s16 col_ofs_z;
    s16 col_ofs_y;
    u16 col_w;
    u16 col_d;
    u16 col_h;
    u8 pad13C[0x64];
    u8 tex_page_base;
    u8 clut_base;
    u8 floor_idx;
    u8 pad1A3[1];
    s32 anim_ptr_a;
    s16 water_height;
    u16 attr_flags;
    u32 move_flags;
    u8 pad1B0[0x30];
    s16 vel_x;
    u8 pad1E2[6];
    union {
        u32 w;
        s32 sw;
        struct {
            u8 id;
            u8 frame;
            u8 b2;
            u8 b3;
        } b;
    } anim_state;
    u8 pad1EC[1];
    s8 neck_bone_a;
    s8 neck_bone_b;
    s8 neck_bone_c;
    u16 sight_flags;
    s16 hp;
    s16 timer_a;
    s16 timer_b;
    u8 pad1F8[0xE];
    s8 sway_timer;
    s8 sway_idx;
    RE2_PTR_CELL(void) shadow_slot;
    u8 pad20C[8];
    RE2_PTR_CELL(u32) anim_event_ptr;
    s32 anim_ptr_b;
    s32 main_anim_a;
    s32 main_anim_b;
    RE2_PTR_CELL(void) grapple_anim_a;
    RE2_PTR_CELL(void) grapple_anim_b;
    s32 crawl_anim_a;
    s32 crawl_anim_b;
    RE2_PTR_CELL(Re2PartsWork) parts;
    u8 pad238[0x18];
    RE2_PTR_CELL(void) target_actor;
    u8 pad254[8];
    u8 room_flags;
    s8 head_part_idx;
    u8 pad25E[2];
    s16 target_x;
    s16 target_z;
    s16 ofs_x;
    u8 pad266[2];
    s16 ofs_y;
    u8 pad26A[1];
    u8 tex_variant_flg;
    s16 ofs_z;
    s8 dmg_zone;
    u8 invuln_timer;
    u8 pad270[0xA];
    s16 scale_y;
    u8 pad27C[8];
    s32 active_flg;
    u8 pad288[2];
    s16 attack_power;
    u32 dist_to_player;
    u32 partner_dist_flags;
    u8 pad294[0x20];
    u8 walk_anim_base;
    s8 ai_sub_state;
    u16 ai_flags;
    u8 pad2B8[6];
    s8 fall_sub_a;
    s8 fall_sub_b;
    u8 pad2C0[4];
    u32 prev_state_word;
    u8 pad2C8[4];
    u8 alert_timer;
    s8 ai_counter;
    u8 pad2CE[2];
    u8 stand_side;
    u8 path_zone_id;
    u16 tick_counter;
    u8 pad2D4[1];
    u8 voice_cooldown;
    s8 dismember_extra_a;
    s8 dismember_extra_b;
    s8 dismember_flag;
    u8 dismember_side;
    u8 chase_cooldown;
};

typedef void (*k_zombie_main_state_tbl_PcFn)(ZombieMainActor *, s32, s32);
extern RE2_FPTR_CELL(k_zombie_main_state_tbl_PcFn) k_zombie_main_state_tbl[];
extern ZombieGaitTable k_zombie_init_gait_tbl;
extern u16 k_zombie_hp_normal_tbl[];
extern u16 k_zombie_hp_easy_tbl[];
typedef void (*k_zombie_ai_mode_tbl_PcFn)(ZombieMainActor *, s32, s32);
extern RE2_FPTR_CELL(k_zombie_ai_mode_tbl_PcFn) k_zombie_ai_mode_tbl[];
typedef void (*k_zombie_stand_think_tbl_PcFn)(void *);
extern RE2_FPTR_CELL(k_zombie_stand_think_tbl_PcFn) k_zombie_stand_think_tbl[];
typedef void (*k_zombie_stand_action_tbl_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_zombie_stand_action_tbl_PcFn) k_zombie_stand_action_tbl[];
typedef void (*k_zombie_crawl_think_tbl_PcFn)(void *);
extern RE2_FPTR_CELL(k_zombie_crawl_think_tbl_PcFn) k_zombie_crawl_think_tbl[];
typedef void (*k_zombie_crawl_action_tbl_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_zombie_crawl_action_tbl_PcFn) k_zombie_crawl_action_tbl[];
extern u16 k_zombie_walk_sway_tbl[];
extern u32 g_player_state_word;
extern const ZombieGrabAnimTable k_zombie_grab_anim_tbl;
extern const ZombieGrabAnimTable k_zombie_grab_bite_anim_tbl;

extern void actor_trigger_anim_sfx(ZombieMainActor *);
extern void ik_update_head_yaw_only(ZombieMainActor *, s32);
extern void col_resolve_actor_all(ZombieMainActor *);
extern void col_check_actor_bg(ZombieMainActor *, s32);
extern s32 blk_path_update_enemy_route(ZombieMainActor *, ZombiePosBox *, s32, s32);
extern u32 blk_path_find_zone_at_pos(s32, s32);
extern void zombie_update_crawl_blood(ZombieMainActor *, s32, s32);
extern void zombie_update_severed_head(ZombieMainActor *);
extern void zombie_spawn_water_splash(ZombieMainActor *);
extern void zombie_update_severed_arm(ZombieMainActor *);
extern void shadow_alloc_slot(void **, s32, s32, s32, void *);
extern void shadow_post_render_noop(void *, s32, s32, s32);
extern void t64rq_bind_secondary_tex_variant(ZombieMainActor *, Re2PartsWork *, s32);
extern void zombie_apply_burn_fx(ZombieMainActor *);
extern void zombie_pl_bite_dispatch(void *, s32, s32);
extern void zombie_pl_death_dispatch(void *, s32, s32);
extern void actor_pin_foot_ik_anchor(void *, s32, s32);
extern u32 blk_path_pick_random_zone(void);
extern s32 actor_calc_turn_step_yaw(void *, s16, s32);
extern u8 actor_same_facing_hemi(void *, void *);
extern s32 actor_check_struggle_input(void);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern s32 pl_apply_damage(u8, s32);

extern u8 g_game_state[];
extern u8 g_player_actor[];
extern ZombiePosBox g_player_pos;
extern void actor_apply_grapple_offset(void *, void *, void *, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern s32 actor_is_outside_yaw_cone(void *, void *, s16, s32);
extern s32 actor_rand_u8(void);
extern void actor_sync_grapple_origin(void *, s32, s32, s32);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern s32 esp_spawn_basic(s32, s32, void *, void *);
extern s32 skelanim_advance_frame_only(void *, void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_actor_sfx(s32, void *);

void zombie_update(ZombieMainActor *actor) {
    s32 pad[2];
    ZombiePosBox *tgt = &g_player_pos;

    if (((Re2GameState *)g_game_state)->status_flg & ZMB_STATUS_PARTNER_ACTIVE) {
        if ((actor->partner_dist_flags & ZMB_PARTNER_DIST_MODE_MASK) == ZMB_PARTNER_DIST_VALID) {
            tgt = &RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], ZombieMainActor)->pos.box;
        }
        if ((u8)blk_path_find_zone_at_pos(tgt->pos_x_lo, tgt->pos_z_lo) == INVALID_IDX_U8) {
            tgt = &g_player_pos;
        }
    }

    blk_path_update_enemy_route(actor, tgt, actor->path_zone_id, 0);
    if (((Re2GameState *)g_game_state)->scenario_flags & ZMB_GAME_STATUS_PAUSE) {
        return;
    }

    if ((actor->attr_flags & 1) || (actor->ai_flags & 2)) {
        actor->flags |= ZMB_BE_FLAG_LOW_TARGET;
    }

    if ((actor->flags & ZMB_BE_FLAG_TARGET_MASK) == ZMB_BE_FLAG_LOW_TARGET) {
        u16 w;
        actor->flags |= ZMB_BE_FLAG_LOW_TARGET;
        w = ((Re2GameState *)g_game_state)->player_weapon_id & ZMB_WEAPON_ID_MASK;
        if (w != WPN_SPARK_SHOT && w != WPN_GATLING_GUN) {
            if ((((Re2GameState *)g_game_state)->player_aim_flg & ZMB_PL_AIM_DOWN_BIT) && (((Re2GameState *)g_game_state)->player_pos_y.w - ZMB_AIM_DOWN_Y_DIFF < actor->pos.w.y)) {
                actor->flags &= ~ZMB_BE_FLAG_LOW_TARGET;
            }
            if ((((Re2GameState *)g_game_state)->player_aim_flg & ZMB_PL_AIM_MID_BIT) && (((Re2GameState *)g_game_state)->player_pos_y.w - ZMB_AIM_MID_Y_DIFF < actor->pos.w.y)) {
                actor->flags &= ~ZMB_BE_FLAG_LOW_TARGET;
            }
        }
    }

    if (actor->voice_cooldown != 0) {
        actor->voice_cooldown--;
    }
    if (actor->chase_cooldown != 0) {
        actor->chase_cooldown--;
    }
    if (actor->invuln_timer & BIT_MASK_7) {
        actor->invuln_timer--;
    }
    if (actor->alert_timer != 0) {
        actor->alert_timer--;
        ((Re2GameState *)g_game_state)->ivy_global_flg |= ZMB_ROOM_ALERT_BIT;
    }

    RE2_FPTR_GET(k_zombie_main_state_tbl[actor->routine.b.r0], k_zombie_main_state_tbl_PcFn)(actor, actor->main_anim_a, actor->main_anim_b);
    zombie_update_severed_arm(actor);

    RE2_PTR_SET(actor->target_actor, void, (s32 *)g_player_actor);
    actor->tick_counter++;
    actor->room_flags &= ~2;
    if ((actor->attr_flags & ZMB_ATTR_NO_TARGET) || (actor->ai_flags & ZMB_AI_FLAG_DOWNED)) {
        actor->room_flags |= 2;
    }

    ik_update_head_yaw_only(actor, actor->rot_y.s);
    zombie_update_crawl_blood(actor, actor->main_anim_a, actor->main_anim_b);

    if (actor->water_height != 0 && ((Re2GameState *)g_game_state)->pl_hp >= 0) {
        if (RE2_PTR_GET(actor->parts, Re2PartsWork)->world_y.w - ZMB_WATER_SPLASH_Y_OFS < actor->water_height && (actor->anim_state.b.frame & BIT_MASK_4) == 1 && actor->vel_x >= ZMB_WATER_SPLASH_MIN_VEL) {
            zombie_spawn_water_splash(actor);
        }
        if ((*RE2_PTR_GET(actor->anim_event_ptr, u32) & ZMB_ANIM_EVT_CODE_MASK) == ZMB_ANIM_EVT_STEP_A) {
            zombie_spawn_water_splash(actor);
        }
        if ((*RE2_PTR_GET(actor->anim_event_ptr, u32) & ZMB_ANIM_EVT_CODE_MASK) == ZMB_ANIM_EVT_STEP_B) {
            zombie_spawn_water_splash(actor);
        }
    }

    zombie_update_severed_head(actor);
    actor->prev_state_word = actor->routine.w;
    actor_trigger_anim_sfx(actor);
    col_resolve_actor_all(actor);
    col_check_actor_bg(actor, ZMB_BG_COL_RADIUS);
}

void zombie_init(ZombieMainActor *actor, s32 anim_hdr, s32 anim_data) {
    s32 pad_sp[2];
    ZombieGaitTable tbl = k_zombie_init_gait_tbl;
    s32 tex_variant;
    Re2PartsWork *p;

    actor->routine.w = RE2_RTN_MOVE_0;
    actor->ofs_z = 0;
    actor->ofs_y = 0;
    actor->ofs_x = 0;
    actor->invuln_timer = 0;
    actor->hp = k_zombie_hp_normal_tbl[((actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 3)) & BIT_MASK_4];
    if (((Re2GameState *)g_game_state)->sys_flags & ZMB_DIFFICULTY_EASY_BIT) {
        actor->hp = k_zombie_hp_easy_tbl[((actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 3)) & BIT_MASK_4];
    }
    if (!(((Re2GameState *)g_game_state)->sys_flags & ZMB_DIFFICULTY_EASY_BIT) && ((Re2GameState *)g_game_state)->enemy_count < 4) {
        actor->hp += ZMB_EARLY_STAGE_HP_BONUS;
    }
    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[8];
    actor->neck_bone_a = ZMB_NECK_BONE_IDX;
    actor->neck_bone_b = ZMB_NECK_BONE_IDX;
    actor->neck_bone_c = ZMB_NECK_BONE_IDX;
    actor->head_part_idx = 8;
    actor->room_flags = 0;
    p->cur_rot_z = ZMB_HEAD_COL_SIZE;
    p->ang_vel_x = ZMB_HEAD_COL_SIZE;
    p->ik_limit_c = ZMB_HEAD_COL_DEPTH;
    p->col_ofs_x = 0;
    p->vel_y = 0;
    p->ik_limit_d = ZMB_HEAD_COL_HEIGHT;

    actor->walk_anim_base = tbl.b[((actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 3)) & 7];
    actor->ai_flags = 0;
    actor->ai_sub_state = 0;
    actor->fall_sub_a = 0;
    actor->fall_sub_b = (actor_rand_u8() & BIT_MASK_4) + ZMB_FALL_THRESH_NORMAL;
    actor->alert_timer = 0;
    actor->ai_counter = 0;
    actor->tick_counter = 0;
    actor->voice_cooldown = 0;
    actor->dismember_extra_a = 0;
    actor->dismember_extra_b = 0;
    actor->dismember_flag = 0;

    if (actor->actor_id == EM_ID_ZOMBIE_BRAD) {
        actor->hp = ZMB_BRAD_HP;
        actor->ai_flags |= ZMB_AI_FLAG_FAST_WALK;
    }
    if ((((actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 3)) % 3) == 0) {
        actor->ai_flags |= ZMB_AI_FLAG_FAST_WALK;
        actor->fall_sub_b = (actor_rand_u8() & BIT_MASK_4) + ZMB_FALL_THRESH_FAST;
    }

    actor->col_ofs_y = -ZMB_STAND_COL_HEIGHT;
    actor->col_w = ZMB_STAND_COL_RAD;
    actor->col_d = ZMB_STAND_COL_RAD;
    actor->col_h = ZMB_STAND_COL_HEIGHT;
    actor->col_rad_x = ZMB_STAND_COL_RAD;
    actor->col_rad_z = ZMB_STAND_COL_RAD;
    actor->attack_power = ZMB_STAND_COL_RAD;
    actor->active_flg = 1;
    actor->col_ofs_x = 0;
    actor->col_ofs_z = 0;
    actor->flags |= ZMB_BE_FLAG_TARGET_MASK;

    if (actor->actor_id == EM_ID_ZOMBIE_GIRL) {
        actor->scale_y = ZMB_SCALE_FEMALE_Y;
    }
    if (actor->actor_id == EM_ID_ZOMBIE_ARMS) {
        actor->scale_y = ZMB_SCALE_FEMALE_Y;
    }
    actor->anim_state.w = ZMB_ANIM_IDLE_STAND;
    if ((actor->attr_flags & BIT_MASK_6) == 2) {
        actor->anim_state.w = ZMB_ANIM_LYING_FACE_UP;
        actor->routine.w = ZMB_RTN_PLAY_DEAD;
        actor->ai_flags |= 4;
    }
    if ((actor->attr_flags & BIT_MASK_6) == 4) {
        actor->anim_state.w = ZMB_ANIM_LYING_FACE_DOWN;
        actor->routine.w = ZMB_RTN_PLAY_DEAD;
    }
    if ((actor->attr_flags & BIT_MASK_6) == 5) {
        actor->anim_state.w = ZMB_ANIM_LYING_FACE_UP;
        actor->routine.w = ZMB_RTN_PLAY_DEAD;
        actor->attr_flags = ZMB_ATTR_CORPSE_UP;
        actor->hp = -1;
        actor->ai_flags |= 4;
        RE2_PTR_GET(actor->parts, Re2PartsWork)[8].flags |= ZMB_PART_FLAG_HEAD_LOCK;
    }
    if ((actor->attr_flags & BIT_MASK_6) == 7) {
        actor->anim_state.w = ZMB_ANIM_LYING_FACE_DOWN;
        actor->routine.w = ZMB_RTN_PLAY_DEAD;
        actor->attr_flags = ZMB_ATTR_CORPSE_DOWN;
        actor->hp = -1;
        RE2_PTR_GET(actor->parts, Re2PartsWork)[8].flags |= ZMB_PART_FLAG_HEAD_LOCK;
    }
    if ((actor->attr_flags & BIT_MASK_6) == 6) {
        actor->routine.w = RE2_RTN_MOVE_1;
    }
    if ((actor->attr_flags & BIT_MASK_6) == 8) {
        actor->anim_state.w = ZMB_ANIM_FEAST_LOOP;
        actor->routine.w = ZMB_RTN_FEAST;
    }
    if (actor->attr_flags & 1) {
        actor->anim_state.w = ZMB_ANIM_LYING_FACE_DOWN;
        actor->col_w = ZMB_CRAWL_COL_RAD;
        actor->col_d = ZMB_CRAWL_COL_RAD;
        actor->col_rad_x = ZMB_CRAWL_COL_RAD;
        actor->col_rad_z = ZMB_CRAWL_COL_RAD;
        actor->col_ofs_y = -ZMB_CRAWL_COL_HEIGHT;
        actor->col_h = ZMB_CRAWL_COL_HEIGHT;
        actor->attr_flags |= ZMB_ATTR_PRONE;
        actor->flags = (actor->flags & ZMB_BE_FLAG_TARGET_CLR) | ZMB_BE_FLAG_LOW_TARGET;
        actor->hp /= 2;
    }
    if ((actor->attr_flags & BIT_MASK_6) == 1) {
        actor->routine.w = RE2_RTN_MOVE_2;
    }
    if ((actor->attr_flags & BIT_MASK_6) == 3) {
        actor->routine.w = RE2_RTN_MOVE_0;
    }
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZMB_ANIM_SPEED_NORMAL);

    if ((actor->attr_flags & BIT_MASK_6) == ZMB_INIT_MODE_CRAWL_AMBUSH) {
        actor->col_ofs_y = -ZMB_CRAWL_COL_HEIGHT;
        actor->col_h = ZMB_CRAWL_COL_HEIGHT;
        actor->routine.w = ZMB_RTN_CRAWL_AMBUSH;
        actor->fall_sub_a = 0;
        actor->col_w = 0;
        actor->col_d = 0;
        actor->col_rad_x = 0;
        actor->col_rad_z = 0;
        actor->anim_state.w = 0;
        actor->invuln_timer |= ZMB_INVULN_LOCK_BIT;
        actor->flags = (actor->flags & ZMB_BE_FLAG_TARGET_CLR) | ZMB_BE_FLAG_LOW_TARGET;
        actor->ai_flags = (actor->ai_flags & ~4) | 2;
        actor->flags |= 8;
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, actor->crawl_anim_a), RE2_PTR(void, actor->crawl_anim_b), ZMB_ANIM_SPEED_NORMAL);
    }
    shadow_alloc_slot((void **)&actor->shadow_slot, 0, ZMB_SHADOW_SIZE_PACKED, 0, &RE2_PTR_GET(actor->parts, Re2PartsWork)[0].world_x.w);

    if (actor->actor_id == EM_ID_ZOMBIE_GUY1) {
        if (actor_rand_u8() & 1) {
            shadow_post_render_noop(&RE2_PTR_GET(actor->parts, Re2PartsWork)[8].render_flags, actor->tex_page_base + 2, 0, actor->clut_base + ZMB_CLUT_VARIANT_A);
        }
        if (!(actor_rand_u8() & 1)) {
            p = RE2_PTR_GET(actor->parts, Re2PartsWork);
            shadow_post_render_noop(&p->render_flags, actor->tex_page_base + 3, 0, actor->clut_base + ZMB_CLUT_VARIANT_B);
            shadow_post_render_noop(&RE2_PTR_GET(actor->parts, Re2PartsWork)[16].render_flags, actor->tex_page_base + 3, 0, actor->clut_base + ZMB_CLUT_VARIANT_B);
            shadow_post_render_noop(&RE2_PTR_GET(actor->parts, Re2PartsWork)[1].render_flags, actor->tex_page_base + 3, 0, actor->clut_base + ZMB_CLUT_VARIANT_B);
            shadow_post_render_noop(&RE2_PTR_GET(actor->parts, Re2PartsWork)[2].render_flags, actor->tex_page_base + 3, 0, actor->clut_base + ZMB_CLUT_VARIANT_B);
            shadow_post_render_noop(&RE2_PTR_GET(actor->parts, Re2PartsWork)[3].render_flags, actor->tex_page_base + 3, 0, actor->clut_base + ZMB_CLUT_VARIANT_B);
            shadow_post_render_noop(&RE2_PTR_GET(actor->parts, Re2PartsWork)[4].render_flags, actor->tex_page_base + 3, 0, actor->clut_base + ZMB_CLUT_VARIANT_B);
            shadow_post_render_noop(&RE2_PTR_GET(actor->parts, Re2PartsWork)[5].render_flags, actor->tex_page_base + 3, 0, actor->clut_base + ZMB_CLUT_VARIANT_B);
            shadow_post_render_noop(&RE2_PTR_GET(actor->parts, Re2PartsWork)[6].render_flags, actor->tex_page_base + 3, 0, actor->clut_base + ZMB_CLUT_VARIANT_B);
            shadow_post_render_noop(&RE2_PTR_GET(actor->parts, Re2PartsWork)[7].render_flags, actor->tex_page_base + 3, 0, actor->clut_base + ZMB_CLUT_VARIANT_B);
            shadow_post_render_noop(&RE2_PTR_GET(actor->parts, Re2PartsWork)[9].render_flags, actor->tex_page_base + 3, 0, actor->clut_base + ZMB_CLUT_VARIANT_B);
            shadow_post_render_noop(&RE2_PTR_GET(actor->parts, Re2PartsWork)[10].render_flags, actor->tex_page_base + 3, 0, actor->clut_base + ZMB_CLUT_VARIANT_B);
            shadow_post_render_noop(&RE2_PTR_GET(actor->parts, Re2PartsWork)[11].render_flags, actor->tex_page_base + 2, 0, actor->clut_base + ZMB_CLUT_VARIANT_A);
            shadow_post_render_noop(&RE2_PTR_GET(actor->parts, Re2PartsWork)[12].render_flags, actor->tex_page_base + 3, 0, actor->clut_base + ZMB_CLUT_VARIANT_B);
            shadow_post_render_noop(&RE2_PTR_GET(actor->parts, Re2PartsWork)[13].render_flags, actor->tex_page_base + 3, 0, actor->clut_base + ZMB_CLUT_VARIANT_B);
            shadow_post_render_noop(&RE2_PTR_GET(actor->parts, Re2PartsWork)[14].render_flags, actor->tex_page_base + 2, 0, actor->clut_base + ZMB_CLUT_VARIANT_A);
        }
    }
    if (actor->actor_id == EM_ID_ZOMBIE_1F) {
        if (!(actor->tex_variant_flg & ZMB_TEX_VARIANT_LOCK_MASK)) {
            s32 r1 = actor_rand_u8();
            s32 r2 = actor_rand_u8();
            tex_variant = ((r1 & BYTE_MASK) + ((r2 & BYTE_MASK) << (actor_rand_u8() & 3))) % 3;
        }
        if (actor->tex_variant_flg & BIT_MASK_6) {
            tex_variant = (actor->tex_variant_flg & BIT_MASK_6) - 1;
        }
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[0], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[1], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[2], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[3], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[4], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[5], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[6], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[7], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[9], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[10], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[12], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[13], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[16], tex_variant);
    }
    if (actor->attr_flags & ZMB_ATTR_BURNING) {
        zombie_apply_burn_fx(actor);
    }
    RE2_PTR_GET(actor->parts, Re2PartsWork)[15].flags = 0;
    RE2_PTR_GET(actor->parts, Re2PartsWork)[16].flags = 0;
    RE2_PTR_SET(((Re2GameState *)g_game_state)->pl_hit_cb_tbl[actor->actor_id - EM_ID_ZOMBIE_COP], void, (void *)zombie_pl_bite_dispatch);
    RE2_PTR_SET(((Re2GameState *)g_game_state)->em_pl_death_tbl[actor->actor_id - EM_ID_ZOMBIE_COP], void, (void *)zombie_pl_death_dispatch);
}

void zombie_ai_dispatch(ZombieMainActor *actor, s32 anim_hdr, s32 anim_data) {
    u32 idx = actor->attr_flags & BIT_MASK_6;
    RE2_FPTR_GET(k_zombie_ai_mode_tbl[idx], k_zombie_ai_mode_tbl_PcFn)(actor, anim_hdr, anim_data);
}

void zombie_stand_dispatch(ZombieMainActor *actor, s32 anim_hdr, s32 anim_data) {
    RE2_FPTR_GET(k_zombie_stand_think_tbl[actor->routine.b.r1], k_zombie_stand_think_tbl_PcFn)(actor);
    RE2_FPTR_GET(k_zombie_stand_action_tbl[actor->routine.b.r1], k_zombie_stand_action_tbl_PcFn)(actor, anim_hdr, anim_data);
}

void zombie_crawl_dispatch(ZombieMainActor *actor, s32 anim_hdr, s32 anim_data) {
    RE2_FPTR_GET(k_zombie_crawl_think_tbl[actor->routine.b.r1], k_zombie_crawl_think_tbl_PcFn)(actor);
    RE2_FPTR_GET(k_zombie_crawl_action_tbl[actor->routine.b.r1], k_zombie_crawl_action_tbl_PcFn)(actor, anim_hdr, anim_data);
}

void zombie_idle_check(Re2Actor *actor) {
    u32 dist;
    s32 r1;
    s16 r1_b;
    s32 r2;

    dist = actor->dist_to_player;
    r1 = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90);
    r2 = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ZMB_TURN_CONE_NARROW);
    r1_b = r1;
    if (dist < ZMB_DIST_SIGHT_IDLE_U && (s16)r1 == 0 && (actor->target_dist & ZMB_SIGHT_FLAG_VISIBLE)) {
        actor->routine.s_word = RE2_RTN_MOVE_1;
    }
    if (dist < ZMB_DIST_REACT_MID_U && (s16)r2 != 0 && (((Re2GameState *)g_game_state)->hud_flg & ZMB_PL_ACT_NOISY_MASK) && (actor->target_dist & ZMB_SIGHT_FLAG_VISIBLE) && !(actor_rand_u8() & 1)) {
        actor->routine.s_word = ZMB_RTN_TURN_ALERT;
    }
    if (dist < ZMB_DIST_REACT_NEAR_U && r1_b != 0 && (actor->target_dist & ZMB_SIGHT_FLAG_VISIBLE) && (((Re2GameState *)g_game_state)->hud_flg & ZMB_PL_ACT_MOVE_MASK) && (actor_rand_u8() & 1)) {
        actor->routine.s_word = ZMB_RTN_TURN_ALERT;
    }
}

enum ZombieIdleStep {
    ZOMBIE_IDLE_STAND_INIT  = 0,
    ZOMBIE_IDLE_STAND_WAIT  = 1,
    ZOMBIE_IDLE_WANDER_INIT = 2,
    ZOMBIE_IDLE_WANDER_WALK = 3
};

void zombie_idle_update(ZombieMainActor *actor, s32 anim_hdr, s32 anim_data) {
    u16 next_voice_timer;
    u16 next_idle_timer;
    u8 sub_step;

    sub_step = actor->routine.b.r2;
    switch (sub_step) {
    case ZOMBIE_IDLE_STAND_INIT:
        actor->anim_state.sw = RE2_BE4(((actor_rand_u8() & BIT_MASK_5) << 16) + ZMB_ANIM_FLAGS_BLEND);
        actor->routine.b.r2 = 1U;
        actor->timer_a = (u16) ((actor_rand_u8() & BYTE_MASK) + ZMB_TIMER_IDLE_BASE);
        actor->timer_b = (u16) ((actor_rand_u8() & BYTE_MASK) + ZMB_TIMER_MOAN_BASE);

    case ZOMBIE_IDLE_STAND_WAIT:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZMB_ANIM_SPEED_NORMAL);
        next_voice_timer = actor->timer_b - 1;
        actor->timer_b = next_voice_timer;
        if ((s16) next_voice_timer == -1) {
            if ((actor->voice_cooldown == 0) && (actor_rand_u8() & 1)) {
                sndmgr_queue_actor_sfx(ZMB_SFX_MOAN_B, actor);
                actor->voice_cooldown = ZMB_VOICE_COOLDOWN_U;
            }
            actor->timer_b = (u16) ((actor_rand_u8() & BYTE_MASK) + ZMB_TIMER_MOAN_BASE);
        }
        if (actor->anim_state.b.b2 == 0) {
            actor_pin_foot_ik_anchor(actor, 0, 1);
        }
        if ((actor->timer_b == 0) && !(actor_rand_u8() & 1)) {
            actor->routine.b.r2 = 2U;
        }
        if (actor->timer_a == 0) {
            if ((actor->dist_to_player < ZMB_DIST_WAKE_SIGHT_U) && (actor->sight_flags & ZMB_SIGHT_FLAG_VISIBLE)) {
                actor->routine.sw = RE2_RTN_MOVE_1;
            }
            if (actor->timer_a != 0) {
                goto dec_idle_timer;
            }
            return;
        }
dec_idle_timer:
        actor->timer_a = (u16) (actor->timer_a - 1);
        return;
    case ZOMBIE_IDLE_WANDER_INIT:
        actor->routine.b.r2 = 3U;
        actor->anim_state.sw = RE2_BE4((actor->walk_anim_base << 24) + ZMB_ANIM_FLAGS_BLEND);
        actor->timer_a = (u16) ((actor_rand_u8() & BYTE_MASK) + ZMB_TIMER_IDLE_BASE);
        actor->path_zone_id = blk_path_pick_random_zone();
        actor->ai_flags |= ZMB_AI_FLAG_WANDER;

    case ZOMBIE_IDLE_WANDER_WALK:
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, ZMB_TURN_SPEED_NORMAL);
        actor_extract_anim_root_delta(actor, RE2_PTR(void, actor->anim_ptr_a), RE2_PTR(void, actor->anim_ptr_b), 0);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, actor->anim_ptr_a), RE2_PTR(void, actor->anim_ptr_b), ZMB_ANIM_SPEED_NORMAL);
        actor_apply_local_vel_xz(actor, 0);
        next_idle_timer = actor->timer_a - 1;
        actor->timer_a = next_idle_timer;
        if ((next_idle_timer << 16) == 0) {
            actor->routine.b.r2 = 0U;
            actor->ai_flags &= ZMB_AI_FLAG_WANDER_CLR;
        }
        if (actor->dist_to_player < ZMB_DIST_REACT_MID_U) {
            actor->routine.sw = RE2_RTN_MOVE_1;
            actor->ai_flags &= ZMB_AI_FLAG_WANDER_CLR;
        }
        if ((actor->dist_to_player < ZMB_DIST_WAKE_SIGHT_U) && (actor->sight_flags & ZMB_SIGHT_FLAG_VISIBLE)) {
            actor->routine.sw = RE2_RTN_MOVE_1;
            actor->ai_flags &= ZMB_AI_FLAG_WANDER_CLR;
        }
        break;
    }
}

void zombie_play_walk_se(ZombieMainActor *actor) {
    u32 sfx_id;
    u32 event_word;

    event_word = *RE2_PTR_GET(actor->anim_event_ptr, u32);
    if ((event_word & ZMB_ANIM_EVT_STEP_A) && ((sfx_id = event_word >> 28) < 2U)) {
        if ((sfx_id << 1) & 1U) {
            sfx_id = event_word;
        }
        sndmgr_queue_actor_sfx(sfx_id, actor);
    }
}

void zombie_walk_check(Re2Actor *actor) {
    u32 dist = actor->dist_to_player;
    s16 r1;
    s16 r2;

    r1 = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90);
    r2 = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_45);
    actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ZMB_CONE_WIDE_CHECK);
    if (actor->chase_cooldown == 0) {
        if ((actor->partner_dist_flags & ZMB_PARTNER_DIST_MODE_MASK) && (actor->partner_dist_flags & ZMB_DIST_VALUE_MASK) < ZMB_DIST_REACT_NEAR_U && actor_calc_turn_step_yaw(actor, actor->partner_yaw, ANGLE_22_5) == 0) {
            actor->routine.s_word = ZMB_RTN_VOMIT_ATTACK;
            return;
        }
        if (actor->chase_cooldown == 0 && r2 == 0 && dist < ZMB_DIST_REACT_NEAR_U && actor->floor_no != ((Re2GameState *)g_game_state)->player_floor_idx && ((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
            actor->routine.s_word = ZMB_RTN_VOMIT_ATTACK;
        }
    }
    if (actor->path_flags & ZMB_PATH_FLAG_STAIR_MASK) {
        if (actor->move_flags_1ac & 1) {
            actor->routine.s_word = ZMB_RTN_STAIR_CLIMB;
        }
    }
    if (dist < ZMB_DIST_WALK_ALERT_FAR_U && r1 != 0) {
        if ((((Re2GameState *)g_game_state)->hud_flg & ZMB_PL_ACT_NOISY_MASK) && !(actor_rand_u8() & 3)) {
            actor->routine.s_word = ZMB_RTN_TURN_ALERT;
        }
    }
    if (dist < ZMB_DIST_WALK_ALERT_MID_U && r1 != 0) {
        if ((((Re2GameState *)g_game_state)->hud_flg & ZMB_PL_ACT_MOVE_MASK) && !(actor_rand_u8() & 1)) {
            actor->routine.s_word = ZMB_RTN_TURN_ALERT;
        }
    }
    if (((Re2GameState *)g_game_state)->player_char_id != ZMB_CHAR_ID_SPECIAL) {
        if (dist < ZMB_DIST_GRAB_RANGE_U && !(((Re2GameState *)g_game_state)->player_invuln_flg & ZMB_INVULN_LOCK_BIT)) {
            if (actor->floor_no == ((Re2GameState *)g_game_state)->player_floor_idx) {
                if (!(actor->ai_flags & ZMB_AI_FLAG_NO_LEFT_ARM) && actor_is_outside_yaw_cone(&actor->pos_x.w, &g_player_pos, actor->rot_y.u + ANGLE_22_5, ANGLE_22_5) == 0) {
                    actor->routine.s_word = ZMB_RTN_GRAB_ATTACK;
                    ((Re2GameState *)g_game_state)->player_invuln_flg |= ZMB_INVULN_LOCK_BIT;
                }
                if (!(actor->ai_flags & ZMB_AI_FLAG_NO_RIGHT_ARM) && actor_is_outside_yaw_cone(&actor->pos_x.w, &g_player_pos, actor->rot_y.u - ANGLE_22_5, ANGLE_22_5) == 0) {
                    actor->routine.s_word = ZMB_RTN_GRAB_ATTACK;
                    ((Re2GameState *)g_game_state)->player_invuln_flg |= ZMB_INVULN_LOCK_BIT;
                }
            }
        }
    } else if (actor->chase_cooldown == 0 && r2 == 0 && dist < ZMB_DIST_REACT_NEAR_U && ((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
        actor->routine.s_word = ZMB_RTN_VOMIT_ATTACK;
    }
    if (((Re2GameState *)g_game_state)->pl_hp == ZMB_WATER_DEPTH_PRONE && r2 == 0 && dist < ZMB_DIST_WATER_FEAST_U) {
        actor->routine.s_word = ZMB_RTN_FEAST_WATER;
        actor->status_flags |= ZMB_ATTR_NO_TARGET;
    }
}

enum ZombieWalkStep {
    ZOMBIE_WALK_INIT = 0,
    ZOMBIE_WALK_STEP = 1
};

void zombie_walk_update(ZombieMainActor *actor) {
    s16 rot;

    switch (actor->routine.b.r2) {
    case ZOMBIE_WALK_INIT:
        actor->routine.b.r2 = 1;
        actor->anim_state.sw = RE2_BE4((actor->walk_anim_base << 24) + ZMB_ANIM_FLAGS_BLEND);
        actor->sway_idx = (actor_rand_u8() & BIT_MASK_4) * 2;
        actor->timer_a = (actor_rand_u8() & BYTE_MASK) + (k_zombie_walk_sway_tbl[actor->sway_idx] & S16_MAX_VAL);
        actor->sway_timer = (actor_rand_u8() & BIT_MASK_5) + ZMB_SWAY_TIMER_BASE;
        actor_extract_anim_root_delta(actor, RE2_PTR(void, actor->anim_ptr_a), RE2_PTR(void, actor->anim_ptr_b), 0);
        actor->anim_state.b.frame = actor_rand_u8() & BIT_MASK_5;
        actor_extract_anim_root_delta(actor, RE2_PTR(void, actor->anim_ptr_a), RE2_PTR(void, actor->anim_ptr_b), 0);
        actor->timer_b = (((u32)actor_rand_u8() & BYTE_MASK) >> 3) + ZMB_LUNGE_CHECK_TIMER_BASE;
    case ZOMBIE_WALK_STEP:
        if (--actor->timer_a == -1) {
            if (++actor->sway_idx >= ZMB_SWAY_TBL_LEN) {
                actor->sway_idx = 0;
            }
            actor->timer_a = (actor_rand_u8() & BIT_MASK_5) + (k_zombie_walk_sway_tbl[actor->sway_idx] & S16_MAX_VAL);
            actor->rot_y.s = (s16)(actor->rot_y.s - ZMB_TURN_SPEED_NORMAL) + ((s32)(actor_rand_u8() & 1) << 5);
        }
        if (actor->dist_to_player >= ZMB_DIST_SWAY_FAR_U) {
            rot = 8 - ((k_zombie_walk_sway_tbl[actor->sway_idx] >> 15) * ZMB_TURN_SPEED_NORMAL);
        } else {
            rot = 8;
        }
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, rot);
        if (--actor->sway_timer == -1) {
            actor->sway_timer = (actor_rand_u8() & BIT_MASK_4) + ZMB_SWAY_TIMER_BASE;
            actor_turn_toward_xz(actor, actor->target_x, actor->target_z, ZMB_TURN_SPEED_NORMAL);
            if (actor->voice_cooldown == 0) {
                if (!(actor_rand_u8() & BIT_MASK_5)) {
                    sndmgr_queue_actor_sfx(ZMB_SFX_MOAN_A, actor);
                    actor->voice_cooldown = ZMB_VOICE_COOLDOWN;
                } else if (!(actor_rand_u8() & BIT_MASK_5)) {
                    sndmgr_queue_actor_sfx(ZMB_SFX_MOAN_B, actor);
                    actor->voice_cooldown = ZMB_VOICE_COOLDOWN;
                }
            }
        }
        if (actor->dist_to_player < ZMB_DIST_REACT_MID_U) {
            actor_turn_toward_xz(actor, actor->target_x, actor->target_z, ZMB_TURN_SPEED_NORMAL);
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, actor->anim_ptr_a), RE2_PTR(void, actor->anim_ptr_b), 0);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, actor->anim_ptr_a), RE2_PTR(void, actor->anim_ptr_b), ZMB_ANIM_SPEED_NORMAL);
        if ((actor->attr_flags & ZMB_ATTR_BURNING) || (actor->ai_flags & ZMB_AI_FLAG_FAST_WALK)) {
            if ((u8)(actor->anim_state.b.frame % 3) == 2) {
                zombie_play_walk_se(actor);
                actor_turn_toward_xz(actor, actor->target_x, actor->target_z, 8);
                skelanim_advance_frame_only(actor, RE2_PTR(void, actor->anim_ptr_b));
            }
        }
        actor_apply_local_vel_xz(actor, 0);
        if (--actor->timer_b == 0) {
            actor->timer_b = (((u32)actor_rand_u8() & BYTE_MASK) >> 3) + ZMB_LUNGE_CHECK_TIMER_BASE;
            if (!(actor_rand_u8() & 3) && actor->dist_to_player < ZMB_DIST_SIGHT_IDLE_U) {
                actor->routine.sw = RE2_RTN_MOVE_2;
            }
        }
        if ((actor->attr_flags & ZMB_ATTR_BURNING) || (actor->ai_flags & ZMB_AI_FLAG_POISON_CONFUSE)) {
            if (!(actor->tick_counter & 7) && (actor->ai_flags & ZMB_AI_FLAG_BURN_TICK)) {
                u32 r = actor_rand_u8();
                actor->rot_y.s = (s16)(actor->rot_y.s + ZMB_BURN_YAW_JITTER) - ((((s32)(r & BYTE_MASK) >> (actor_rand_u8() & 3)) & 1) << 7);
                if (--actor->hp < 0) {
                    actor->routine.sw = ZMB_RTN_DIE_BURN;
                    if (actor->ai_flags & ZMB_AI_FLAG_POISON_CONFUSE) {
                        actor->routine.sw = ZMB_RTN_DIE_CONFUSE;
                    }
                    actor->dmg_zone = 4;
                    actor->invuln_timer |= ZMB_INVULN_LOCK_BIT;
                    actor->ai_flags |= ZMB_AI_FLAG_BURN_DEAD;
                    return;
                }
            }
            if (actor->ai_flags & ZMB_AI_FLAG_POISON_CONFUSE) {
                actor->rot_y.s -= (((u32)actor_rand_u8() & BYTE_MASK) >> 1) - ZMB_BURN_YAW_JITTER;
            }
        }
        if (actor->dist_to_player < ZMB_DIST_REACT_NEAR_U) {
            if (actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_45) == 0 &&
                !(((Re2GameState *)g_game_state)->player_invuln_flg & ZMB_INVULN_LOCK_BIT)) {
                actor->routine.sw = RE2_RTN_MOVE_2;
            }
        }
        if ((((Re2GameState *)g_game_state)->hud_flg & 4) && actor->dist_to_player < ZMB_DIST_WALK_ALERT_MID_U) {
            if (actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ZMB_CONE_PLAYER_RUN) == 0) {
                actor->routine.sw = RE2_RTN_MOVE_2;
            }
        }
        break;
    }
}

void zombie_lunge_walk_check(Re2Actor *actor) {
    u32 dist = actor->dist_to_player;
    s16 r1;
    s16 r2;

    r1 = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90);
    r2 = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_45);
    actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ZMB_CONE_WIDE_CHECK);
    if (actor->chase_cooldown == 0) {
        if ((actor->partner_dist_flags & ZMB_PARTNER_DIST_MODE_MASK) && (actor->partner_dist_flags & ZMB_DIST_VALUE_MASK) < ZMB_DIST_REACT_NEAR_U && actor_calc_turn_step_yaw(actor, actor->partner_yaw, ANGLE_22_5) == 0) {
            actor->routine.s_word = ZMB_RTN_VOMIT_ATTACK;
            return;
        }
        if (actor->chase_cooldown == 0 && r2 == 0 && dist < ZMB_DIST_REACT_NEAR_U && actor->floor_no != ((Re2GameState *)g_game_state)->player_floor_idx && ((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
            actor->routine.s_word = ZMB_RTN_VOMIT_ATTACK;
        }
    }
    if (actor->path_flags & ZMB_PATH_FLAG_STAIR_MASK) {
        if (actor->move_flags_1ac & 1) {
            actor->routine.s_word = ZMB_RTN_STAIR_CLIMB;
        }
    }
    if (dist < ZMB_DIST_REACT_MID_U && r1 != 0) {
        if ((((Re2GameState *)g_game_state)->hud_flg & ZMB_PL_ACT_MOVE_MASK) && !(actor_rand_u8() & 1)) {
            actor->routine.s_word = ZMB_RTN_TURN_ALERT;
        }
    }
    if (((Re2GameState *)g_game_state)->player_char_id != ZMB_CHAR_ID_SPECIAL) {
        if (dist < ZMB_DIST_GRAB_RANGE_U && !(((Re2GameState *)g_game_state)->player_invuln_flg & ZMB_INVULN_LOCK_BIT)) {
            if (actor->floor_no == ((Re2GameState *)g_game_state)->player_floor_idx) {
                if (!(actor->ai_flags & ZMB_AI_FLAG_NO_LEFT_ARM) && actor_is_outside_yaw_cone(&actor->pos_x.w, &g_player_pos, actor->rot_y.u + ANGLE_22_5, ANGLE_22_5) == 0) {
                    actor->routine.s_word = ZMB_RTN_GRAB_ATTACK;
                    ((Re2GameState *)g_game_state)->player_invuln_flg |= ZMB_INVULN_LOCK_BIT;
                }
                if (!(actor->ai_flags & ZMB_AI_FLAG_NO_RIGHT_ARM) && actor_is_outside_yaw_cone(&actor->pos_x.w, &g_player_pos, actor->rot_y.u - ANGLE_22_5, ANGLE_22_5) == 0) {
                    actor->routine.s_word = ZMB_RTN_GRAB_ATTACK;
                    ((Re2GameState *)g_game_state)->player_invuln_flg |= ZMB_INVULN_LOCK_BIT;
                }
            }
        }
    } else if (actor->chase_cooldown == 0 && r2 == 0 && dist < ZMB_DIST_REACT_NEAR_U && ((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
        actor->routine.s_word = ZMB_RTN_VOMIT_ATTACK;
    }
    if (((Re2GameState *)g_game_state)->pl_hp == ZMB_WATER_DEPTH_PRONE && r2 == 0 && dist < ZMB_DIST_WATER_FEAST_U) {
        actor->routine.s_word = ZMB_RTN_FEAST_WATER;
        actor->status_flags |= ZMB_ATTR_NO_TARGET;
    }
}

enum ZombieLungeStep {
    ZOMBIE_LUNGE_INIT = 0,
    ZOMBIE_LUNGE_STEP = 1
};

void zombie_lunge_walk_update(ZombieMainActor *actor) {
    switch (actor->routine.b.r2) {
    case ZOMBIE_LUNGE_INIT:
        actor->routine.b.r2 = 1;
        actor->anim_state.sw = RE2_BE4(((actor->walk_anim_base + 4) << 24) + ZMB_ANIM_FLAGS_BLEND);
        actor->timer_a = (actor_rand_u8() & BIT_MASK_6) + ZMB_LUNGE_DURATION_BASE;
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx(!(actor_rand_u8() & 1) ? ZMB_SFX_MOAN_A : ZMB_SFX_MOAN_B, actor);
            actor->voice_cooldown = ZMB_VOICE_COOLDOWN;
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, actor->anim_ptr_a), RE2_PTR(void, actor->anim_ptr_b), 0);
        actor->anim_state.b.frame = actor_rand_u8() & BIT_MASK_5;
        actor_extract_anim_root_delta(actor, RE2_PTR(void, actor->anim_ptr_a), RE2_PTR(void, actor->anim_ptr_b), 0);
        actor->timer_b = (actor_rand_u8() & BIT_MASK_5) + ZMB_LUNGE_SWAY_BASE;
        actor->sway_timer = 0;
    case ZOMBIE_LUNGE_STEP:
        if (actor->sway_timer == 0) {
            actor_turn_toward_xz(actor, actor->target_x, actor->target_z, ZMB_TURN_SPEED_NORMAL);
        } else {
            actor_turn_toward_xz(actor, actor->target_x, actor->target_z, -ZMB_TURN_SPEED_NORMAL);
            actor->sway_timer -= 1;
        }
        if (actor->move_flags & 1) {
            if (--actor->timer_b == -1) {
                actor->timer_b = (actor_rand_u8() & BIT_MASK_5) + ZMB_LUNGE_SWAY_BASE;
                actor->sway_timer = (actor_rand_u8() & 7) + 5;
            }
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, actor->anim_ptr_a), RE2_PTR(void, actor->anim_ptr_b), 0);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, actor->anim_ptr_a), RE2_PTR(void, actor->anim_ptr_b), ZMB_ANIM_SPEED_NORMAL);
        if (((actor->attr_flags & ZMB_ATTR_BURNING) || (actor->ai_flags & ZMB_AI_FLAG_FAST_WALK)) && ((u8)(actor->anim_state.b.frame % 3U) == 2)) {
            zombie_play_walk_se(actor);
            skelanim_advance_frame_only(actor, RE2_PTR(void, actor->anim_ptr_b));
        }
        actor_apply_local_vel_xz(actor, 0);
        if ((actor->attr_flags & ZMB_ATTR_BURNING) || (actor->ai_flags & ZMB_AI_FLAG_POISON_CONFUSE)) {
            if (!(actor->tick_counter & 7) && (actor->ai_flags & ZMB_AI_FLAG_BURN_TICK)) {
                if (--actor->hp < 0) {
                    actor->routine.sw = ZMB_RTN_DIE_BURN;
                    if (actor->ai_flags & ZMB_AI_FLAG_POISON_CONFUSE) {
                        actor->routine.sw = ZMB_RTN_DIE_CONFUSE;
                    }
                    actor->dmg_zone = 4;
                    actor->invuln_timer |= ZMB_INVULN_LOCK_BIT;
                    actor->ai_flags |= ZMB_AI_FLAG_BURN_DEAD;
                    break;
                }
            }
            if (actor->ai_flags & ZMB_AI_FLAG_POISON_CONFUSE) {
                s32 r = (((u32)actor_rand_u8() & BYTE_MASK) >> 1) - ZMB_BURN_YAW_JITTER;
                actor->rot_y.u -= r;
            }
        }
        if ((--actor->timer_a == -1) || (((Re2GameState *)g_game_state)->player_invuln_flg & ZMB_INVULN_LOCK_BIT)) {
            actor->routine.sw = RE2_RTN_MOVE_1;
        }
        if ((actor->dist_to_player > ZMB_DIST_SIGHT_IDLE_U) || (actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90) != 0)) {
            if (actor->timer_a < ZMB_LUNGE_ABORT_TIME_THRESH) {
                actor->routine.sw = RE2_RTN_MOVE_1;
            }
        }
        break;
    }
}

void zombie_grab_check(void) {

}

enum ZombieGrabStep {
    ZOMBIE_GRAB_LATCH_INIT      = 0,
    ZOMBIE_GRAB_LATCH_ANIM      = 1,
    ZOMBIE_GRAB_BITE_INIT       = 2,
    ZOMBIE_GRAB_BITE_LOOP       = 3,
    ZOMBIE_GRAB_RELEASE_INIT    = 4,
    ZOMBIE_GRAB_RELEASE_ANIM    = 5,
    ZOMBIE_GRAB_HEAD_STOMP_DIE  = 6,
    ZOMBIE_GRAB_SHOVE_BACK_INIT = 7,
    ZOMBIE_GRAB_SHOVE_BACK_STEP = 8,
    ZOMBIE_GRAB_END_TO_IDLE     = 9
};

void zombie_grab_update(ZombieMainActor *actor, s32 anim_hdr, s32 anim_data) {
    ZombieGrabAnimTable tbl1 = k_zombie_grab_anim_tbl;
    Re2SVec sv;
    s32 pad[8];
    ZombieGrabAnimTable tbl2 = k_zombie_grab_bite_anim_tbl;
    s32 idx;

    idx = actor->attr_flags & 1;
    if (actor->actor_id == EM_ID_ZOMBIE_RANDOM || actor->actor_id == EM_ID_ZOMBIE_BRAD) {
        idx += 2;
    }

    switch (actor->routine.b.r2) {
    case ZOMBIE_GRAB_LATCH_INIT:
        actor->anim_state.sw = RE2_BE4((tbl1.v[idx][0] << 24) + ZMB_ANIM_FLAGS_BLEND);
        actor->routine.b.r2 = 1;
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_180);
        RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, void, actor);
        actor_sync_grapple_origin((Re2Actor *)g_player_actor, anim_hdr, anim_data, 0);
        g_player_state_word = RE2_BE_B1_SHIFT(actor_same_facing_hemi(actor, (Re2Actor *)g_player_actor)) | ZMB_PL_RTN_GRABBED;
        if (idx & 1) {
            ((Re2GameState *)g_game_state)->pl_r_no_1 += 2;
        }
        ((Re2GameState *)g_game_state)->player_grapple_anim_a = RE2_PTR_ADDR(RE2_PTR_GET(actor->grapple_anim_a, void));
        ((Re2GameState *)g_game_state)->player_grapple_anim_b = RE2_PTR_ADDR(RE2_PTR_GET(actor->grapple_anim_b, void));
        ((Re2GameState *)g_game_state)->player_invuln_flg |= ZMB_INVULN_LOCK_BIT;
        actor->invuln_timer = ZMB_GRAB_INVULN_FRAMES;
        actor->flags |= ZMB_BE_FLAG_GRAPPLE;
        ((Re2GameState *)g_game_state)->pl_be_flag |= ZMB_BE_FLAG_GRAPPLE;
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? ZMB_SFX_MOAN_A : ZMB_SFX_MOAN_B, actor);
            actor->voice_cooldown = ZMB_VOICE_COOLDOWN;
        }
        pad_rumble_add_ramp(ZMB_RUMBLE_GRAB_DUR, 0, ZMB_RUMBLE_BITE_POWER, 0);
        /* fallthrough */
    case ZOMBIE_GRAB_LATCH_ANIM:
        actor_apply_grapple_offset(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), 0);
        actor->routine.b.r2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZMB_ANIM_SPEED_NORMAL);
        break;
    case ZOMBIE_GRAB_BITE_INIT:
        actor->anim_state.sw = RE2_BE4((tbl1.v[idx][0] + 1) << 24);
        actor->routine.b.r2 = 3;
        actor->timer_a = ZMB_BITE_STRUGGLE_INIT;
        /* fallthrough */
    case ZOMBIE_GRAB_BITE_LOOP:
        actor_apply_grapple_offset(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), 0);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZMB_ANIM_SPEED_NORMAL);
        {
            s32 d = (actor_check_struggle_input() * 5) + 2;
            actor->timer_a -= d;
        }
        if (actor->timer_a < 0) {
            actor->routine.b.r2 = 4;
            ((Re2GameState *)g_game_state)->player_routine_2 = 4;
        }
        if (actor->anim_state.b.frame == tbl2.v[idx][0]) {
            s32 res;
            pad_rumble_add_large(6, ZMB_RUMBLE_BITE_POWER, 0);
            pad_rumble_add_small(ZMB_RUMBLE_BITE_SMALL_DUR, 0);
            pad_rumble_add_large(4, ZMB_RUMBLE_BITE_POWER, ZMB_RUMBLE_BITE2_LARGE_DELAY);
            pad_rumble_add_small(4, ZMB_RUMBLE_BITE2_SMALL_DELAY);
            sndmgr_queue_actor_sfx(3, actor);
            res = pl_apply_damage(tbl2.v[idx][1], idx & 1);
            if (res & 1) {
                actor->routine.b.r2 = 4;
                ((Re2GameState *)g_game_state)->player_routine_2 = 4;
                ((Re2GameState *)g_game_state)->player_bite_escaped = 1;
            }
            if (res & 2) {
                actor->routine.w = ZMB_RTN_BITE_RELEASE;
                ((Re2Actor *)g_player_actor)->routine.word = RE2_BE_B1_SHIFT(actor_same_facing_hemi(actor, (Re2Actor *)g_player_actor)) | ZMB_PL_RTN_BITE_DEATH;
                ((Re2GameState *)g_game_state)->sys_flags |= ZMB_GAME_FLAG_KILL_LOCK;
            }
        }
        break;
    case ZOMBIE_GRAB_RELEASE_INIT:
        actor->anim_state.sw = RE2_BE4(((tbl1.v[idx][0] + 2) << 24) + ZMB_ANIM_FLAGS_FAST_BLEND);
        actor->routine.b.r2 = 5;
        actor->timer_a = 0;
        actor->sway_timer = 0;
        pad_rumble_add_large(4, ZMB_RUMBLE_BITE_POWER, ZMB_RUMBLE_RELEASE_DELAY);
        /* fallthrough */
    case ZOMBIE_GRAB_RELEASE_ANIM:
        if ((((Re2GameState *)g_game_state)->opt_flags & 8) && !(actor->ai_flags & ZMB_AI_FLAG_NO_ARMS_MASK) && actor->anim_state.b.frame == 3 && !(idx & 1)) {
            if (!(((s32)(actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 3)) & BIT_MASK_4)) {
                actor->dismember_flag = 1;
                actor->dismember_side = actor_same_facing_hemi(actor, (Re2Actor *)g_player_actor);
                actor->dismember_side |= actor_rand_u8() & 2;
                actor->ai_flags |= ZMB_AI_FLAG_NO_RIGHT_ARM;
                if (actor->dismember_side & 2) {
                    actor->ai_flags = (actor->ai_flags & ~ZMB_AI_FLAG_NO_RIGHT_ARM) | ZMB_AI_FLAG_NO_LEFT_ARM;
                }
            }
        }
        actor_apply_grapple_offset(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), 0);
        actor->routine.b.r2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZMB_ANIM_SPEED_DOUBLE);
        if (idx & 1) {
            if ((!(((Re2GameState *)g_game_state)->player_char_id & 1) && ((Re2GameState *)g_game_state)->player_char_id < ZMB_CHAR_ID_STOMP_LIMIT) || ((Re2GameState *)g_game_state)->player_char_id == ZMB_CHAR_ID_STOMP_LIMIT || ((Re2GameState *)g_game_state)->player_char_id == ZMB_CHAR_ID_STOMP_ALT) {
                if (actor->anim_state.b.frame == ZMB_FRAME_HEAD_STOMP) {
                    Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
                    u32 flags = p[8].flags;
                    Re2PartsWork *part = &p[8];
                    if (((Re2GameState *)g_game_state)->opt_flags & 8) {
                        flags |= ZMB_PART_FLAG_HEAD_CRUSH;
                    }
                    p[8].flags = flags;
                    part->col_ofs_x = actor->rot_y.u;
                    part->ik_limit_c = 0;
                    part->cur_rot_z = 0;
                    part->vel_y = 0;
                    part->ang_vel_x = 0;
                    part->gravity_y = 0;
                    part->tint_color = ZMB_GIB_HEAD_PARAMS;
                    part = RE2_PTR_GET(actor->parts, Re2PartsWork);
                    sv.vx = 0;
                    sv.vy = ZMB_HEAD_BLOOD_Y_OFS;
                    sv.vz = 0;
                    esp_spawn_basic(ZMB_ESP_HEAD_CRUSH, actor->rot_y.s, part[0].world_mtx, &sv);
                    sndmgr_queue_actor_sfx(2, actor);
                    pad_rumble_add_large(4, ZMB_RUMBLE_BITE_POWER, 0);
                }
            } else {
                if (actor->anim_state.b.frame == ZMB_FRAME_ALT_KICK) {
                    if (((Re2GameState *)g_game_state)->opt_flags & 8) {
                        actor->ai_flags |= ZMB_AI_FLAG_ALT_KICKED;
                    }
                    sndmgr_queue_actor_sfx(8, actor);
                    pad_rumble_add_large(4, ZMB_RUMBLE_BITE_POWER, 0);
                }
            }
            if (actor->anim_state.b.frame >= ZMB_FRAME_BLOOD_START && actor->anim_state.b.frame < ZMB_FRAME_BLOOD_END && (actor->anim_state.b.frame & 1)) {
                Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
                sv.vx = 0;
                sv.vy = ZMB_NECK_SPRAY_Y_OFS;
                sv.vz = 0;
                esp_spawn_basic(ZMB_ESP_BLOOD_SPRAY, (s16)(actor->rot_y.u + ((actor_rand_u8() & BYTE_MASK) * 4) - ANGLE_45), p[8].world_mtx, &sv);
            }
        }
        if (!(idx & 1)) {
            if (actor->anim_state.b.frame == 7) {
                actor->routine.b.r2 = 7;
            }
        }
        break;
    case ZOMBIE_GRAB_HEAD_STOMP_DIE:
        actor->routine.w = ZMB_RTN_HEAD_STOMP_DEAD;
        actor->hp = -1;
        actor->ai_flags &= ~4;
        actor->flags = (actor->flags & ZMB_BE_FLAG_TARGET_CLR) | ZMB_BE_FLAG_LOW_TARGET;
        actor->invuln_timer |= ZMB_INVULN_LOCK_BIT;
        break;
    case ZOMBIE_GRAB_SHOVE_BACK_INIT:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), 0);
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), 0);
        actor->routine.b.r2 = 8;
        /* fallthrough */
    case ZOMBIE_GRAB_SHOVE_BACK_STEP:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), 0);
        actor->routine.b.r2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZMB_ANIM_SPEED_DOUBLE);
        actor->vel_x -= ZMB_SHOVE_VEL_DECEL;
        actor_apply_local_vel_xz(actor, 0);
        if ((((s32)(actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 3)) & BIT_MASK_4) != 2 && actor->anim_state.b.frame == ZMB_FRAME_HEAD_STOMP) {
            actor->routine.w = ZMB_RTN_KNOCKDOWN;
            actor->fall_sub_b = (actor_rand_u8() & BIT_MASK_4) + ZMB_FALL_THRESH_NORMAL;
            actor->sway_timer = 1;
            actor->routine.b.r2 = 1;
            actor->ai_flags &= ~8;
            actor->anim_state.sw = (RE2_BE4((((actor->sway_timer * ZMB_SHOVE_FALL_FRM_STEP) + ZMB_SHOVE_FALL_FRM_BASE) << 16)) + ZMB_ANIM_SHOVE_FALL_BASE);
            actor->flags = (actor->flags & ZMB_BE_FLAG_TARGET_CLR) | ZMB_BE_FLAG_LOW_TARGET;
            actor->fall_sub_a = 0;
            actor->sway_idx = 0;
            actor->ai_flags |= 4;
            actor->invuln_timer |= ZMB_INVULN_LOCK_BIT;
            actor->ai_flags |= ZMB_AI_FLAG_KNOCKED_DOWN;
            actor->attr_flags |= ZMB_ATTR_PRONE;
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? ZMB_SFX_FALL_A : ZMB_SFX_FALL_B, actor);
            actor->timer_a = 1;
            break;
        }
        if (actor->anim_state.b.frame >= 7 && actor->anim_state.b.frame < ZMB_FRAME_SHOVE_HIT_END && actor->col_slot != INVALID_IDX_U8) {
            ZombieMainActor *e = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[actor->col_slot], ZombieMainActor);
            if ((e->actor_id & EM_ID_ZOMBIE_COP) && e->hp >= 0) {
                u16 f = e->attr_flags;
                if (!(f & 1) && e->invuln_timer == 0 && !(e->ai_flags & 8) && !(f & ZMB_ATTR_PRONE)) {
                    e->routine.w = ZMB_RTN_CHAIN_STAGGER;
                    e->sway_idx = actor_same_facing_hemi(actor, e);
                    sndmgr_queue_actor_sfx(4, actor);
                }
            }
        }
        break;
    case ZOMBIE_GRAB_END_TO_IDLE:
        actor->routine.w = RE2_RTN_MOVE_0;
        break;
    }
}

void zombie_crawl_check(Re2Actor *actor) {
    u32 dist = actor->dist_to_player;

    actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90);
    actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_22_5);
    if (dist < ZMB_DIST_CRAWL_GRAB) {
        if (!(((Re2GameState *)g_game_state)->player_invuln_flg & ZMB_INVULN_LOCK_BIT)) {
            if (actor->floor_no == ((Re2GameState *)g_game_state)->player_floor_idx) {
                if (!(actor->ai_flags & ZMB_AI_FLAG_NO_LEFT_ARM) && actor_is_outside_yaw_cone(&actor->pos_x.w, &g_player_pos, (s16)(actor->rot_y.u + ANGLE_22_5), ANGLE_22_5) == 0) {
                    actor->routine.s_word = RE2_RTN_MOVE_1;
                    ((Re2GameState *)g_game_state)->player_invuln_flg |= ZMB_INVULN_LOCK_BIT;
                }
                if (!(actor->ai_flags & ZMB_AI_FLAG_NO_RIGHT_ARM) && actor_is_outside_yaw_cone(&actor->pos_x.w, &g_player_pos, (s16)(actor->rot_y.u - ANGLE_22_5), ANGLE_22_5) == 0) {
                    actor->routine.s_word = RE2_RTN_MOVE_1;
                    ((Re2GameState *)g_game_state)->player_invuln_flg |= ZMB_INVULN_LOCK_BIT;
                }
            }
        }
    }
}

enum ZombieCrawlStep {
    ZOMBIE_CRAWL_INIT = 0,
    ZOMBIE_CRAWL_STEP = 1
};

void zombie_crawl_update(ZombieMainActor *actor, s32 anim_hdr, s32 anim_data) {
    u16 next_turn_timer;
    u8 sub_step;

    sub_step = actor->routine.b.r2;
    switch (sub_step) {
    case ZOMBIE_CRAWL_INIT:
        actor->anim_state.sw = ZMB_ANIM_CRAWL_LOOP;
        actor->routine.b.r2 = 1U;
        actor->timer_a = (u16) ((actor_rand_u8() & 7) + 7);
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), 0);
        actor->anim_state.b.frame = (s8) (actor_rand_u8() & BIT_MASK_4);
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), 0);

    case ZOMBIE_CRAWL_STEP:
        if (actor->vel_x >= ZMB_CRAWL_TURN_MIN_VEL) {
            actor_turn_toward_xz(actor, actor->target_x, actor->target_z, ZMB_CRAWL_TURN_SPEED);
            next_turn_timer = actor->timer_a - 1;
            actor->timer_a = next_turn_timer;
            if ((s16) next_turn_timer == -1) {
                actor_turn_toward_xz(actor, actor->target_x, actor->target_z, ZMB_CRAWL_TURN_SPEED);
                actor->timer_a = (u16) ((actor_rand_u8() & 7) + 7);
            }
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), 0);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZMB_ANIM_SPEED_NORMAL);
        actor_apply_local_vel_xz(actor, 0);
        return;
    }
}

void zombie_stand_unused_check(void) {

}

void zombie_stand_unused_update(void) {

}

void zombie_knockdown_check(void) {

}

enum ZombieKnockdownStep {
    ZOMBIE_KNOCKDOWN_FALL_INIT    = 0,
    ZOMBIE_KNOCKDOWN_FALL_ANIM    = 1,
    ZOMBIE_KNOCKDOWN_DOWN_INIT    = 2,
    ZOMBIE_KNOCKDOWN_DOWN_WAIT    = 3,
    ZOMBIE_KNOCKDOWN_PAUSE_INIT   = 4,
    ZOMBIE_KNOCKDOWN_PAUSE_WAIT   = 5,
    ZOMBIE_KNOCKDOWN_RISE_INIT    = 6,
    ZOMBIE_KNOCKDOWN_RISE_ANIM    = 7,
    ZOMBIE_KNOCKDOWN_RECOVER_WALK = 8
};

void zombie_knockdown_update(ZombieMainActor *actor, s32 anim_hdr, s32 anim_data) {
    u8 anim_ids[3][2] = { { 1, 2 }, { ZMB_ANIM_ID_DOWN_PRONE, ZMB_ANIM_ID_DOWN_SUPINE }, { 8, 9 } };
    Re2SVec fx_offset;
    u16 down_wait_tbl[16] = {
        ZMB_DOWN_WAIT_LONG_LOW, ZMB_DOWN_WAIT_SHORT, ZMB_DOWN_WAIT_EXT, ZMB_DOWN_WAIT_EXT_LOW,
        ZMB_DOWN_WAIT_MIN, ZMB_DOWN_WAIT_LOW, ZMB_DOWN_WAIT_LONG, ZMB_DOWN_WAIT_MED_LOW,
        ZMB_DOWN_WAIT_LONG_PLUS, ZMB_DOWN_WAIT_BRIEF, ZMB_DOWN_WAIT_SHORT_PLUS, ZMB_DOWN_WAIT_MED_HIGH,
        ZMB_DOWN_WAIT_SHORT, ZMB_DOWN_WAIT_MAX, ZMB_DOWN_WAIT_SHORT, ZMB_DOWN_WAIT_MED
    };

    switch (actor->routine.b.r2) {
    case ZOMBIE_KNOCKDOWN_FALL_INIT:
        actor->sway_timer = actor_rand_u8() & 1;
        actor->ai_flags &= ~4;
        if (actor->sway_timer != 0) {
            actor->ai_flags |= 4;
        }
        actor->anim_state.sw = RE2_BE4((anim_ids[0][actor->sway_timer] << 24) + ((actor->sway_timer * 5 + ZMB_KNOCKDOWN_FRM_BASE) << 16) + ZMB_ANIM_FLAGS_BLEND);
        actor->routine.b.r2 = 1;
        actor->fall_sub_a = 0;
        actor->sway_idx = 0;
        actor->ai_flags |= ZMB_AI_FLAG_KNOCKED_DOWN;
        actor->flags = (actor->flags & ~ZMB_BE_FLAG_TARGET_MASK_U) | ZMB_BE_FLAG_LOW_TARGET_U;
        actor->invuln_timer |= ZMB_INVULN_LOCK_BIT;
        actor->attr_flags |= ZMB_ATTR_PRONE;
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? ZMB_SFX_FALL_A : ZMB_SFX_FALL_B, actor);
            actor->voice_cooldown = ZMB_VOICE_COOLDOWN;
        }
        actor->timer_a = 0;
        actor->vel_x = ZMB_FALL_INIT_VEL;
    case ZOMBIE_KNOCKDOWN_FALL_ANIM:
        actor->routine.b.r2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZMB_ANIM_SPEED_NORMAL);
        if (actor->col_w >= ZMB_FALL_COL_SHRINK_MIN_U) {
            actor->col_w -= ZMB_FALL_COL_MORPH_STEP;
            actor->col_d -= ZMB_FALL_COL_MORPH_STEP;
            if (actor->col_rad_x >= ZMB_FALL_COL_RAD_MIN_U) {
                actor->col_rad_x -= ZMB_FALL_COL_MORPH_STEP;
                actor->col_rad_z -= ZMB_FALL_COL_MORPH_STEP;
            }
        }
        if (actor->anim_state.b.b2 == 0 || actor->timer_a != 0) {
            actor_pin_foot_ik_anchor(actor, 0, 1);
        }
        break;
    case ZOMBIE_KNOCKDOWN_DOWN_INIT:
        actor->routine.b.r2 = 3;
        actor->anim_state.sw = RE2_BE4((anim_ids[1][actor->sway_timer] << 24) + ZMB_ANIM_FLAGS_BLEND);
        {
            u32 r0 = actor_rand_u8();
            u32 r1 = actor_rand_u8();
            u32 r2 = actor_rand_u8();
            u16 v = down_wait_tbl[((s32)(r0 & BYTE_MASK) >> (r1 & 3)) & BIT_MASK_4];
            actor->col_rad_x = ZMB_CRAWL_COL_RAD;
            actor->col_rad_z = ZMB_CRAWL_COL_RAD;
            actor->col_ofs_y = -ZMB_CRAWL_COL_HEIGHT;
            actor->col_h = ZMB_CRAWL_COL_HEIGHT;
            actor->col_w = 0;
            actor->col_d = 0;
            actor->timer_b = v + (r2 & BIT_MASK_4);
            actor->invuln_timer &= BIT_MASK_7;
        }
        actor->vel_x = actor_rand_u8() & 3;
        if (actor->attr_flags & ZMB_ATTR_BURNING) {
            actor->vel_x = 0;
            actor->timer_b = down_wait_tbl[((s32)(actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 3)) & BIT_MASK_4] >> 1;
        }
    case ZOMBIE_KNOCKDOWN_DOWN_WAIT:
        if (actor->vel_x == 0) {
            actor->routine.b.r2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZMB_ANIM_SPEED_NORMAL);
        }
        actor->timer_b -= 1;
        if (actor->timer_b == -1) {
            actor->routine.b.r2 = 6;
        }
        break;
    case ZOMBIE_KNOCKDOWN_PAUSE_INIT:
        actor->timer_a = (actor_rand_u8() & BIT_MASK_4) + 3;
        actor->routine.b.r2 = 5;
    case ZOMBIE_KNOCKDOWN_PAUSE_WAIT:
        actor->timer_a -= 1;
        if (actor->timer_a == -1) {
            actor->routine.b.r2 = 3;
        }
        actor->timer_b -= 1;
        if (actor->timer_b == -1) {
            actor->routine.b.r2 = 6;
        }
        break;
    case ZOMBIE_KNOCKDOWN_RISE_INIT:
        actor->anim_state.sw = RE2_BE4((anim_ids[2][actor->sway_timer] << 24) + ZMB_ANIM_FLAGS_BLEND);
        actor->routine.b.r2 = 7;
        actor->ai_flags |= ZMB_AI_FLAG_RISING;
        actor->stand_side = 1;
        if (actor->ai_flags & 4) {
            actor->stand_side = 0;
        }
        if (actor->sway_idx == 1) {
            Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
            fx_offset.vx = 0;
            fx_offset.vy = 0;
            fx_offset.vz = 0;
            esp_spawn_basic(ZMB_ESP_RISE_DUST, actor->rot_y.s, p[0].world_mtx, &fx_offset);
        }
        if (actor->voice_cooldown == 0 && !(actor_rand_u8() & 3)) {
            sndmgr_queue_actor_sfx(ZMB_SFX_MOAN_B, actor);
            actor->voice_cooldown = ZMB_VOICE_COOLDOWN;
        }
        actor->vel_x = ZMB_FALL_INIT_VEL;
        actor->ai_flags &= ~ZMB_AI_FLAG_DOWNED;
    case ZOMBIE_KNOCKDOWN_RISE_ANIM:
        if (actor->col_w < ZMB_STAND_COL_RAD_U) {
            actor->col_w += ZMB_FALL_COL_MORPH_STEP;
            actor->col_d += ZMB_FALL_COL_MORPH_STEP;
            if (actor->col_rad_x < ZMB_STAND_COL_RAD_U) {
                actor->col_rad_x += ZMB_FALL_COL_MORPH_STEP;
                actor->col_rad_z += ZMB_FALL_COL_MORPH_STEP;
            }
        }
        if (actor->col_ofs_y >= ZMB_RISE_COL_Y_MIN) {
            actor->col_ofs_y -= ZMB_FALL_COL_MORPH_STEP;
            actor->col_h += ZMB_FALL_COL_MORPH_STEP;
        }
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZMB_ANIM_SPEED_NORMAL) != 0) {
            actor->ai_flags &= ~ZMB_AI_FLAG_RISING;
            actor->routine.b.r2 = 8;
            actor->ai_flags &= ~2;
        }
        if (actor->anim_state.b.frame == ZMB_FRAME_RISE_TARGET_RESTORE) {
            actor->flags |= ZMB_BE_FLAG_TARGET_MASK_U;
        }
        break;
    case ZOMBIE_KNOCKDOWN_RECOVER_WALK:
        actor->routine.sw = RE2_RTN_MOVE_1;
        actor->col_w = ZMB_STAND_COL_RAD;
        actor->col_d = ZMB_STAND_COL_RAD;
        actor->col_rad_x = ZMB_STAND_COL_RAD;
        actor->col_rad_z = ZMB_STAND_COL_RAD;
        actor->col_ofs_y = -ZMB_STAND_COL_HEIGHT;
        actor->col_h = ZMB_STAND_COL_HEIGHT;
        actor->invuln_timer &= BIT_MASK_7;
        actor->flags |= ZMB_BE_FLAG_TARGET_MASK_U;
        actor->attr_flags &= ~ZMB_ATTR_PRONE;
        actor->ai_flags &= ~ZMB_AI_FLAG_PRONE_OR_RISING;
        break;
    }
}

void zombie_play_dead_check(void) {

}

enum ZombiePlayDeadStep {
    ZOMBIE_PLAY_DEAD_POSE_INIT = 0,
    ZOMBIE_PLAY_DEAD_LIE_WAIT  = 1,
    ZOMBIE_PLAY_DEAD_RISE_INIT = 2,
    ZOMBIE_PLAY_DEAD_RISE_ANIM = 3,
    ZOMBIE_PLAY_DEAD_WAKE_WALK = 4
};

void zombie_play_dead_update(ZombieMainActor *actor, s32 anim_hdr, s32 anim_data) {
    switch (actor->routine.b.r2) {
    case ZOMBIE_PLAY_DEAD_POSE_INIT:
        actor->anim_state.w = ZMB_ANIM_LYING_FACE_DOWN;
        if (actor->ai_flags & 4) {
            actor->anim_state.w = ZMB_ANIM_LYING_FACE_UP;
        }
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZMB_ANIM_SPEED_NORMAL);
        actor->routine.b.r2 = 1;
        actor->invuln_timer |= ZMB_INVULN_LOCK_BIT;
        actor->room_flags |= 1;
    case ZOMBIE_PLAY_DEAD_LIE_WAIT:
        if (!(actor->attr_flags & ZMB_ATTR_NO_TARGET)) {
            actor->routine.b.r2 = 2;
        }
        break;
    case ZOMBIE_PLAY_DEAD_RISE_INIT:
        actor->anim_state.w = RE2_BE_B1_SHIFT(actor_rand_u8() & BIT_MASK_4) + ZMB_ANIM_RISE_PRONE;
        if (actor->ai_flags & 4) {
            actor->anim_state.w = RE2_BE_B1_SHIFT(actor_rand_u8() & BIT_MASK_4) + ZMB_ANIM_RISE_SUPINE;
        }
        actor->routine.b.r2 = 3;
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? ZMB_SFX_FALL_A : ((actor_rand_u8() & 1) ? ZMB_SFX_MOAN_B : ZMB_SFX_MOAN_A), actor);
            actor->voice_cooldown = ZMB_VOICE_COOLDOWN;
        }
    case ZOMBIE_PLAY_DEAD_RISE_ANIM:
        actor->routine.b.r2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZMB_ANIM_SPEED_NORMAL);
        break;
    case ZOMBIE_PLAY_DEAD_WAKE_WALK:
        actor->routine.w = RE2_RTN_MOVE_1;
        actor->invuln_timer &= BIT_MASK_7;
        actor->flags |= ZMB_BE_FLAG_TARGET_MASK;
        actor->room_flags &= ZMB_ROOM_FLAG_PLAY_DEAD_CLR;
        break;
    }
}

void zombie_bite_release_check(void) {

}

enum ZombieBiteReleaseStep {
    ZOMBIE_BITE_RELEASE_INIT = 0,
    ZOMBIE_BITE_RELEASE_ANIM = 1,
    ZOMBIE_BITE_RELEASE_DONE = 2
};

void zombie_bite_release_update(ZombieMainActor *actor, s32 anim_hdr, s32 anim_data) {
    switch (actor->routine.b.r2) {
    case ZOMBIE_BITE_RELEASE_INIT:
        actor->anim_state.w = ZMB_ANIM_BITE_RELEASE;
        actor->routine.b.r2 = 1;
        actor_sync_grapple_origin((s32 *)g_player_actor, anim_hdr, anim_data, 0);
        sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? ZMB_SFX_MOAN_A : ZMB_SFX_MOAN_B, actor);
        actor->invuln_timer |= ZMB_INVULN_LOCK_BIT;
    case ZOMBIE_BITE_RELEASE_ANIM:
        actor_apply_grapple_offset(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), 0);
        actor->routine.b.r2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZMB_ANIM_SPEED_NORMAL);
        break;
    case ZOMBIE_BITE_RELEASE_DONE:
        actor->routine.w = ZMB_RTN_FEAST;
        actor->attr_flags |= ZMB_ATTR_NO_TARGET;
        break;
    }
}

void zombie_crawl_ambush_check(ZombieMainActor *actor) {
    u32 player_dist;

    player_dist = actor->dist_to_player;
    actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90);
    if (((s16)actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_45) == 0)
        && (player_dist < ZMB_DIST_CRAWL_AMBUSH_U)
        && !(((Re2GameState *)g_game_state)->player_invuln_flg & ZMB_INVULN_LOCK_BIT)
        && (actor->sight_flags & ZMB_SIGHT_FLAG_VISIBLE)
        && (actor->floor_idx == ((Re2GameState *)g_game_state)->player_floor_idx)) {
        actor->routine.sw = RE2_RTN_MOVE_1;
        ((Re2GameState *)g_game_state)->player_invuln_flg |= ZMB_INVULN_LOCK_BIT;
    }
}

void zombie_crawl_ambush_update(ZombieMainActor *actor) {
    if (actor->routine.b.r2 == 0) {
        actor->routine.b.r2 = 1U;
        actor->anim_state.w = ZMB_ANIM_LYING_FACE_DOWN;
    }
}

void zombie_feast_check(void) {

}
