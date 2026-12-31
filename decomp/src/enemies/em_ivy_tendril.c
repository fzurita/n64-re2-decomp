/* enemies/em_ivy_tendril.c (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Actor / game-state flags and masks */
#define IVY_GAME_PAUSE_MASK         0x20000000
#define IVY_STATUS_PARTNER_ACTIVE   0x10000000
#define IVY_ROOM_EVT_SHAFT_BURN     0x10
#define IVY_ROOM_EVT_DANGER_HIT     0x20
#define IVY_ROOM_FLAG_SHAFT_RESIST  0x14
#define IVY_INVULN_LOCK_BIT         0x80

/* Tendril be_flag, part flag, and type flag masks */
#define IVY_BE_FLAG_INIT            0x44A
#define IVY_BE_FLAG_BURN_SCALE      0x800
#define IVY_BE_FLAG_MASTER          0x80400
#define IVY_BE_FLAG_SHAFT           0x18010000
#define IVY_PART_FLAG_BURNT         0x10
#define IVY_PART_FLAG_ROOT_SKIN     0x4000
#define IVY_PART_FLAG_ACTIVE        0x8000
#define IVY_TYPE_FLAG_INIT          0x2000
#define IVY_TYPE_FLAG_NO_TARGET     0x4000
#define IVY_TYPE_FLAG_DESPAWN       0x4400
#define IVY_TYPE_SHAFT_INVINCIBLE   0x2021
#define IVY_SHAFT_TYPE_MIN          0x20U

/* Routine / sub-state / command encodings */
#define IVY_RTN_CORPSE_AMBUSH       RE2_BE4(0x02020000)
#define IVY_RTN_SHAFT_BURN_DIE      RE2_BE4(0x030A0000)
#define IVY_RTN_DESPAWN             RE2_BE4(0x07000000)
#define IVY_SUB_SHAFT_PACKED        0x90000
#define IVY_SUB_STATE_ATTACK_PACKED RE2_BE2(0x100)
#define IVY_SUB_STATE_DONE_PACKED   RE2_BE2(0x200)
#define IVY_CMD_PARENT_DIE_BIT      0x40
#define IVY_CMD_FORCE_BURN          0x45
#define IVY_CMD_TARGET_SINGLE_BIT   0x80

/* Animation commands, event flags, and speeds */
#define IVY_ANIM_FLAGS_NORMAL       0x700
#define IVY_ANIM_FLAGS_SLOW_BLEND   0xF00
#define IVY_ANIM_CMD_SWAY_A         RE2_BE4(0x01000700)
#define IVY_ANIM_CMD_SWAY_SLOW      RE2_BE4(0x01000F00)
#define IVY_ANIM_CMD_FLOOR_WRITHE   RE2_BE4(0x02000700)
#define IVY_ANIM_CMD_SETTLE_SLOW    RE2_BE4(0x03000F00)
#define IVY_ANIM_CMD_CORPSE_TWITCH  RE2_BE4(0x033C0700)
#define IVY_ANIM_CMD_LASH           RE2_BE4(0x04000700)
#define IVY_ANIM_CMD_FLINCH         RE2_BE4(0x05000700)
#define IVY_ANIM_EVT_REVERSE_PITCH  0x10000
#define IVY_ANIM_EVT_HITBOX         0x20000
#define IVY_ANIM_SPEED_HALF         0x100
#define IVY_ANIM_SPEED_NORMAL       0x200

/* Collision, combat, motion, and visual parameters */
#define IVY_BG_COL_RADIUS           0x400
#define IVY_COL_BOX_HALF_EXTENT     0x1F4
#define IVY_HIT_RADIUS_BONUS        0x4B0
#define IVY_SHADOW_SIZE_PACKED      0x320190
#define IVY_SHAFT_ATTACK_RANGE_U    0x7D0U
#define IVY_CORPSE_AMBUSH_RANGE_U   0x3E8U
#define IVY_DIST_VALUE_MASK         0x3FFFFFFF
#define IVY_HIT_XZ_RADIUS           0x2BC
#define IVY_LASH_PITCH_STEP         0x14
#define IVY_CURL_PITCH_BASE         0x100
#define IVY_CURL_PITCH_LIMIT        0x3FF
#define IVY_COLLAPSE_ANG_STEP       0x18
#define IVY_COLLAPSE_PITCH_BASE     0xF
#define IVY_DROP_GRAVITY            40
#define IVY_ATTACK_COOLDOWN_BASE    0x1E
#define IVY_CORPSE_LASH_COOLDOWN    0x3C
#define IVY_ANGLE_90_U              0x400U
#define IVY_RISE_PITCH_STEP         0x20
#define IVY_BURN_SCALE_STEP         0x20
#define IVY_BURN_SCALE_MIN          0xA00
#define IVY_BURN_ESP_SCALE_THRESH   0x801
#define IVY_BURN_ESP_INTERVAL       0xC
#define IVY_BURN_PART_TIMER         0x1E
#define IVY_BURN_PART_SCALE         0x14
#define IVY_TINT_RGB_CHARRED        0x3F2F5F
#define IVY_TINT_RGB_DISSOLVED      0x104010
#define IVY_TINT_GREEN_MASK         0xFF00
#define IVY_TINT_GREEN_STEP         0x100
#define IVY_TINT_BLUE_MASK          0xFF0000
#define IVY_TINT_BLUE_DEC           0xFFFF0000
#define IVY_HIT_RUMBLE_POWER        0xC8

typedef enum IvyCurlBackStep {
    IVY_CURL_INIT        = 0,
    IVY_CURL_RETRACT     = 1,
    IVY_CURL_WAIT_PARENT = 2,
    IVY_CURL_UNFURL      = 3,
    IVY_CURL_DONE        = 4
} IvyCurlBackStep;

typedef enum IvyCollapseStep {
    IVY_COLLAPSE_INIT        = 0,
    IVY_COLLAPSE_SWING_OUT   = 1,
    IVY_COLLAPSE_DROP_TIP    = 2,
    IVY_COLLAPSE_SETTLE_ANIM = 3,
    IVY_COLLAPSE_END_CHECK   = 4,
    IVY_COLLAPSE_IDLE        = 5
} IvyCollapseStep;

typedef enum IvyDropStep {
    IVY_DROP_INIT = 0,
    IVY_DROP_FALL = 1
} IvyDropStep;

typedef enum IvyCorpseWaitStep {
    IVY_CORPSE_WAIT_INIT      = 0,
    IVY_CORPSE_WAIT_COUNTDOWN = 1,
    IVY_CORPSE_WAIT_TWITCH    = 2
} IvyCorpseWaitStep;

typedef enum IvyCorpseLashStep {
    IVY_CORPSE_LASH_INIT    = 0,
    IVY_CORPSE_LASH_SWING   = 1,
    IVY_CORPSE_LASH_RETURN  = 2,
    IVY_CORPSE_LASH_RECOVER = 3
} IvyCorpseLashStep;

typedef enum IvyRiseStep {
    IVY_RISE_INIT    = 0,
    IVY_RISE_UNPITCH = 1
} IvyRiseStep;

typedef enum IvyBurnStep {
    IVY_BURN_INIT   = 0,
    IVY_BURN_SHRINK = 1,
    IVY_BURN_DONE   = 2
} IvyBurnStep;

typedef enum IvyHitResult {
    IVY_HIT_RES_NORMAL = 0,
    IVY_HIT_RES_DANGER = 1,
    IVY_HIT_RES_FATAL  = 2
} IvyHitResult;

typedef union {
    s32 full;
    struct {
        RE2_BE_PAIR(s16 hi, s16 lo);
    } half;
} IvySplit32;
typedef struct {
    u8 target_partner;
    u8 has_partner;
    s8 bloom_state;
    u8 bloom_aux;
    u8 petal_active;
    s8 whip_hit_window;
    u16 petal_angle;
    u8 whip_cd;
    u8 grab_cd;
    u8 spit_cd;
    u8 lash_cd;
    u8 ctrl_unused_c;
    u8 command_id;
    u8 ctrl_unused_e;
    u8 command_mask;
    u8 ctrl_aux[0x10];
    u16 fade_trigger;
} IvyParentCtrl;
typedef struct {
    u8 tendril_idx;
    u8 side_mask;
    u16 attach_off_x;
    u16 attach_off_y;
    u16 attach_off_z;
    Re2I16 yaw_offset;
    Re2I8 attack_cooldown;
    u8 ambush_flag;
    Re2I16 base_yaw_offset;
    Re2I16 pitch_offset;
    s8 state_flag_0;
    Re2I8 hit_landed;
    Re2I8 fade_active;
    Re2I8 is_downed;
    Re2I8 is_shaft_tendril;
    u8 saved_sub_state;
    u8 saved_step;
    Re2I8 lash_charges;
    Re2I8 is_dissolved;
} IvyTendrilSub;
typedef void (*IvyRenderCbFn)(void *);
typedef struct IvyTendrilActor IvyTendrilActor;
struct IvyTendrilActor {
    Re2Word32 flags; /* 0x0 */
    Re2RoutineState state; /* 0x4 */
    u8 pad_08[0x20];
    IvySplit32 pos_x; /* 0x28 */
    s32 pos_y; /* 0x2c */
    IvySplit32 pos_z; /* 0x30 */
    u8 pad_34[0x30];
    Re2I16 rot_x; /* 0x64 */
    Re2I16 rot_y; /* 0x66 */
    Re2I16 rot_z; /* 0x68 */
    u8 pad_6a[0xC2];
    s16 col_off_x; /* 0x12c */
    s16 col_off_z; /* 0x12e */
    s16 col_radius_x; /* 0x130 */
    s16 col_radius_z; /* 0x132 */
    s16 col_y_off; /* 0x134 */
    s16 col_height_a; /* 0x136 */
    s16 col_height_b; /* 0x138 */
    s16 col_half_height; /* 0x13a */
    u8 pad_13c[0x66];
    u8 floor_id; /* 0x1a2 */
    u8 pad_1a3;
    s32 anim_data_ptr; /* 0x1a4 */
    u8 pad_1a8[2];
    union {
        u16 flags;
        struct {
            RE2_BE_PAIR(u8 hi, u8 lo);
        } bytes;
    } type_info; /* 0x1aa */
    u8 pad_1ac[0x36];
    s16 vel_y; /* 0x1e2 */
    u8 pad_1e4[4];
    Re2RoutineState anim_cmd; /* 0x1e8 */
    u8 pad_1ec[6];
    s16 hp; /* 0x1f2 */
    Re2I16 timer_a; /* 0x1f4 */
    Re2I16 aim_yaw; /* 0x1f6 */
    u8 pad_1f8[0x0E];
    Re2I8 downed_flag; /* 0x206 */
    s8 anim_done_flag; /* 0x207 */
    u8 shadow_work[0x0A]; /* 0x208 */
    s16 burn_scale; /* 0x212 */
    RE2_PTR_CELL(s32) anim_event_ptr; /* 0x214 */
    s32 anim_work_ptr; /* 0x218 */
    u8 pad_21c[0x18];
    RE2_PTR_CELL(Re2PartsWork) parts; /* 0x234 */
    u8 pad_238[0x18];
    RE2_PTR_CELL(IvyTendrilActor) parent_actor; /* 0x250 */
    u8 pad_254[8];
    s8 part_count_flag; /* 0x25c */
    s8 shadow_flag; /* 0x25d */
    s16 floor_y; /* 0x25e */
    u8 pad_260[4];
    s16 hit_param_0; /* 0x264 */
    u8 pad_266[2];
    s16 hit_param_1; /* 0x268 */
    u8 pad_26a[2];
    s16 hit_dir_flags; /* 0x26c */
    u8 pad_26e;
    u8 invuln_timer; /* 0x26f */
    s16 trigger_flag; /* 0x270 */
    u8 pad_272[0x12];
    s32 target_mask; /* 0x284 */
    u8 pad_288[2];
    s16 hit_radius_bonus; /* 0x28a */
    u32 dist_to_player; /* 0x28c */
    s32 dist_to_partner; /* 0x290 */
    u8 pad_294[0x10];
    RE2_FPTR_CELL(IvyRenderCbFn) render_cb; /* 0x2a4 */
    u8 pad_2a8[0x0C];
    union {
        IvyTendrilSub sub;
        IvyParentCtrl ctrl;
    } ext; /* 0x2b4 */
};
typedef struct {
    u8 esp_id;
    u8 esp_type;
    u16 reserved;
    u16 esp_param;
} IvyEspDef;

typedef void (*k_ivy_tendril_main_state_tbl_PcFn)(IvyTendrilActor *, s32, s32);
extern RE2_FPTR_CELL(k_ivy_tendril_main_state_tbl_PcFn) k_ivy_tendril_main_state_tbl[];
extern s32 g_ivy_tendril_shaft_resist_cnt;
typedef s32 (*IvyTendrilStateFn)(void *, s32, s32);

extern RE2_FPTR_CELL(IvyTendrilStateFn) k_ivy_tendril_move_state_tbl[];
typedef void (*k_ivy_tendril_lash_state_tbl_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_ivy_tendril_lash_state_tbl_PcFn) k_ivy_tendril_lash_state_tbl[];
extern RE2_FPTR_CELL(IvyTendrilStateFn) k_ivy_tendril_parent_die_tbl[];
typedef void (*k_ivy_tendril_corpse_ambush_tbl_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_ivy_tendril_corpse_ambush_tbl_PcFn) k_ivy_tendril_corpse_ambush_tbl[];
extern RE2_FPTR_CELL(IvyTendrilStateFn) k_ivy_tendril_shaft_dmg_tbl[];
extern u8 g_game_state[];
extern u8 g_player_actor[];
extern u32 actor_rand_u8(void);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, s32);
extern s32 g_room_flags;
extern IvyEspDef k_ivy_tendril_esp_def_tbl[];
extern s32 g_ivy_tendril_skin_joint_0;
extern s32 g_ivy_tendril_skin_joint_1;

extern void col_resolve_actor_all(IvyTendrilActor *);
extern void col_check_actor_bg(IvyTendrilActor *, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_trigger_anim_sfx(void *);
extern s32 actor_atan2_xz(s16, s16, s16, s16);
extern void bitflag_set(void *, u32);
extern void actor_set_defeated_flag(void *);
extern void sndmgr_queue_actor_sfx(u8, void *);
extern void gte_rot_matrix_yxz(Re2SVec *, Re2Matrix *);
extern void gte_apply_matrix_sv_asm(Re2Matrix *, Re2SVec *, Re2SVec *);
extern s32 actor_within_xz_dist(void *, void *, s32);
extern s32 actor_same_facing_hemi(void *, void *);
extern s32 pl_apply_damage(s32, s32);
extern s32 partner_ai_apply_damage(void *, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern s32 esp_spawn_basic(s32, s32, void *, Re2SVec *);
extern void *skin_alloc_joint_blend_bufs(void *, void *, void *, void *);
extern void skin_blend_joint_vertices(void *, void *, void *);
extern void skin_submit_root_part_dl(void *);
void ivy_tendril_master_noop(void);
void ivy_tendril_move_dispatch(IvyTendrilActor *actor, s32 anim_data, s32 anim_work);
void ivy_tendril_return_to_idle(IvyTendrilActor *actor);
void ivy_tendril_shaft_idle(IvyTendrilActor *actor, s32 anim_data, s32 anim_work);
void ivy_tendril_shaft_attack(IvyTendrilActor *actor, s32 anim_data, s32 anim_work);
void ivy_tendril_attach_to_parent(IvyTendrilActor *work, s32 add_part_rot);
s32 ivy_tendril_check_attack_hit(IvyTendrilActor *actor, s16 damage);
s32 ivy_tendril_apply_hit_stagger(Re2Actor *target, s32 hit_dir);
void ivy_tendril_apply_kill(Re2Actor *target);
void ivy_tendril_set_command(IvyTendrilActor *actor, s32 cmd, void *parent_ctrl);
void ivy_tendril_fade_part_tint(IvyTendrilActor *actor);
void ivy_tendril_spawn_esp(Re2Actor *actor, u8 part_idx, u8 esp_idx);
s32 ivy_tendril_register_mesh(IvyTendrilActor *actor, s32 heap_cursor);
void ivy_tendril_draw_mesh(IvyTendrilActor *actor);

void ivy_tendril_update(IvyTendrilActor *work) {

    if (!(((Re2GameState *)g_game_state)->scenario_flags & IVY_GAME_PAUSE_MASK)) {
        if (work->invuln_timer & BIT_MASK_7) {
            work->invuln_timer--;
        }
        if (work->ext.sub.attack_cooldown.u != 0) {
            work->ext.sub.attack_cooldown.u--;
        }
        RE2_FPTR_GET(k_ivy_tendril_main_state_tbl[work->state.bytes.routine_0], k_ivy_tendril_main_state_tbl_PcFn)(work, work->anim_data_ptr, work->anim_work_ptr);
        if (work->ext.sub.is_shaft_tendril.u == 0) {
            IvyParentCtrl *p = &RE2_PTR_GET(work->parent_actor, IvyTendrilActor)->ext.ctrl;
            if (work->ext.sub.fade_active.u != 0 && p->fade_trigger != 0) {
                ivy_tendril_fade_part_tint(work);
            }
        }
        col_resolve_actor_all(work);
        col_check_actor_bg(work, IVY_BG_COL_RADIUS);
    }
}

void ivy_tendril_render_cb(void *actor) {
    ivy_tendril_draw_mesh((IvyTendrilActor *)actor);
}

void ivy_tendril_init(IvyTendrilActor *work) {


    u32 i;
    Re2PartsWork *p;

    work->state.s_word = RE2_RTN_MOVE_0;
    work->hp = -1;
    work->part_count_flag = 1;
    work->shadow_flag = 0;
    work->hit_dir_flags = 0;
    work->hit_param_1 = 0;
    work->hit_param_0 = 0;
    work->ext.sub.attack_cooldown.s = 0;
    work->ext.sub.pitch_offset.s = 0;
    work->ext.sub.state_flag_0 = 0;
    work->ext.sub.hit_landed.s = 0;
    work->ext.sub.fade_active.s = 0;
    work->ext.sub.is_downed.s = 0;
    work->flags.u |= IVY_BE_FLAG_INIT;
    for (i = 1; i < 3; i++) {
        p = &RE2_PTR_GET(work->parts, Re2PartsWork)[i];
        p->flags |= IVY_PART_FLAG_ACTIVE;
    }
    work->target_mask = 1;
    work->col_y_off = -IVY_COL_BOX_HALF_EXTENT;
    work->col_height_a = IVY_COL_BOX_HALF_EXTENT;
    work->col_height_b = IVY_COL_BOX_HALF_EXTENT;
    work->col_half_height = IVY_COL_BOX_HALF_EXTENT;
    work->col_off_x = IVY_COL_BOX_HALF_EXTENT;
    work->col_off_z = IVY_COL_BOX_HALF_EXTENT;
    work->col_radius_x = 0;
    work->col_radius_z = 0;
    work->hit_radius_bonus = IVY_HIT_RADIUS_BONUS;
    work->anim_cmd.s_word = RE2_BE4(((actor_rand_u8() & BIT_MASK_4) << 16) + IVY_ANIM_FLAGS_NORMAL);
    work->type_info.flags |= IVY_TYPE_FLAG_INIT;
    if ((work->type_info.flags & BYTE_MASK) == 0) {
        shadow_alloc_slot(work->shadow_work, 0, IVY_SHADOW_SIZE_PACKED, 0, &p->world_x.w);
        ((Re2GameState *)g_game_state)->morph_pool_ptr = ivy_tendril_register_mesh(work, ((Re2GameState *)g_game_state)->morph_pool_ptr);
        g_ivy_tendril_shaft_resist_cnt = 0;
        work->flags.u |= IVY_BE_FLAG_MASTER;
        work->type_info.flags |= IVY_TYPE_FLAG_NO_TARGET;
        return;
    }
    p = RE2_PTR_GET(work->parts, Re2PartsWork);
    p->flags |= IVY_PART_FLAG_ROOT_SKIN;
    RE2_FPTR_SET(work->render_cb, IvyRenderCbFn, ivy_tendril_render_cb);
    work->ext.sub.is_shaft_tendril.s = 0;
    work->ext.sub.is_dissolved.s = 0;
    if ((work->type_info.flags & BYTE_MASK) < IVY_SHAFT_TYPE_MIN) {
        work->type_info.flags |= IVY_TYPE_FLAG_NO_TARGET;
        work->ext.sub.base_yaw_offset.s = work->rot_y.s = (actor_rand_u8() & BYTE_MASK) * 2;
        ivy_tendril_attach_to_parent(work, 0);
        return;
    }
    work->rot_x.s = ANGLE_90;
    work->state.bytes.routine_1 = 9;
    work->ext.sub.is_shaft_tendril.s = 1;
    work->flags.u |= IVY_BE_FLAG_SHAFT;
    shadow_alloc_slot(work->shadow_work, 0, IVY_SHADOW_SIZE_PACKED, 0, &p->world_x.w);
    if (work->type_info.flags == IVY_TYPE_SHAFT_INVINCIBLE) {
        work->hp = -1;
    } else {
        work->hp = 1;
        work->rot_y.s = ANGLE_180;
    }
}

void ivy_tendril_move(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {
    if (actor->type_info.bytes.lo == 0) {
        ivy_tendril_master_noop();
        return;
    }
    ivy_tendril_move_dispatch(actor, anim_data, anim_work);
}

void ivy_tendril_master_noop(void) {

}

void ivy_tendril_move_dispatch(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {
    s32 cmd_state;
    u8 cmd_id;
    IvyParentCtrl *parent_ctrl;

    RE2_FPTR_GET(k_ivy_tendril_move_state_tbl[actor->state.bytes.routine_1], IvyTendrilStateFn)(actor, anim_data, anim_work);
    if ((actor->ext.sub.is_shaft_tendril.u == 0) && (parent_ctrl = &RE2_PTR_GET(actor->parent_actor, IvyTendrilActor)->ext.ctrl, cmd_id = parent_ctrl->command_id, (cmd_id != 0)) && (cmd_state = ((cmd_id & BIT_MASK_7) - 1) & BYTE_MASK, (actor->state.bytes.routine_1 != cmd_state))) {
        if (cmd_id & IVY_CMD_TARGET_SINGLE_BIT) {
            if (parent_ctrl->command_mask != actor->ext.sub.tendril_idx) {
                return;
            }
            goto apply_command;
        }
        if (actor->ext.sub.side_mask & parent_ctrl->command_mask) {
apply_command:
            ivy_tendril_set_command(actor, cmd_state, parent_ctrl);
        }
    }
}

void ivy_tendril_idle_sway(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->state.bytes.routine_2 == 0) {
        actor->state.bytes.routine_2 = 1;
        actor->ext.sub.pitch_offset.s = 0;
        actor->ext.sub.yaw_offset.u = actor->ext.sub.base_yaw_offset.u;
        actor->anim_cmd.s_word = RE2_BE4((actor->state.bytes.routine_1 << 24) + ((actor->ext.sub.tendril_idx << (actor->state.bytes.routine_1 + 2)) << 16) + IVY_ANIM_FLAGS_NORMAL);
    }
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
    ivy_tendril_attach_to_parent(actor, 0);
}

void ivy_tendril_lash_attack(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    Re2Actor *p;
    RE2_FPTR_GET(k_ivy_tendril_lash_state_tbl[actor->state.bytes.routine_2], k_ivy_tendril_lash_state_tbl_PcFn)(actor, anim_data, anim_work);
    if (RE2_PTR_GET(actor->parent_actor, IvyTendrilActor)->ext.ctrl.target_partner != 0) {
        p = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor);
    } else {
        p = (Re2Actor *)g_player_actor;
    }
    if (p->invuln_timer & IVY_INVULN_LOCK_BIT) {
        actor->ext.sub.hit_landed.s = 1;
    }
    ivy_tendril_attach_to_parent(actor, 0);
}

void ivy_tendril_lash_delay(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    s32 r;
    actor->state.bytes.routine_2 = (u8) (actor->state.bytes.routine_2 + 1);
    r = (actor_rand_u8() & 3) + 1;
    actor->timer_a.s = (s16) ((actor->ext.sub.tendril_idx * 2) + r);
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
}

void ivy_tendril_lash_aim(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    Re2Actor *target;
    u16 timer;
    u16 parent_rot_y;
    IvyTendrilActor *parent;

    timer = actor->timer_a.u - 1;
    actor->timer_a.u = timer;
    if ((timer << 16) == 0) {
        actor->anim_cmd.s_word = IVY_ANIM_CMD_LASH;
        parent = RE2_PTR_GET(actor->parent_actor, IvyTendrilActor);
        actor->ext.sub.hit_landed.s = 0;
        actor->state.bytes.routine_2 += 1;
        if (parent->ext.ctrl.target_partner != 0) {
            target = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor);
        } else {
            target = (Re2Actor *)g_player_actor;
        }
        parent_rot_y = parent->rot_y.u;
        actor->aim_yaw.u = parent_rot_y;
        if (actor->ext.sub.side_mask == 3) {
            s32 r = actor_rand_u8() & 1;
            s32 cur = actor->aim_yaw.u + ANGLE_90;
            actor->aim_yaw.u = cur + (r << 11);
        } else {
            s32 ang = (s16) parent_rot_y;
            if (actor->ext.sub.side_mask & 2) {
                actor->aim_yaw.s = ang + ANGLE_90;
            } else {
                actor->aim_yaw.s = ang - ANGLE_90;
            }
        }
        actor->aim_yaw.u += actor_calc_turn_step_xz(actor, target->pos_x.w, target->pos_z.w, ANGLE_22_5);
    }
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
}

void ivy_tendril_lash_swing(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    s32 anim_evt;
    s32 anim_done;

    actor->ext.sub.yaw_offset.s = (s16) (actor->aim_yaw.u - RE2_PTR_GET(actor->parent_actor, IvyTendrilActor)->rot_y.u);
    anim_done = skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
    actor_trigger_anim_sfx(actor);
    anim_evt = *RE2_PTR_GET(actor->anim_event_ptr, s32);
    if ((anim_evt & IVY_ANIM_EVT_HITBOX) && (actor->ext.sub.hit_landed.u == 0)) {
        actor->ext.sub.hit_landed.u = ivy_tendril_check_attack_hit(actor, 5);
    }
    if (!(anim_evt & IVY_ANIM_EVT_REVERSE_PITCH)) {
        actor->ext.sub.pitch_offset.s = actor->ext.sub.pitch_offset.s + ((actor->ext.sub.side_mask & 1) ? -IVY_LASH_PITCH_STEP : IVY_LASH_PITCH_STEP);
    } else {
        actor->ext.sub.pitch_offset.s = actor->ext.sub.pitch_offset.s + ((actor->ext.sub.side_mask & 1) ? IVY_LASH_PITCH_STEP : -IVY_LASH_PITCH_STEP);
    }
    if (anim_done != 0) {
        ivy_tendril_return_to_idle(actor);
    }
}

void ivy_tendril_return_to_idle(IvyTendrilActor *actor) {
    if (actor->state.bytes.routine_0 == RE2_ROUTINE_MOVE) {
        actor->state.sbytes.routine_1 = 2;
        actor->state.s16s.lo = 0;
        actor->ext.sub.ambush_flag = (u8) (actor->ext.sub.ambush_flag & BIT_MASK_7);
    }
}

void ivy_tendril_stub_noop(void) {

}

void ivy_tendril_curl_back(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    Re2Actor *v0;
    s32 s0;
    IvyTendrilActor *s2;
    IvyParentCtrl *s3;

    s2 = RE2_PTR_GET(actor->parent_actor, IvyTendrilActor);
    s3 = &s2->ext.ctrl;
    switch (actor->state.bytes.routine_2) {
    case IVY_CURL_DONE:
        break;
    case IVY_CURL_INIT:
        actor->state.bytes.routine_2 = 1;
        s0 = actor_rand_u8();
        actor->anim_cmd.s_word = RE2_BE4((((s0 & 1) + 5) << 24) + ((actor_rand_u8() & 7) << 16) + IVY_ANIM_FLAGS_NORMAL);
        if (s3->target_partner != 0) {
            v0 = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor);
        } else {
            v0 = (Re2Actor *)g_player_actor;
        }
        actor->timer_a.s = actor_atan2_xz(
            actor->pos_x.half.lo,
            actor->pos_z.half.lo,
            v0->pos_x.s.lo,
            v0->pos_z.s.lo);
    case IVY_CURL_RETRACT:
        actor->ext.sub.yaw_offset.s = actor->timer_a.u - s2->rot_y.u;
        actor->ext.sub.pitch_offset.s -= (actor_rand_u8() & BIT_MASK_5) | IVY_CURL_PITCH_BASE;
        if (actor->ext.sub.pitch_offset.s < -IVY_CURL_PITCH_LIMIT) {
            actor->state.bytes.routine_2 = 2;
        }
        break;
    case IVY_CURL_WAIT_PARENT:
        if (s3->command_mask != 0) {
            actor->state.bytes.routine_2 = 3;
            actor->anim_cmd.s_word = (RE2_BE4((actor->ext.sub.tendril_idx << 19)) + IVY_ANIM_CMD_SWAY_A);
        }
        break;
    case IVY_CURL_UNFURL:
        actor->ext.sub.yaw_offset.s = actor->timer_a.u - s2->rot_y.u;
        actor->ext.sub.pitch_offset.s += (actor_rand_u8() & BIT_MASK_5) | IVY_CURL_PITCH_BASE;
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
        if (actor->ext.sub.pitch_offset.s >= 0) {
            actor->state.bytes.routine_2 = 4;
        }
        break;
    }
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
    ivy_tendril_attach_to_parent(actor, 0);
}

void ivy_tendril_flinch(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->state.bytes.routine_2 == 0) {
        actor->state.bytes.routine_2 = 1U;
        actor->anim_cmd.s_word = (s32)(RE2_BE4(((actor_rand_u8() & 7) << 16)) + IVY_ANIM_CMD_FLINCH);
        actor->ext.sub.pitch_offset.s = 0;
        actor->ext.sub.yaw_offset.u = actor->ext.sub.base_yaw_offset.u;
    }
    if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL) != 0) {
        actor->state.sbytes.routine_1 = 2;
        actor->state.s16s.lo = 0;
    }
    ivy_tendril_attach_to_parent(actor, 0);
}

void ivy_tendril_begin_fade(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    actor->ext.sub.fade_active.s = 1;
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
    actor->ext.sub.ambush_flag &= BIT_MASK_7;
    if (actor->ext.sub.is_downed.u == 0) {
        actor->state.sbytes.routine_1 = 2;
    } else {
        actor->state.sbytes.routine_1 = 8;
    }
    actor->state.s16s.lo = 0;
}

void ivy_tendril_extend_upright(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    IvyTendrilSub *ctrl = &actor->ext.sub;

    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
    ctrl->pitch_offset.s = ANGLE_90;
    ivy_tendril_attach_to_parent(actor, 0);
}

void ivy_tendril_downed(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    u8 ambush_flag;

    if (actor->state.bytes.routine_2 == 0) {
        actor->state.bytes.routine_2 = 1U;
        actor->ext.sub.is_downed.s = 1;
        actor->ext.sub.pitch_offset.s = ANGLE_90;
        actor->anim_cmd.s_word = (s32)RE2_BE4((actor_rand_u8() & 7) << 16);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
        ambush_flag = actor->ext.sub.ambush_flag;
        if ((ambush_flag == 1) && (actor->ext.sub.fade_active.u == 0)) {
            actor->state.s_word = IVY_RTN_CORPSE_AMBUSH;
            actor->ext.sub.attack_cooldown.s = 0;
            actor->downed_flag.u = ambush_flag;
        }
    }
    ivy_tendril_attach_to_parent(actor, 0);
}

void ivy_tendril_shaft_update(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->state.bytes.routine_2 == 0) {
        ivy_tendril_shaft_idle(actor, anim_data, anim_work);
    } else {
        ivy_tendril_shaft_attack(actor, anim_data, anim_work);
    }
    actor->ext.sub.saved_sub_state = actor->state.bytes.routine_2;
    actor->ext.sub.saved_step = actor->state.bytes.routine_3;
    if ((actor->trigger_flag == 1) || (((Re2GameState *)g_game_state)->ivy_global_flg & IVY_ROOM_EVT_SHAFT_BURN)) {
        actor->hp = -1;
        actor->state.s_word = IVY_RTN_SHAFT_BURN_DIE;
    }
}

void ivy_tendril_shaft_idle(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    s32 rand_val;

    if (actor->state.bytes.routine_3 == 0) {
        actor->state.bytes.routine_3 = 1U;
        rand_val = actor_rand_u8();
        actor->anim_cmd.s_word = (s32)RE2_BE4((((rand_val & 1) + 1) << 24) + ((actor_rand_u8() & BIT_MASK_4) << 16) + IVY_ANIM_FLAGS_NORMAL);
    }
    if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL) != 0) {
        actor->anim_cmd.s_word = (s32)RE2_BE4((((actor_rand_u8() & 1) + 1) << 24) + IVY_ANIM_FLAGS_NORMAL);
    }
    if ((actor->type_info.flags != IVY_TYPE_SHAFT_INVINCIBLE) && (actor->ext.sub.attack_cooldown.u == 0) && (actor->dist_to_player < IVY_SHAFT_ATTACK_RANGE_U)) {
        actor->state.s16s.lo = IVY_SUB_STATE_ATTACK_PACKED;
    }
}

void ivy_tendril_shaft_attack(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->state.bytes.routine_3 == 0) {
        actor->state.bytes.routine_3 = 1U;
        actor->anim_cmd.s_word = IVY_ANIM_CMD_LASH;
        actor->rot_y.s = ANGLE_90;
        actor->ext.sub.hit_landed.u = 0U;
    }
    if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL) != 0) {
        actor->state.s16s.lo = 0;
        actor->ext.sub.attack_cooldown.s = (s8) ((actor_rand_u8() & BIT_MASK_4) + IVY_ATTACK_COOLDOWN_BASE);
        actor->rot_y.s = ANGLE_180;
    }
    actor_trigger_anim_sfx(actor);
    if ((*RE2_PTR_GET(actor->anim_event_ptr, s32) & IVY_ANIM_EVT_HITBOX) && (actor->ext.sub.hit_landed.u == 0)) {
        actor->ext.sub.hit_landed.u = ivy_tendril_check_attack_hit(actor, 1);
    }
}

void ivy_tendril_parent_die(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {
    RE2_FPTR_GET(k_ivy_tendril_parent_die_tbl[actor->state.bytes.routine_1], IvyTendrilStateFn)(actor, anim_data, anim_work);
}

void ivy_tendril_collapse(IvyTendrilActor *work, s32 anim_data, s32 anim_work) {

    s32 v;

    switch (work->state.bytes.routine_2) {
    case IVY_COLLAPSE_INIT:
        work->state.bytes.routine_2 = 1;
        work->timer_a.s = (actor_rand_u8() & 1) ? IVY_COLLAPSE_ANG_STEP : -IVY_COLLAPSE_ANG_STEP;
        work->ext.sub.yaw_offset.s = work->ext.sub.base_yaw_offset.s;
        work->anim_cmd.s_word = (RE2_BE4((work->ext.sub.tendril_idx << 19)) + IVY_ANIM_CMD_SWAY_SLOW);
    case IVY_COLLAPSE_SWING_OUT:
        work->ext.sub.pitch_offset.s += work->timer_a.s;
        v = work->ext.sub.pitch_offset.s;
        work->ext.sub.yaw_offset.s += IVY_COLLAPSE_ANG_STEP;
        if (v < 0) {
            v = -v;
        }
        if (v >= ANGLE_90) {
            work->state.bytes.routine_2 = 2;
            work->timer_a.s = (work->timer_a.s > 0) ? 8 : -8;
        }
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_HALF);
        break;
    case IVY_COLLAPSE_DROP_TIP:
        work->ext.sub.yaw_offset.s -= 8;
        work->ext.sub.pitch_offset.s -= work->timer_a.s;
        if (RE2_PTR_GET(work->parts, Re2PartsWork)[2].world_y.w >= RE2_PTR_GET(work->parent_actor, IvyTendrilActor)->floor_y) {
            work->state.bytes.routine_2 = 3;
            work->timer_a.s = (actor_rand_u8() & 7) + IVY_COLLAPSE_PITCH_BASE;
        }
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_HALF);
        break;
    case IVY_COLLAPSE_SETTLE_ANIM:
        if (skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_HALF) != 0) {
            work->state.bytes.routine_2 = 4;
            work->anim_cmd.s_word = (RE2_BE4((work->ext.sub.tendril_idx << 16)) + IVY_ANIM_CMD_SETTLE_SLOW);
        }
        break;
    case IVY_COLLAPSE_END_CHECK:
        if (skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_HALF) != 0) {
            if (work->ext.sub.ambush_flag == 1 && work->ext.sub.fade_active.u == 0) {
                work->state.bytes.routine_1 = 2;
                work->state.u16s.lo = 0;
                work->ext.sub.attack_cooldown.s = 0;
                work->ext.sub.lash_charges.s = 2;
            } else {
                work->state.bytes.routine_2 = 5;
            }
        }
        break;
    case IVY_COLLAPSE_IDLE:
        break;
    }
    ivy_tendril_attach_to_parent(work, 0);
}

void ivy_tendril_drop_to_floor(IvyTendrilActor *work, s32 anim_data, s32 anim_work) {

    switch (work->state.bytes.routine_2) {
    case IVY_DROP_INIT:
        work->state.bytes.routine_2 = 1;
        work->ext.sub.yaw_offset.s = work->ext.sub.base_yaw_offset.u + ANGLE_90;
        work->ext.sub.pitch_offset.s = (actor_rand_u8() & 1) ? ANGLE_90 : -ANGLE_90;
        work->vel_y = IVY_DROP_GRAVITY;
        work->anim_cmd.s_word = (RE2_BE4(((actor_rand_u8() & 7) << 16)) + IVY_ANIM_CMD_FLINCH);
        ivy_tendril_spawn_esp((Re2Actor *)work, 0, 1);
    case IVY_DROP_FALL:
        work->pos_y += work->vel_y;
        work->vel_y += IVY_DROP_GRAVITY;
        if (work->pos_y >= work->floor_y) {
            work->state.bytes.routine_2 = 2;
            work->pos_y = work->floor_y;
            work->anim_cmd.s_word = (RE2_BE4(((actor_rand_u8() & BIT_MASK_5) << 16)) + IVY_ANIM_CMD_FLOOR_WRITHE);
        }
        break;
    }
    skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
}

void ivy_tendril_corpse_ambush(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {
    u8 cmd_id;
    IvyParentCtrl *parent_ctrl = &RE2_PTR_GET(actor->parent_actor, IvyTendrilActor)->ext.ctrl;
    if (actor->state.bytes.routine_2 < 2U) {
        RE2_FPTR_GET(k_ivy_tendril_corpse_ambush_tbl[actor->state.bytes.routine_2], k_ivy_tendril_corpse_ambush_tbl_PcFn)(actor, anim_data, anim_work);
    }
    if (actor->ext.sub.is_downed.u != 0) {
        cmd_id = parent_ctrl->command_id;
        if (cmd_id == 7) {
            ivy_tendril_begin_fade(actor, anim_data, anim_work);
            actor->state.sbytes.routine_0 = RE2_ROUTINE_MOVE;
            return;
        }
        if (cmd_id == IVY_CMD_FORCE_BURN) {
            ivy_tendril_begin_fade(actor, anim_data, anim_work);
            actor->state.sbytes.routine_1 = 4;
            actor->state.u16s.lo = 0;
        }
    }
    ivy_tendril_attach_to_parent(actor, 0);
}

void ivy_tendril_corpse_wait(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    u16 timer;
    IvyParentCtrl *parent_ctrl;
    u8 step;

    step = actor->state.bytes.routine_3;
    parent_ctrl = &RE2_PTR_GET(actor->parent_actor, IvyTendrilActor)->ext.ctrl;
    switch (step) {
    case IVY_CORPSE_WAIT_INIT:
        actor->state.bytes.routine_3 = 1U;
        actor->timer_a.u = (u16) ((actor_rand_u8() & BIT_MASK_5) + IVY_ATTACK_COOLDOWN_BASE);

    case IVY_CORPSE_WAIT_COUNTDOWN:
        timer = actor->timer_a.u - 1;
        actor->timer_a.u = timer;
        if ((timer << 16) == 0) {
            actor->state.bytes.routine_3 = 2U;
            actor->anim_cmd.s_word = IVY_ANIM_CMD_CORPSE_TWITCH;
        }
        break;
    case IVY_CORPSE_WAIT_TWITCH:
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL) != 0) {
            actor->state.bytes.routine_3 = 0U;
        }
        break;
    }
    if (((parent_ctrl->target_partner != 0) && ((u32) (actor->dist_to_partner & IVY_DIST_VALUE_MASK) < IVY_CORPSE_AMBUSH_RANGE_U)) || ((parent_ctrl->target_partner == 0) && (actor->dist_to_player < IVY_CORPSE_AMBUSH_RANGE_U))) {
        if (actor->ext.sub.attack_cooldown.u == 0) {
            actor->state.s16s.lo = IVY_SUB_STATE_ATTACK_PACKED;
        }
    }
}

void ivy_tendril_corpse_lash(IvyTendrilActor *work, s32 anim_data, s32 anim_work) {

    s32 tmp;

    switch (work->state.bytes.routine_3) {
    case IVY_CORPSE_LASH_INIT:
        work->state.bytes.routine_3 = 1;
        work->anim_cmd.s_word = IVY_ANIM_CMD_LASH;
        work->downed_flag.s = 0;
        work->anim_done_flag = 0;
        work->ext.sub.hit_landed.u = 0;
        work->timer_a.u = work->ext.sub.yaw_offset.u;
        work->aim_yaw.s = work->ext.sub.pitch_offset.s;
        work->ext.sub.pitch_offset.s &= ANGLE_MASK;
    case IVY_CORPSE_LASH_SWING: {
        s16 diff;
        s32 abs_diff;
        u16 cur = work->ext.sub.pitch_offset.u;
        diff = ANGLE_180 - cur;
        abs_diff = (diff < 0) ? -diff : diff;
        if (abs_diff > ANGLE_22_5) {
            s32 val = (s16)cur;
            s32 out;
            if (diff > 0) {
                out = val + ANGLE_22_5;
            } else {
                out = val - ANGLE_22_5;
            }
            work->ext.sub.pitch_offset.s = out;
            work->downed_flag.s += 1;
        }
    }
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
        actor_trigger_anim_sfx(work);
        tmp = *RE2_PTR_GET(work->anim_event_ptr, s32);
        if ((tmp & IVY_ANIM_EVT_HITBOX) && (work->ext.sub.hit_landed.u == 0)) {
            work->ext.sub.hit_landed.u = ivy_tendril_check_attack_hit(work, 5);
        }
        if (tmp & IVY_ANIM_EVT_REVERSE_PITCH) {
            work->state.bytes.routine_3 = 2;
        }
        break;
    case IVY_CORPSE_LASH_RETURN:
        if ((work->anim_done_flag == 0) && (skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL) != 0)) {
            work->anim_done_flag = 1;
        }
        if (work->downed_flag.s != 0) {
            work->ext.sub.pitch_offset.s += (work->aim_yaw.s > 0) ? -ANGLE_22_5 : ANGLE_22_5;
            work->downed_flag.s -= 1;
        } else {
            work->state.bytes.routine_3 = 3;
            work->anim_cmd.s_word = IVY_ANIM_CMD_CORPSE_TWITCH;
            work->ext.sub.pitch_offset.s = work->aim_yaw.s;
        }
        break;
    case IVY_CORPSE_LASH_RECOVER:
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
        if (work->anim_cmd.bytes.routine_2 == 0) {
            u8 val = (work->ext.sub.hit_landed.u != 0) ? 0 : (work->ext.sub.lash_charges.u - 1);
            work->ext.sub.lash_charges.u = val;
            if (val != 0) {
                work->state.s16s.lo = 0;
                work->ext.sub.attack_cooldown.s = IVY_CORPSE_LASH_COOLDOWN;
            } else {
                work->state.s16s.lo = IVY_SUB_STATE_DONE_PACKED;
            }
        }
        break;
    }
}

void ivy_tendril_rise_up(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    s16 pitch;
    u8 sub_state;
    IvyTendrilSub *sub;

    sub_state = actor->state.bytes.routine_2;
    sub = &actor->ext.sub;
    switch (sub_state) {
    case IVY_RISE_INIT:
        actor->state.bytes.routine_2 = 1U;
        sub->pitch_offset.u = IVY_ANGLE_90_U;
        actor->anim_cmd.s_word = (s32)RE2_BE4((actor->ext.sub.tendril_idx << 19) + IVY_ANIM_FLAGS_SLOW_BLEND);
    case IVY_RISE_UNPITCH:
        pitch = sub->pitch_offset.s - IVY_RISE_PITCH_STEP;
        sub->pitch_offset.s = pitch;
        if (pitch < 0) {
            sub->pitch_offset.u = 0U;
            actor->state.s_word = RE2_RTN_MOVE_0;
        }
        break;
    }
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_HALF);
    ivy_tendril_attach_to_parent(actor, 0);
}

void ivy_tendril_burn_shrink(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    u32 i;
    Re2PartsWork *p;

    switch (actor->state.bytes.routine_2) {
    case IVY_BURN_INIT:
        actor->state.bytes.routine_2 = 1;
        actor->burn_scale = FX_ONE;
        actor->flags.s |= IVY_BE_FLAG_BURN_SCALE;
        for (i = 0; i < 3U; i++) {
            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[i];
            p->tint_color = IVY_TINT_RGB_CHARRED;
        }
        ivy_tendril_spawn_esp((Re2Actor *)actor, 0, 2);
        if (actor->ext.sub.is_downed.u == 0) {
            actor->anim_cmd.s_word = (RE2_BE4(((actor_rand_u8() & 7) << 16)) + IVY_ANIM_CMD_FLINCH);
        }
    case IVY_BURN_SHRINK:
        actor->burn_scale -= IVY_BURN_SCALE_STEP;
        if (actor->burn_scale < IVY_BURN_SCALE_MIN) {
            actor->state.bytes.routine_2 = 2;
            actor->burn_scale = IVY_BURN_SCALE_MIN;
            for (i = 0; i < 3U; i++) {
                p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[i];
                p->col_ofs_x = 0;
                p->vel_y = 0;
                p->ang_vel_x = IVY_BURN_PART_TIMER;
                ((s8 *)&p->cur_rot_z)[0] = IVY_BURN_PART_SCALE;
                ((s8 *)&p->cur_rot_z)[1] = IVY_BURN_PART_SCALE;
                p->flags |= IVY_PART_FLAG_BURNT;
            }
        }
        if (actor->ext.sub.is_downed.u == 0) {
            skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_HALF);
        }
        break;
    case IVY_BURN_DONE:
        break;
    }
    ivy_tendril_attach_to_parent(actor, 0);
}

void ivy_tendril_dissolve(IvyTendrilActor *actor) {

    u32 part_idx;
    Re2PartsWork *p;

    if (actor->state.bytes.routine_2 == 0) {
        actor->state.bytes.routine_2 = 1U;
        actor->ext.sub.is_dissolved.s = 1;
        for (part_idx = 0; part_idx < 3U; part_idx++) {
            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[part_idx];
            p->tint_color = IVY_TINT_RGB_DISSOLVED;
            ivy_tendril_spawn_esp((Re2Actor *)actor, part_idx & BYTE_MASK, 0);
        }
    }
}

void ivy_tendril_shaft_damage(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {
    if (actor->ext.sub.is_shaft_tendril.u != 0) {
        RE2_FPTR_GET(k_ivy_tendril_shaft_dmg_tbl[actor->state.bytes.routine_1 - 1], IvyTendrilStateFn)(actor, anim_data, anim_work);
    }
}

void ivy_tendril_shaft_hit_resist(IvyTendrilActor *work, s32 anim_data, s32 anim_work) {
    s32 a;
    s32 b;

    if ((u32)g_ivy_tendril_shaft_resist_cnt < 4U) {
        g_ivy_tendril_shaft_resist_cnt += 1;
    } else {
        bitflag_set(&g_room_flags, IVY_ROOM_FLAG_SHAFT_RESIST);
    }
    work->hp = 1;
    a = work->ext.sub.saved_sub_state << 8;
    b = work->ext.sub.saved_step + IVY_SUB_SHAFT_PACKED;
    work->state.s_word = RE2_BE4(a + b) + RE2_RTN_MOVE_0;
    ivy_tendril_shaft_update(work, anim_data, anim_work);
}

void ivy_tendril_shaft_burn_die(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    s32 s0;
    u32 i;

    if (actor->state.bytes.routine_2 == 0) {
        actor->state.bytes.routine_2 = 1;
        actor->burn_scale = FX_ONE;
        actor->flags.s |= IVY_BE_FLAG_BURN_SCALE;
        s0 = actor_rand_u8();
        actor->anim_cmd.s_word = RE2_BE4((((s0 & 1) + 5) << 24) + ((actor_rand_u8() & 7) << 16) + IVY_ANIM_FLAGS_NORMAL);
        actor->timer_a.s = 1;
        actor->rot_y.s = ANGLE_180;
        actor_set_defeated_flag(actor);
        if (!(((Re2GameState *)g_game_state)->ivy_global_flg & IVY_ROOM_EVT_SHAFT_BURN)) {
            sndmgr_queue_actor_sfx(8, actor);
        }
        ((Re2GameState *)g_game_state)->ivy_global_flg |= IVY_ROOM_EVT_SHAFT_BURN;
    }
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), IVY_ANIM_SPEED_HALF);
    if (--actor->timer_a.s == 0) {
        actor->flags.s &= ~IVY_BE_FLAG_BURN_SCALE;
        for (i = 0; i < 3U; i++) {
            ivy_tendril_spawn_esp((Re2Actor *)actor, i & BYTE_MASK, (actor->burn_scale >= IVY_BURN_ESP_SCALE_THRESH) ? 4 : 5);
        }
        actor->timer_a.s = IVY_BURN_ESP_INTERVAL;
        actor->flags.s |= IVY_BE_FLAG_BURN_SCALE;
    }
    ivy_tendril_fade_part_tint(actor);
    if ((actor->burn_scale -= IVY_BURN_SCALE_STEP) < 0) {
        actor->burn_scale = 0;
        actor->state.s_word = IVY_RTN_DESPAWN;
        actor->type_info.flags |= IVY_TYPE_FLAG_NO_TARGET;
    }
}

void ivy_tendril_event_noop(void) {

}

void ivy_tendril_despawn(IvyTendrilActor *actor) {
    actor->type_info.flags = (u16) (actor->type_info.flags | IVY_TYPE_FLAG_DESPAWN);
}

Re2PartsWork *ivy_tendril_get_part_pos(IvyTendrilActor *actor, Re2SVec *out_pos, s32 part_idx) {
    Re2PartsWork *part;

    part = &RE2_PTR_GET(actor->parts, Re2PartsWork)[part_idx];
    out_pos->vx = part->world_x.u.lo;
    out_pos->vy = part->world_y.u.lo;
    out_pos->vz = part->world_z.u.lo;
    return part;
}

void ivy_tendril_attach_to_parent(IvyTendrilActor *work, s32 add_part_rot) {
    Re2SVec v1;
    Re2SVec v2;
    Re2Matrix mat;
    IvyTendrilActor *parent;
    Re2PartsWork *part;

    parent = RE2_PTR_GET(work->parent_actor, IvyTendrilActor);
    part = ivy_tendril_get_part_pos(parent, &v1, work->type_info.bytes.lo - 1);
    work->pos_x.full = v1.vx;
    work->pos_y = v1.vy;
    work->pos_z.full = v1.vz;
    v1.vx = parent->rot_x.u + part->rot_x;
    v1.vy = parent->rot_y.u + part->rot_y_5a;
    v1.vz = parent->rot_z.u + part->rot_z;
    gte_rot_matrix_yxz(&v1, &mat);
    v2.vx = work->ext.sub.attach_off_x;
    v2.vy = work->ext.sub.attach_off_y;
    v2.vz = work->ext.sub.attach_off_z;
    gte_apply_matrix_sv_asm(&mat, &v2, &v1);
    work->rot_x.u = parent->rot_x.u;
    work->rot_y.u = parent->rot_y.u + work->ext.sub.yaw_offset.u;
    work->rot_z.u = parent->rot_z.u + work->ext.sub.pitch_offset.u;
    if (add_part_rot != 0) {
        work->rot_x.u += part->rot_x;
        work->rot_y.u += part->rot_y_5a;
        work->rot_z.u += part->rot_z;
    }
}

s32 ivy_tendril_hit_target(IvyTendrilActor *actor, s32 target_partner, s16 damage) {

    Re2Actor *s0;
    s32 i;
    s32 v1;

    if (target_partner != 0) {
        s0 = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor);
    } else {
        s0 = (Re2Actor *)g_player_actor;
    }
    for (i = 1; i < 3; i++) {
        Re2PartsWork *p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[i];
        if (s0->hp >= 0 &&
            actor_within_xz_dist(&s0->pos_x, &p->world_x, IVY_HIT_XZ_RADIUS) != 0 &&
            actor->floor_id == s0->floor_no) {
            if (s0->invuln_timer & IVY_INVULN_LOCK_BIT) {
                return -1;
            }
            if (target_partner == 0) {
                v1 = pl_apply_damage(damage, 1);
            } else {
                v1 = partner_ai_apply_damage(actor, damage, 1);
            }
            switch (v1) {
            case IVY_HIT_RES_DANGER:
                ((Re2GameState *)g_game_state)->ivy_global_flg |= IVY_ROOM_EVT_DANGER_HIT;
            case IVY_HIT_RES_NORMAL:
                ivy_tendril_apply_hit_stagger(s0, actor_same_facing_hemi(actor, s0) & BYTE_MASK);
                break;
            case IVY_HIT_RES_FATAL:
                ivy_tendril_apply_kill(s0);
                break;
            }
            sndmgr_queue_actor_sfx(0, actor);
            return 1;
        }
    }
    return 0;
}

s32 ivy_tendril_check_attack_hit(IvyTendrilActor *actor, s16 damage) {

    s32 ret;

    ret = ivy_tendril_hit_target(actor, 0, damage);
    if (ret != 0) {
        return ret;
    }
    if (((Re2GameState *)g_game_state)->status_flg & IVY_STATUS_PARTNER_ACTIVE) {
        ret = ivy_tendril_hit_target(actor, 1, damage);
        if (ret != 0) {
            return ret;
        }
    }
    return 0;
}

s32 ivy_tendril_apply_hit_stagger(Re2Actor *target, s32 hit_dir) {
    target->routine.sbytes.routine_1 = (s8) hit_dir;
    target->routine.sbytes.routine_0 = RE2_ROUTINE_DAMAGE;
    target->routine.sbytes.routine_2 = 0;
    target->routine.sbytes.routine_3 = 0;
    target->invuln_timer = (u8) (target->invuln_timer | IVY_INVULN_LOCK_BIT);
    pad_rumble_add_small(3, 0);
    pad_rumble_add_large(4, IVY_HIT_RUMBLE_POWER, 3);
}

void ivy_tendril_apply_kill(Re2Actor *target) {
    target->routine.sbytes.routine_0 = RE2_ROUTINE_DEAD;
    target->routine.sbytes.routine_1 = 0;
    target->routine.sbytes.routine_2 = 0;
    target->routine.sbytes.routine_3 = 0;
}

void ivy_tendril_set_command(IvyTendrilActor *actor, s32 cmd, void *parent_ctrl) {
    if (!(cmd & IVY_CMD_PARENT_DIE_BIT)) {
        actor->state.sbytes.routine_1 = cmd;
        actor->state.s16s.lo = 0;
        return;
    }
    actor->state.s_word = (s32)(RE2_BE4(((cmd & BIT_MASK_4) << 16)) + RE2_RTN_DAMAGE_0);
}

void ivy_tendril_fade_part_tint(IvyTendrilActor *actor) {
    s32 tint;
    s32 g_ch;
    s32 r_ch;
    s32 unused_ch;
    s32 b_ch;
    u32 part_idx;
    Re2PartsWork *part;

    for (part_idx = 0; part_idx < 3U; part_idx++) {
        part = &RE2_PTR_GET(actor->parts, Re2PartsWork)[part_idx];
        tint = part->tint_color;
        r_ch = tint & BYTE_MASK;
        if (r_ch != 0) {
            r_ch -= 1;
        }
        g_ch = tint & IVY_TINT_GREEN_MASK;
        if (g_ch != 0) {
            g_ch -= IVY_TINT_GREEN_STEP;
        }
        b_ch = tint & IVY_TINT_BLUE_MASK;
        if (b_ch & IVY_TINT_BLUE_MASK) {
            b_ch += IVY_TINT_BLUE_DEC;
        }
        part->tint_color = (s32) (b_ch | g_ch | r_ch);
    }
}

void ivy_tendril_spawn_esp(Re2Actor *actor, u8 part_idx, u8 esp_idx) {
    Re2SVec vec;
    IvyEspDef *e = &k_ivy_tendril_esp_def_tbl[esp_idx];
    s32 rot = actor->rot_y.s;
    void *ptr = &RE2_PTR_GET(actor->parts, Re2PartsWork)[part_idx].world_mtx;

    vec.vx = 0;
    vec.vy = 0;
    vec.vz = 0;
    esp_spawn_basic((e->esp_id << 24) | (e->esp_type << 16) | e->esp_param, rot, ptr, &vec);
}

s32 ivy_tendril_register_mesh(IvyTendrilActor *actor, s32 heap_cursor) {
    return RE2_PTR_ADDR(skin_alloc_joint_blend_bufs(actor, RE2_PTR_GET(actor->parts, Re2PartsWork), &g_ivy_tendril_skin_joint_1, skin_alloc_joint_blend_bufs(actor, RE2_PTR_GET(actor->parts, Re2PartsWork), &g_ivy_tendril_skin_joint_0, RE2_PTR(void, heap_cursor))));
}

void ivy_tendril_draw_mesh(IvyTendrilActor *actor) {
    Re2PartsWork *parts;

    if (actor->ext.sub.is_dissolved.u == 0) {
        parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
        skin_blend_joint_vertices(actor, parts, &g_ivy_tendril_skin_joint_0);
        skin_blend_joint_vertices(actor, parts, &g_ivy_tendril_skin_joint_1);
        skin_submit_root_part_dl(actor);
    }
}
