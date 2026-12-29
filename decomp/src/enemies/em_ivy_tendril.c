/* enemies/em_ivy_tendril.c (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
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
#define IVY_RTN_CORPSE_AMBUSH       0x02020000
#define IVY_RTN_SHAFT_BURN_DIE      0x030A0000
#define IVY_RTN_DESPAWN             0x07000000
#define IVY_SUB_SHAFT_PACKED        0x90000
#define IVY_SUB_STATE_ATTACK_PACKED 0x100
#define IVY_SUB_STATE_DONE_PACKED   0x200
#define IVY_CMD_PARENT_DIE_BIT      0x40
#define IVY_CMD_FORCE_BURN          0x45
#define IVY_CMD_TARGET_SINGLE_BIT   0x80

/* Animation commands, event flags, and speeds */
#define IVY_ANIM_FLAGS_NORMAL       0x700
#define IVY_ANIM_FLAGS_SLOW_BLEND   0xF00
#define IVY_ANIM_CMD_SWAY_A         0x01000700
#define IVY_ANIM_CMD_SWAY_SLOW      0x01000F00
#define IVY_ANIM_CMD_FLOOR_WRITHE   0x02000700
#define IVY_ANIM_CMD_SETTLE_SLOW    0x03000F00
#define IVY_ANIM_CMD_CORPSE_TWITCH  0x033C0700
#define IVY_ANIM_CMD_LASH           0x04000700
#define IVY_ANIM_CMD_FLINCH         0x05000700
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

typedef struct {
    u8 pad00[0x19A60];
    s32 event_flags;
} GameStateFlags;
typedef struct {
    u8 target_partner;
    u8 pad01[0x0C];
    u8 command_id;
    u8 pad0E;
    u8 command_mask;
    u8 pad10[0x10];
    u16 fade_trigger;
} IvyParentCtrl;
typedef struct {
    u8 pad00[0x66];
    u16 rot_y;
    u8 pad68[0x24C];
    IvyParentCtrl ctrl;
} IvyParentWork;
typedef struct {
    s32 flags;
    u8 pad04[0x34];
    u8 world_mtx[0x14];
    union {
        s32 full;
        struct {
            u16 hi;
            u16 lo;
        } half;
    } world_x;
    union {
        s32 full;
        struct {
            u16 hi;
            u16 lo;
        } half;
    } world_y;
    union {
        s32 full;
        struct {
            u16 hi;
            u16 lo;
        } half;
    } world_z;
    u8 pad58[8];
    s32 tint_rgb;
    u8 pad64[0xCC];
    s16 burn_rot_x;
    s16 burn_rot_y;
    s8 burn_scale_x;
    s8 burn_scale_y;
    s16 burn_timer;
    u8 pad138[0x40];
} IvyTendrilPart;
typedef struct {
    u8 pad00[4];
    s8 routine_0;
    s8 routine_1;
    s8 routine_2;
    s8 routine_3;
    u8 pad08[0x20];
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } pos_x;
    s32 pos_y;
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } pos_z;
    u8 pad34[0x16E];
    u8 floor_id;
    u8 pad1A3[0x4F];
    s16 hp;
    u8 pad1F4[0x7B];
    u8 invuln_timer;
} IvyTargetActor;
typedef struct {
    u8 tendril_idx;
    u8 side_mask;
    u8 pad02[6];
    union {
        s16 s;
        u16 u;
    } yaw_offset;
    union {
        s8 s;
        u8 u;
    } attack_cooldown;
    u8 ambush_flag;
    u16 base_yaw_offset;
    union {
        s16 s;
        u16 u;
    } pitch_offset;
    u8 pad10;
    union {
        s8 s;
        u8 u;
    } hit_landed;
    union {
        s8 s;
        u8 u;
    } fade_active;
    union {
        s8 s;
        u8 u;
    } is_downed;
    u8 is_shaft_tendril;
    u8 saved_sub_state;
    u8 saved_step;
    u8 pad17;
    union {
        s8 s;
        u8 u;
    } is_dissolved;
} IvyTendrilSub;
typedef struct {
    s32 flags;
    union {
        s32 word;
        struct {
            union {
                s8 s;
                u8 u;
            } main;
            union {
                s8 s;
                u8 u;
            } sub;
            union {
                s16 pair_s;
                u16 pair_u;
                struct {
                    u8 sub_state;
                    u8 step;
                } b;
            } lo;
        } s;
    } state;
    u8 pad08[0x20];
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } pos_x;
    s32 pos_y;
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x13A];
    u8 floor_id;
    u8 pad1A3[7];
    union {
        u16 flags;
        struct {
            u8 hi;
            u8 lo;
        } bytes;
    } type_info;
    u8 pad1AC[0x3C];
    s32 anim_cmd;
    u8 pad1EC[6];
    s16 hp;
    union {
        s16 s;
        u16 u;
    } timer_a;
    union {
        s16 s;
        u16 u;
    } aim_yaw;
    u8 pad1F8[0x0E];
    u8 downed_flag;
    u8 pad207[0x0B];
    s16 burn_scale;
    F5_PTR_CELL(s32) anim_event_ptr;
    u8 pad218[0x1C];
    F5_PTR_CELL(IvyTendrilPart) parts;
    u8 pad238[0x18];
    F5_PTR_CELL(IvyParentWork) parent_actor;
    u8 pad254[0x1C];
    s16 trigger_flag;
    u8 pad272[0x1A];
    u32 dist_to_player;
    s32 dist_to_partner;
    u8 pad294[0x20];
    IvyTendrilSub sub;
} IvyTendrilActor;
typedef struct {
    u8 pad00[4];
    u8 routine_0;
    u8 pad05[0x19F];
    s32 anim_data_ptr;
    u8 pad1A8[0x70];
    s32 anim_work_ptr;
    u8 pad21C[0x34];
    F5_PTR_CELL(IvyParentWork) parent_actor;
    u8 pad254[0x1B];
    u8 invuln_timer;
    u8 pad270[0x4E];
    u8 attack_cooldown;
    u8 pad2BF[7];
    u8 fade_active;
    u8 pad2C7;
    u8 is_shaft_tendril;
} IvyTendrilWork;
typedef struct {
    u8 pad00[0x18284];
    s32 heap_cursor;
} GameStateMeshAlloc;
typedef struct {
    u32 flags;
    u8 pad04[0x48];
    s32 world_pos_x;
    u8 pad50[0x128];
} IvyBonePart;
typedef void (*IvyRenderCbFn)(void *);
typedef struct {
    u32 flags;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x5C];
    s16 rot_x;
    s16 rot_y;
    u8 pad68[0xC4];
    s16 col_off_x;
    s16 col_off_z;
    s16 col_radius_x;
    s16 col_radius_z;
    s16 col_y_off;
    s16 col_height_a;
    s16 col_height_b;
    s16 col_half_height;
    u8 pad13C[0x6E];
    u16 type_flags;
    u8 pad1AC[0x3C];
    s32 anim_cmd;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0x14];
    u8 shadow_work[0x2C];
    F5_PTR_CELL(IvyBonePart) parts_work;
    u8 pad238[0x24];
    s8 part_count_flag;
    s8 shadow_flag;
    u8 pad25E[6];
    s16 hit_param_0;
    u8 pad266[2];
    s16 hit_param_1;
    u8 pad26A[2];
    s16 hit_dir_flags;
    u8 pad26E[0x16];
    s32 target_mask;
    u8 pad288[2];
    s16 hit_radius_bonus;
    u8 pad28C[0x18];
    F5_FPTR_CELL(IvyRenderCbFn) render_cb;
    u8 pad2A8[0x16];
    s8 attack_cooldown;
    u8 pad2BF;
    s16 base_yaw_offset;
    s16 pitch_offset;
    s8 state_flag_0;
    s8 hit_landed;
    s8 fade_active;
    s8 is_downed;
    s8 is_shaft_tendril;
    u8 pad2C9[3];
    s8 is_dissolved;
} IvyTendrilInitWork;
typedef struct {
    u8 pad[0x19D3C];
    F5_PTR_CELL(IvyTargetActor) partner_actor;
} GameStatePartnerPtrU8;
typedef struct {
    u8 pad[0x19D3C];
    F5_PTR_CELL(IvyTargetActor) partner_actor;
} GameStatePartnerPtrS32;
typedef struct {
    u8 pad0[0x19D3C];
    F5_PTR_CELL(IvyTargetActor) partner_actor;
} GameStatePartnerPtrVoid;
typedef struct {
    u8 pad[0x19A78];
    u16 room_event_flags;
} GameStateRoomEventU16;
typedef struct {
    u8 pad00[0x340];
    s32 tip_world_y;
} IvyCollapseParts;
typedef struct IvyCollapseWork IvyCollapseWork;
struct IvyCollapseWork {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u16 h0;
            u16 h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x1E0];
    s32 anim_cmd;
    u8 pad1EC[8];
    s16 pitch_step;
    u8 pad1F6[0x3E];
    F5_PTR_CELL(IvyCollapseParts) parts_work;
    u8 pad238[0x18];
    F5_PTR_CELL(IvyCollapseWork) parent_actor;
    u8 pad254[0xA];
    s16 floor_y;
    u8 pad260[0x54];
    u8 tendril_idx;
    u8 pad2B5[7];
    s16 yaw_offset;
    s8 attack_cooldown;
    u8 ambush_flag;
    s16 base_yaw_offset;
    s16 pitch_offset;
    u8 pad2C4[2];
    u8 fade_active;
    u8 pad2C7[4];
    s8 lash_charges;
};
typedef struct {
    u8 pad0[6];
    u8 sub_state;
    u8 pad7[0x25];
    s32 pos_y;
    u8 pad30[0x1B2];
    s16 vel_y;
    u8 pad1E4[4];
    s32 anim_cmd;
    u8 pad1EC[0x72];
    s16 floor_y;
    u8 pad260[0x5C];
    s16 yaw_offset;
    u8 pad2BE[2];
    u16 base_yaw_offset;
    s16 pitch_offset;
} IvyDropWork;
typedef struct {
    u8 pad0[4];
    s32 state_word;
    u8 pad8[0x1EA];
    s16 hp;
    u8 pad1F4[0xD5];
    u8 saved_sub_state;
    u8 saved_step;
} IvyShaftResistWork;
typedef struct {
    s16 x, y, z, pad;
} SVECTOR;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad00[0x58];
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
} IvyAttachPart;
typedef struct IvyAttachWork IvyAttachWork;
struct IvyAttachWork {
    u8 pad00[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
    u8 pad6A[0x141];
    u8 parent_bone_idx;
    u8 pad1AC[0xA4];
    F5_PTR_CELL(IvyAttachWork) parent_actor;
    u8 pad254[0x62];
    u16 attach_off_x;
    u16 attach_off_y;
    u16 attach_off_z;
    u16 yaw_offset;
    u8 pad2BE[4];
    u16 pitch_offset;
};
typedef struct {
    u8 pad0[0x19A78];
    u16 room_event_flags;
    u8 pad1[0x19D3C - 0x19A7A];
    F5_PTR_CELL(IvyTargetActor) partner_actor;
} GameStateHitTarget;
typedef struct {
    u8 pad[0x19A5C];
    u32 status_flags;
} GameStateStatusFlags;
typedef struct {
    u8 esp_id;
    u8 esp_type;
    u16 pad2;
    u16 esp_param;
} IvyEspDef;
typedef struct {
    u8 pad[0x38];
    u8 world_mtx;
    u8 pad2[0x13F];
} IvyPartMtx;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    F5_PTR_CELL(IvyPartMtx) parts_work;
} IvyEspActor;

typedef void (*k_ivy_tendril_main_state_tbl_PcFn)(IvyTendrilWork *, s32, s32);
extern F5_FPTR_CELL(k_ivy_tendril_main_state_tbl_PcFn) k_ivy_tendril_main_state_tbl[];
extern s32 g_ivy_tendril_shaft_resist_cnt;
typedef s32 (*IvyTendrilStateFn)();

extern F5_FPTR_CELL(IvyTendrilStateFn) k_ivy_tendril_move_state_tbl[];
typedef void (*k_ivy_tendril_lash_state_tbl_PcFn)(void *);
extern F5_FPTR_CELL(k_ivy_tendril_lash_state_tbl_PcFn) k_ivy_tendril_lash_state_tbl[];
extern F5_FPTR_CELL(IvyTendrilStateFn) k_ivy_tendril_parent_die_tbl[];
typedef void (*k_ivy_tendril_corpse_ambush_tbl_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_ivy_tendril_corpse_ambush_tbl_PcFn) k_ivy_tendril_corpse_ambush_tbl[];
extern F5_FPTR_CELL(IvyTendrilStateFn) k_ivy_tendril_shaft_dmg_tbl[];
extern u8 g_game_state[];
extern u8 g_player_actor[];
extern u32 actor_rand_u8(void);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, s32);
extern s32 g_room_flags;
extern IvyEspDef k_ivy_tendril_esp_def_tbl[];
extern s32 g_ivy_tendril_skin_joint_0;
extern s32 g_ivy_tendril_skin_joint_1;

extern void col_resolve_actor_all(IvyTendrilWork *);
extern void col_check_actor_bg(IvyTendrilWork *, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_trigger_anim_sfx(void *);
extern s32 actor_atan2_xz(s16, s16, s16, s16);
extern void bitflag_set(void *, u32);
extern void actor_set_defeated_flag(void *);
extern void sndmgr_queue_actor_sfx(u8, void *);
extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);
extern s32 actor_within_xz_dist(void *, void *, s32);
extern s32 actor_same_facing_hemi(void *, void *);
extern s32 pl_apply_damage(s32, s32);
extern s32 partner_ai_apply_damage(void *, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern s32 esp_spawn_basic(s32, s32, void *, SVECTOR *);
extern void *skin_alloc_joint_blend_bufs(void *, void *, void *, void *);
extern void skin_blend_joint_vertices(void *, void *, void *);
extern void skin_submit_root_part_dl(void *);
void ivy_tendril_master_noop(void);
void ivy_tendril_move_dispatch(IvyTendrilActor *actor);
void ivy_tendril_return_to_idle(IvyTendrilActor *actor);
void ivy_tendril_shaft_idle(IvyTendrilActor *actor, s32 anim_data, s32 anim_work);
void ivy_tendril_shaft_attack(IvyTendrilActor *actor, s32 anim_data, s32 anim_work);
void ivy_tendril_attach_to_parent(IvyAttachWork *work, s32 add_part_rot);
s32 ivy_tendril_check_attack_hit(IvyTendrilActor *actor, s16 damage);
s32 ivy_tendril_apply_hit_stagger(IvyTargetActor *target, s32 hit_dir);
void ivy_tendril_apply_kill(IvyTargetActor *target);
void ivy_tendril_set_command(IvyTendrilActor *actor, s32 cmd, void *parent_ctrl);
void ivy_tendril_fade_part_tint(IvyTendrilActor *actor);
void ivy_tendril_spawn_esp(IvyEspActor *actor, u8 part_idx, u8 esp_idx);
s32 ivy_tendril_register_mesh(IvyTendrilActor *actor, s32 heap_cursor);
void ivy_tendril_draw_mesh(IvyTendrilActor *actor);

void ivy_tendril_update(IvyTendrilWork *work) {

    if (!(((GameStateFlags *)g_game_state)->event_flags & IVY_GAME_PAUSE_MASK)) {
        if (work->invuln_timer & BIT_MASK_7) {
            work->invuln_timer--;
        }
        if (work->attack_cooldown != 0) {
            work->attack_cooldown--;
        }
        F5_FPTR_GET(k_ivy_tendril_main_state_tbl[work->routine_0], k_ivy_tendril_main_state_tbl_PcFn)(work, work->anim_data_ptr, work->anim_work_ptr);
        if (work->is_shaft_tendril == 0) {
            IvyParentCtrl *p = &F5_PTR_GET(work->parent_actor, IvyParentWork)->ctrl;
            if (work->fade_active != 0 && p->fade_trigger != 0) {
                ivy_tendril_fade_part_tint((IvyTendrilActor *)work);
            }
        }
        col_resolve_actor_all(work);
        col_check_actor_bg(work, IVY_BG_COL_RADIUS);
    }
}

void ivy_tendril_render_cb(void *actor) {
    ivy_tendril_draw_mesh((IvyTendrilActor *)actor);
}

void ivy_tendril_init(IvyTendrilInitWork *work) {


    u32 i;
    IvyBonePart *p;

    work->state.w = RE2_RTN_MOVE_0;
    work->hp = -1;
    work->part_count_flag = 1;
    work->shadow_flag = 0;
    work->hit_dir_flags = 0;
    work->hit_param_1 = 0;
    work->hit_param_0 = 0;
    work->attack_cooldown = 0;
    work->pitch_offset = 0;
    work->state_flag_0 = 0;
    work->hit_landed = 0;
    work->fade_active = 0;
    work->is_downed = 0;
    work->flags |= IVY_BE_FLAG_INIT;
    for (i = 1; i < 3; i++) {
        p = &F5_PTR_GET(work->parts_work, IvyBonePart)[i];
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
    work->anim_cmd = ((actor_rand_u8() & BIT_MASK_4) << 16) + IVY_ANIM_FLAGS_NORMAL;
    work->type_flags |= IVY_TYPE_FLAG_INIT;
    if ((work->type_flags & BYTE_MASK) == 0) {
        shadow_alloc_slot(work->shadow_work, 0, IVY_SHADOW_SIZE_PACKED, 0, &p->world_pos_x);
        ((GameStateMeshAlloc *)g_game_state)->heap_cursor = ivy_tendril_register_mesh((IvyTendrilActor *)work, ((GameStateMeshAlloc *)g_game_state)->heap_cursor);
        g_ivy_tendril_shaft_resist_cnt = 0;
        work->flags |= IVY_BE_FLAG_MASTER;
        work->type_flags |= IVY_TYPE_FLAG_NO_TARGET;
        return;
    }
    p = F5_PTR_GET(work->parts_work, IvyBonePart);
    p->flags |= IVY_PART_FLAG_ROOT_SKIN;
    F5_FPTR_SET(work->render_cb, IvyRenderCbFn, ivy_tendril_render_cb);
    work->is_shaft_tendril = 0;
    work->is_dissolved = 0;
    if ((work->type_flags & BYTE_MASK) < IVY_SHAFT_TYPE_MIN) {
        work->type_flags |= IVY_TYPE_FLAG_NO_TARGET;
        work->base_yaw_offset = work->rot_y = (actor_rand_u8() & BYTE_MASK) * 2;
        ivy_tendril_attach_to_parent((IvyAttachWork *)work, 0);
        return;
    }
    work->rot_x = ANGLE_90;
    work->state.b.b1 = 9;
    work->is_shaft_tendril = 1;
    work->flags |= IVY_BE_FLAG_SHAFT;
    shadow_alloc_slot(work->shadow_work, 0, IVY_SHADOW_SIZE_PACKED, 0, &p->world_pos_x);
    if (work->type_flags == IVY_TYPE_SHAFT_INVINCIBLE) {
        work->hp = -1;
    } else {
        work->hp = 1;
        work->rot_y = ANGLE_180;
    }
}

void ivy_tendril_move(IvyTendrilActor *actor) {
    if (actor->type_info.bytes.lo == 0) {
        ivy_tendril_master_noop();
        return;
    }
    ivy_tendril_move_dispatch(actor);
}

void ivy_tendril_master_noop(void) {

}

void ivy_tendril_move_dispatch(IvyTendrilActor *actor) {
    s32 cmd_state;
    u8 cmd_id;
    IvyParentCtrl *parent_ctrl;

    F5_FPTR_GET(k_ivy_tendril_move_state_tbl[actor->state.s.sub.u], IvyTendrilStateFn)();
    if ((actor->sub.is_shaft_tendril == 0) && (parent_ctrl = &F5_PTR_GET(actor->parent_actor, IvyParentWork)->ctrl, cmd_id = parent_ctrl->command_id, (cmd_id != 0)) && (cmd_state = ((cmd_id & BIT_MASK_7) - 1) & BYTE_MASK, (actor->state.s.sub.u != cmd_state))) {
        if (cmd_id & IVY_CMD_TARGET_SINGLE_BIT) {
            if (parent_ctrl->command_mask != actor->sub.tendril_idx) {
                return;
            }
            goto apply_command;
        }
        if (actor->sub.side_mask & parent_ctrl->command_mask) {
apply_command:
            ivy_tendril_set_command(actor, cmd_state, parent_ctrl);
        }
    }
}

void ivy_tendril_idle_sway(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->state.s.lo.b.sub_state == 0) {
        actor->state.s.lo.b.sub_state = 1;
        actor->sub.pitch_offset.s = 0;
        actor->sub.yaw_offset.u = actor->sub.base_yaw_offset;
        actor->anim_cmd = (actor->state.s.sub.u << 24) + ((actor->sub.tendril_idx << (actor->state.s.sub.u + 2)) << 16) + IVY_ANIM_FLAGS_NORMAL;
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
    ivy_tendril_attach_to_parent((IvyAttachWork *)actor, 0);
}

void ivy_tendril_lash_attack(IvyTendrilActor *actor) {

    IvyTargetActor *p;
    F5_FPTR_GET(k_ivy_tendril_lash_state_tbl[actor->state.s.lo.b.sub_state], k_ivy_tendril_lash_state_tbl_PcFn)(actor);
    if (F5_PTR_GET(actor->parent_actor, IvyParentWork)->ctrl.target_partner != 0) {
        p = F5_PTR_GET(((GameStatePartnerPtrU8 *)g_game_state)->partner_actor, IvyTargetActor);
    } else {
        p = (IvyTargetActor *)g_player_actor;
    }
    if (p->invuln_timer & IVY_INVULN_LOCK_BIT) {
        actor->sub.hit_landed.s = 1;
    }
    ivy_tendril_attach_to_parent((IvyAttachWork *)actor, 0);
}

void ivy_tendril_lash_delay(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    s32 r;
    actor->state.s.lo.b.sub_state = (u8) (actor->state.s.lo.b.sub_state + 1);
    r = (actor_rand_u8() & 3) + 1;
    actor->timer_a.s = (s16) ((actor->sub.tendril_idx * 2) + r);
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
}

void ivy_tendril_lash_aim(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    IvyTargetActor *target;
    u16 timer;
    u16 parent_rot_y;
    IvyParentWork *parent;

    timer = actor->timer_a.u - 1;
    actor->timer_a.u = timer;
    if ((timer << 16) == 0) {
        actor->anim_cmd = IVY_ANIM_CMD_LASH;
        parent = F5_PTR_GET(actor->parent_actor, IvyParentWork);
        actor->sub.hit_landed.s = 0;
        actor->state.s.lo.b.sub_state += 1;
        if (parent->ctrl.target_partner != 0) {
            target = F5_PTR_GET(((GameStatePartnerPtrS32 *)g_game_state)->partner_actor, IvyTargetActor);
        } else {
            target = (IvyTargetActor *)g_player_actor;
        }
        parent_rot_y = parent->rot_y;
        actor->aim_yaw.u = parent_rot_y;
        if (actor->sub.side_mask == 3) {
            s32 r = actor_rand_u8() & 1;
            s32 cur = actor->aim_yaw.u + ANGLE_90;
            actor->aim_yaw.u = cur + (r << 11);
        } else {
            s32 ang = (s16) parent_rot_y;
            if (actor->sub.side_mask & 2) {
                actor->aim_yaw.s = ang + ANGLE_90;
            } else {
                actor->aim_yaw.s = ang - ANGLE_90;
            }
        }
        actor->aim_yaw.u += actor_calc_turn_step_xz(actor, target->pos_x.full, target->pos_z.full, ANGLE_22_5);
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
}

void ivy_tendril_lash_swing(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    s32 anim_evt;
    s32 anim_done;

    actor->sub.yaw_offset.s = (s16) (actor->aim_yaw.u - F5_PTR_GET(actor->parent_actor, IvyParentWork)->rot_y);
    anim_done = skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
    actor_trigger_anim_sfx(actor);
    anim_evt = *F5_PTR_GET(actor->anim_event_ptr, s32);
    if ((anim_evt & IVY_ANIM_EVT_HITBOX) && (actor->sub.hit_landed.u == 0)) {
        actor->sub.hit_landed.u = ivy_tendril_check_attack_hit(actor, 5);
    }
    if (!(anim_evt & IVY_ANIM_EVT_REVERSE_PITCH)) {
        actor->sub.pitch_offset.s = actor->sub.pitch_offset.s + ((actor->sub.side_mask & 1) ? -IVY_LASH_PITCH_STEP : IVY_LASH_PITCH_STEP);
    } else {
        actor->sub.pitch_offset.s = actor->sub.pitch_offset.s + ((actor->sub.side_mask & 1) ? IVY_LASH_PITCH_STEP : -IVY_LASH_PITCH_STEP);
    }
    if (anim_done != 0) {
        ivy_tendril_return_to_idle(actor);
    }
}

void ivy_tendril_return_to_idle(IvyTendrilActor *actor) {
    if (actor->state.s.main.u == RE2_ROUTINE_MOVE) {
        actor->state.s.sub.s = 2;
        actor->state.s.lo.pair_s = 0;
        actor->sub.ambush_flag = (u8) (actor->sub.ambush_flag & BIT_MASK_7);
    }
}

void ivy_tendril_stub_noop(void) {

}

void ivy_tendril_curl_back(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    IvyTargetActor *v0;
    s32 s0;
    IvyParentWork *s2;
    IvyParentCtrl *s3;

    s2 = F5_PTR_GET(actor->parent_actor, IvyParentWork);
    s3 = &s2->ctrl;
    switch (actor->state.s.lo.b.sub_state) {
    case IVY_CURL_DONE:
        break;
    case IVY_CURL_INIT:
        actor->state.s.lo.b.sub_state = 1;
        s0 = actor_rand_u8();
        actor->anim_cmd = (((s0 & 1) + 5) << 24) + ((actor_rand_u8() & 7) << 16) + IVY_ANIM_FLAGS_NORMAL;
        if (s3->target_partner != 0) {
            v0 = F5_PTR_GET(((GameStatePartnerPtrVoid *)g_game_state)->partner_actor, IvyTargetActor);
        } else {
            v0 = (IvyTargetActor *)g_player_actor;
        }
        actor->timer_a.s = actor_atan2_xz(
            actor->pos_x.half.lo,
            actor->pos_z.half.lo,
            v0->pos_x.half.lo,
            v0->pos_z.half.lo);
    case IVY_CURL_RETRACT:
        actor->sub.yaw_offset.s = actor->timer_a.u - s2->rot_y;
        actor->sub.pitch_offset.s -= (actor_rand_u8() & BIT_MASK_5) | IVY_CURL_PITCH_BASE;
        if (actor->sub.pitch_offset.s < -IVY_CURL_PITCH_LIMIT) {
            actor->state.s.lo.b.sub_state = 2;
        }
        break;
    case IVY_CURL_WAIT_PARENT:
        if (s3->command_mask != 0) {
            actor->state.s.lo.b.sub_state = 3;
            actor->anim_cmd = (actor->sub.tendril_idx << 19) + IVY_ANIM_CMD_SWAY_A;
        }
        break;
    case IVY_CURL_UNFURL:
        actor->sub.yaw_offset.s = actor->timer_a.u - s2->rot_y;
        actor->sub.pitch_offset.s += (actor_rand_u8() & BIT_MASK_5) | IVY_CURL_PITCH_BASE;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
        if (actor->sub.pitch_offset.s >= 0) {
            actor->state.s.lo.b.sub_state = 4;
        }
        break;
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
    ivy_tendril_attach_to_parent((IvyAttachWork *)actor, 0);
}

void ivy_tendril_flinch(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->state.s.lo.b.sub_state == 0) {
        actor->state.s.lo.b.sub_state = 1U;
        actor->anim_cmd = (s32) (((actor_rand_u8() & 7) << 16) + IVY_ANIM_CMD_FLINCH);
        actor->sub.pitch_offset.s = 0;
        actor->sub.yaw_offset.u = actor->sub.base_yaw_offset;
    }
    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL) != 0) {
        actor->state.s.sub.s = 2;
        actor->state.s.lo.pair_s = 0;
    }
    ivy_tendril_attach_to_parent((IvyAttachWork *)actor, 0);
}

void ivy_tendril_begin_fade(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    actor->sub.fade_active.s = 1;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
    actor->sub.ambush_flag &= BIT_MASK_7;
    if (actor->sub.is_downed.u == 0) {
        actor->state.s.sub.s = 2;
    } else {
        actor->state.s.sub.s = 8;
    }
    actor->state.s.lo.pair_s = 0;
}

void ivy_tendril_extend_upright(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    IvyTendrilSub *ctrl = &actor->sub;

    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
    ctrl->pitch_offset.s = ANGLE_90;
    ivy_tendril_attach_to_parent((IvyAttachWork *)actor, 0);
}

void ivy_tendril_downed(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    u8 ambush_flag;

    if (actor->state.s.lo.b.sub_state == 0) {
        actor->state.s.lo.b.sub_state = 1U;
        actor->sub.is_downed.s = 1;
        actor->sub.pitch_offset.s = ANGLE_90;
        actor->anim_cmd = (s32) ((actor_rand_u8() & 7) << 16);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
        ambush_flag = actor->sub.ambush_flag;
        if ((ambush_flag == 1) && (actor->sub.fade_active.u == 0)) {
            actor->state.word = IVY_RTN_CORPSE_AMBUSH;
            actor->sub.attack_cooldown.s = 0;
            actor->downed_flag = ambush_flag;
        }
    }
    ivy_tendril_attach_to_parent((IvyAttachWork *)actor, 0);
}

void ivy_tendril_shaft_update(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->state.s.lo.b.sub_state == 0) {
        ivy_tendril_shaft_idle(actor, anim_data, anim_work);
    } else {
        ivy_tendril_shaft_attack(actor, anim_data, anim_work);
    }
    actor->sub.saved_sub_state = actor->state.s.lo.b.sub_state;
    actor->sub.saved_step = actor->state.s.lo.b.step;
    if ((actor->trigger_flag == 1) || (((GameStateRoomEventU16 *)g_game_state)->room_event_flags & IVY_ROOM_EVT_SHAFT_BURN)) {
        actor->hp = -1;
        actor->state.word = IVY_RTN_SHAFT_BURN_DIE;
    }
}

void ivy_tendril_shaft_idle(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    s32 rand_val;

    if (actor->state.s.lo.b.step == 0) {
        actor->state.s.lo.b.step = 1U;
        rand_val = actor_rand_u8();
        actor->anim_cmd = (s32) ((((rand_val & 1) + 1) << 24) + ((actor_rand_u8() & BIT_MASK_4) << 16) + IVY_ANIM_FLAGS_NORMAL);
    }
    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL) != 0) {
        actor->anim_cmd = (s32) ((((actor_rand_u8() & 1) + 1) << 24) + IVY_ANIM_FLAGS_NORMAL);
    }
    if ((actor->type_info.flags != IVY_TYPE_SHAFT_INVINCIBLE) && (actor->sub.attack_cooldown.u == 0) && (actor->dist_to_player < IVY_SHAFT_ATTACK_RANGE_U)) {
        actor->state.s.lo.pair_s = IVY_SUB_STATE_ATTACK_PACKED;
    }
}

void ivy_tendril_shaft_attack(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->state.s.lo.b.step == 0) {
        actor->state.s.lo.b.step = 1U;
        actor->anim_cmd = IVY_ANIM_CMD_LASH;
        actor->rot_y = ANGLE_90;
        actor->sub.hit_landed.u = 0U;
    }
    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL) != 0) {
        actor->state.s.lo.pair_s = 0;
        actor->sub.attack_cooldown.s = (s8) ((actor_rand_u8() & BIT_MASK_4) + IVY_ATTACK_COOLDOWN_BASE);
        actor->rot_y = ANGLE_180;
    }
    actor_trigger_anim_sfx(actor);
    if ((*F5_PTR_GET(actor->anim_event_ptr, s32) & IVY_ANIM_EVT_HITBOX) && (actor->sub.hit_landed.u == 0)) {
        actor->sub.hit_landed.u = ivy_tendril_check_attack_hit(actor, 1);
    }
}

void ivy_tendril_parent_die(IvyTendrilActor *actor) {
    F5_FPTR_GET(k_ivy_tendril_parent_die_tbl[actor->state.s.sub.u], IvyTendrilStateFn)();
}

void ivy_tendril_collapse(IvyCollapseWork *work, s32 anim_data, s32 anim_work) {

    s32 v;

    switch (work->state.b.b2) {
    case IVY_COLLAPSE_INIT:
        work->state.b.b2 = 1;
        work->pitch_step = (actor_rand_u8() & 1) ? IVY_COLLAPSE_ANG_STEP : -IVY_COLLAPSE_ANG_STEP;
        work->yaw_offset = work->base_yaw_offset;
        work->anim_cmd = (work->tendril_idx << 19) + IVY_ANIM_CMD_SWAY_SLOW;
    case IVY_COLLAPSE_SWING_OUT:
        work->pitch_offset += work->pitch_step;
        v = work->pitch_offset;
        work->yaw_offset += IVY_COLLAPSE_ANG_STEP;
        if (v < 0) {
            v = -v;
        }
        if (v >= ANGLE_90) {
            work->state.b.b2 = 2;
            work->pitch_step = (work->pitch_step > 0) ? 8 : -8;
        }
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_HALF);
        break;
    case IVY_COLLAPSE_DROP_TIP:
        work->yaw_offset -= 8;
        work->pitch_offset -= work->pitch_step;
        if (F5_PTR_GET(work->parts_work, IvyCollapseParts)->tip_world_y >= F5_PTR_GET(work->parent_actor, IvyCollapseWork)->floor_y) {
            work->state.b.b2 = 3;
            work->pitch_step = (actor_rand_u8() & 7) + IVY_COLLAPSE_PITCH_BASE;
        }
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_HALF);
        break;
    case IVY_COLLAPSE_SETTLE_ANIM:
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_HALF) != 0) {
            work->state.b.b2 = 4;
            work->anim_cmd = (work->tendril_idx << 16) + IVY_ANIM_CMD_SETTLE_SLOW;
        }
        break;
    case IVY_COLLAPSE_END_CHECK:
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_HALF) != 0) {
            if (work->ambush_flag == 1 && work->fade_active == 0) {
                work->state.b.b1 = 2;
                work->state.h.h2 = 0;
                work->attack_cooldown = 0;
                work->lash_charges = 2;
            } else {
                work->state.b.b2 = 5;
            }
        }
        break;
    case IVY_COLLAPSE_IDLE:
        break;
    }
    ivy_tendril_attach_to_parent((IvyAttachWork *)work, 0);
}

void ivy_tendril_drop_to_floor(IvyDropWork *work, s32 anim_data, s32 anim_work) {

    switch (work->sub_state) {
    case IVY_DROP_INIT:
        work->sub_state = 1;
        work->yaw_offset = work->base_yaw_offset + ANGLE_90;
        work->pitch_offset = (actor_rand_u8() & 1) ? ANGLE_90 : -ANGLE_90;
        work->vel_y = IVY_DROP_GRAVITY;
        work->anim_cmd = ((actor_rand_u8() & 7) << 16) + IVY_ANIM_CMD_FLINCH;
        ivy_tendril_spawn_esp((IvyEspActor *)work, 0, 1);
    case IVY_DROP_FALL:
        work->pos_y += work->vel_y;
        work->vel_y += IVY_DROP_GRAVITY;
        if (work->pos_y >= work->floor_y) {
            work->sub_state = 2;
            work->pos_y = work->floor_y;
            work->anim_cmd = ((actor_rand_u8() & BIT_MASK_5) << 16) + IVY_ANIM_CMD_FLOOR_WRITHE;
        }
        break;
    }
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
}

void ivy_tendril_corpse_ambush(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {
    u8 cmd_id;
    IvyParentCtrl *parent_ctrl = &F5_PTR_GET(actor->parent_actor, IvyParentWork)->ctrl;
    if (actor->state.s.lo.b.sub_state < 2U) {
        F5_FPTR_GET(k_ivy_tendril_corpse_ambush_tbl[actor->state.s.lo.b.sub_state], k_ivy_tendril_corpse_ambush_tbl_PcFn)(actor, anim_data, anim_work);
    }
    if (actor->sub.is_downed.u != 0) {
        cmd_id = parent_ctrl->command_id;
        if (cmd_id == 7) {
            ivy_tendril_begin_fade(actor, anim_data, anim_work);
            actor->state.s.main.s = RE2_ROUTINE_MOVE;
            return;
        }
        if (cmd_id == IVY_CMD_FORCE_BURN) {
            ivy_tendril_begin_fade(actor, anim_data, anim_work);
            actor->state.s.sub.s = 4;
            actor->state.s.lo.pair_u = 0;
        }
    }
    ivy_tendril_attach_to_parent((IvyAttachWork *)actor, 0);
}

void ivy_tendril_corpse_wait(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    u16 timer;
    IvyParentCtrl *parent_ctrl;
    u8 step;

    step = actor->state.s.lo.b.step;
    parent_ctrl = &F5_PTR_GET(actor->parent_actor, IvyParentWork)->ctrl;
    switch (step) {
    case IVY_CORPSE_WAIT_INIT:
        actor->state.s.lo.b.step = 1U;
        actor->timer_a.u = (u16) ((actor_rand_u8() & BIT_MASK_5) + IVY_ATTACK_COOLDOWN_BASE);

    case IVY_CORPSE_WAIT_COUNTDOWN:
        timer = actor->timer_a.u - 1;
        actor->timer_a.u = timer;
        if ((timer << 16) == 0) {
            actor->state.s.lo.b.step = 2U;
            actor->anim_cmd = IVY_ANIM_CMD_CORPSE_TWITCH;
        }
        break;
    case IVY_CORPSE_WAIT_TWITCH:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL) != 0) {
            actor->state.s.lo.b.step = 0U;
        }
        break;
    }
    if (((parent_ctrl->target_partner != 0) && ((u32) (actor->dist_to_partner & IVY_DIST_VALUE_MASK) < IVY_CORPSE_AMBUSH_RANGE_U)) || ((parent_ctrl->target_partner == 0) && (actor->dist_to_player < IVY_CORPSE_AMBUSH_RANGE_U))) {
        if (actor->sub.attack_cooldown.u == 0) {
            actor->state.s.lo.pair_s = IVY_SUB_STATE_ATTACK_PACKED;
        }
    }
}

typedef struct {
    u8 pad00[6];
    union {
        s16 sub_word;
        struct {
            u8 sub_state;
            u8 step;
        } bytes;
    } state_lo;
    u8 pad08[0x1E0];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 frame;
            u8 flags;
            u8 mode;
        } bytes;
    } anim_cmd;
    u8 pad1EC[8];
    u16 saved_yaw;
    s16 saved_pitch;
    u8 pad1F8[0x0E];
    s8 swing_steps;
    s8 anim_done_flag;
    u8 pad208[0x0C];
    F5_PTR_CELL(s32) anim_event_ptr;
    u8 pad218[0xA4];
    u16 yaw_offset;
    s8 lash_cooldown;
    u8 pad2BF[3];
    union {
        s16 s;
        u16 u;
    } pitch_offset;
    u8 pad2C4;
    u8 hit_landed;
    u8 pad2C6[5];
    u8 lash_charges;
} IvyTendrilLashWork;

void ivy_tendril_corpse_lash(IvyTendrilLashWork *work, s32 anim_data, s32 anim_work) {

    s32 tmp;

    switch (work->state_lo.bytes.step) {
    case IVY_CORPSE_LASH_INIT:
        work->state_lo.bytes.step = 1;
        work->anim_cmd.word = IVY_ANIM_CMD_LASH;
        work->swing_steps = 0;
        work->anim_done_flag = 0;
        work->hit_landed = 0;
        work->saved_yaw = work->yaw_offset;
        work->saved_pitch = work->pitch_offset.s;
        work->pitch_offset.s &= ANGLE_MASK;
    case IVY_CORPSE_LASH_SWING: {
        s16 diff;
        s32 abs_diff;
        u16 cur = work->pitch_offset.u;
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
            work->pitch_offset.s = out;
            work->swing_steps += 1;
        }
    }
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
        actor_trigger_anim_sfx(work);
        tmp = *F5_PTR_GET(work->anim_event_ptr, s32);
        if ((tmp & IVY_ANIM_EVT_HITBOX) && (work->hit_landed == 0)) {
            work->hit_landed = ivy_tendril_check_attack_hit((IvyTendrilActor *)work, 5);
        }
        if (tmp & IVY_ANIM_EVT_REVERSE_PITCH) {
            work->state_lo.bytes.step = 2;
        }
        break;
    case IVY_CORPSE_LASH_RETURN:
        if ((work->anim_done_flag == 0) && (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL) != 0)) {
            work->anim_done_flag = 1;
        }
        if (work->swing_steps != 0) {
            work->pitch_offset.s += (work->saved_pitch > 0) ? -ANGLE_22_5 : ANGLE_22_5;
            work->swing_steps -= 1;
        } else {
            work->state_lo.bytes.step = 3;
            work->anim_cmd.word = IVY_ANIM_CMD_CORPSE_TWITCH;
            work->pitch_offset.s = work->saved_pitch;
        }
        break;
    case IVY_CORPSE_LASH_RECOVER:
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_NORMAL);
        if (work->anim_cmd.bytes.flags == 0) {
            u8 val = (work->hit_landed != 0) ? 0 : (work->lash_charges - 1);
            work->lash_charges = val;
            if (val != 0) {
                work->state_lo.sub_word = 0;
                work->lash_cooldown = IVY_CORPSE_LASH_COOLDOWN;
            } else {
                work->state_lo.sub_word = IVY_SUB_STATE_DONE_PACKED;
            }
        }
        break;
    }
}

void ivy_tendril_rise_up(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    s16 pitch;
    u8 sub_state;
    IvyTendrilSub *sub;

    sub_state = actor->state.s.lo.b.sub_state;
    sub = &actor->sub;
    switch (sub_state) {
    case IVY_RISE_INIT:
        actor->state.s.lo.b.sub_state = 1U;
        sub->pitch_offset.u = IVY_ANGLE_90_U;
        actor->anim_cmd = (s32) ((actor->sub.tendril_idx << 19) + IVY_ANIM_FLAGS_SLOW_BLEND);
    case IVY_RISE_UNPITCH:
        pitch = sub->pitch_offset.s - IVY_RISE_PITCH_STEP;
        sub->pitch_offset.s = pitch;
        if (pitch < 0) {
            sub->pitch_offset.u = 0U;
            actor->state.word = RE2_RTN_MOVE_0;
        }
        break;
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_HALF);
    ivy_tendril_attach_to_parent((IvyAttachWork *)actor, 0);
}

void ivy_tendril_burn_shrink(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    u32 i;
    IvyTendrilPart *p;

    switch (actor->state.s.lo.b.sub_state) {
    case IVY_BURN_INIT:
        actor->state.s.lo.b.sub_state = 1;
        actor->burn_scale = FX_ONE;
        actor->flags |= IVY_BE_FLAG_BURN_SCALE;
        for (i = 0; i < 3U; i++) {
            p = &F5_PTR_GET(actor->parts, IvyTendrilPart)[i];
            p->tint_rgb = IVY_TINT_RGB_CHARRED;
        }
        ivy_tendril_spawn_esp((IvyEspActor *)actor, 0, 2);
        if (actor->sub.is_downed.u == 0) {
            actor->anim_cmd = ((actor_rand_u8() & 7) << 16) + IVY_ANIM_CMD_FLINCH;
        }
    case IVY_BURN_SHRINK:
        actor->burn_scale -= IVY_BURN_SCALE_STEP;
        if (actor->burn_scale < IVY_BURN_SCALE_MIN) {
            actor->state.s.lo.b.sub_state = 2;
            actor->burn_scale = IVY_BURN_SCALE_MIN;
            for (i = 0; i < 3U; i++) {
                p = &F5_PTR_GET(actor->parts, IvyTendrilPart)[i];
                p->burn_rot_x = 0;
                p->burn_rot_y = 0;
                p->burn_timer = IVY_BURN_PART_TIMER;
                p->burn_scale_x = IVY_BURN_PART_SCALE;
                p->burn_scale_y = IVY_BURN_PART_SCALE;
                p->flags |= IVY_PART_FLAG_BURNT;
            }
        }
        if (actor->sub.is_downed.u == 0) {
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_HALF);
        }
        break;
    case IVY_BURN_DONE:
        break;
    }
    ivy_tendril_attach_to_parent((IvyAttachWork *)actor, 0);
}

void ivy_tendril_dissolve(IvyTendrilActor *actor) {

    u32 part_idx;
    IvyTendrilPart *p;

    if (actor->state.s.lo.b.sub_state == 0) {
        actor->state.s.lo.b.sub_state = 1U;
        actor->sub.is_dissolved.s = 1;
        for (part_idx = 0; part_idx < 3U; part_idx++) {
            p = &F5_PTR_GET(actor->parts, IvyTendrilPart)[part_idx];
            p->tint_rgb = IVY_TINT_RGB_DISSOLVED;
            ivy_tendril_spawn_esp((IvyEspActor *)actor, part_idx & BYTE_MASK, 0);
        }
    }
}

void ivy_tendril_shaft_damage(IvyTendrilActor *actor) {
    if (actor->sub.is_shaft_tendril != 0) {
        F5_FPTR_GET(k_ivy_tendril_shaft_dmg_tbl[actor->state.s.sub.u - 1], IvyTendrilStateFn)();
    }
}

void ivy_tendril_shaft_hit_resist(IvyShaftResistWork *work, s32 anim_data, s32 anim_work) {
    s32 a;
    s32 b;

    if ((u32)g_ivy_tendril_shaft_resist_cnt < 4U) {
        g_ivy_tendril_shaft_resist_cnt += 1;
    } else {
        bitflag_set(&g_room_flags, IVY_ROOM_FLAG_SHAFT_RESIST);
    }
    work->hp = 1;
    a = work->saved_sub_state << 8;
    b = work->saved_step + IVY_SUB_SHAFT_PACKED;
    work->state_word = (a + b) + RE2_RTN_MOVE_0;
    ivy_tendril_shaft_update((IvyTendrilActor *)work, anim_data, anim_work);
}

void ivy_tendril_shaft_burn_die(IvyTendrilActor *actor, s32 anim_data, s32 anim_work) {

    s32 s0;
    u32 i;

    if (actor->state.s.lo.b.sub_state == 0) {
        actor->state.s.lo.b.sub_state = 1;
        actor->burn_scale = FX_ONE;
        actor->flags |= IVY_BE_FLAG_BURN_SCALE;
        s0 = actor_rand_u8();
        actor->anim_cmd = (((s0 & 1) + 5) << 24) + ((actor_rand_u8() & 7) << 16) + IVY_ANIM_FLAGS_NORMAL;
        actor->timer_a.s = 1;
        actor->rot_y = ANGLE_180;
        actor_set_defeated_flag(actor);
        if (!(((GameStateRoomEventU16 *)g_game_state)->room_event_flags & IVY_ROOM_EVT_SHAFT_BURN)) {
            sndmgr_queue_actor_sfx(8, actor);
        }
        ((GameStateRoomEventU16 *)g_game_state)->room_event_flags |= IVY_ROOM_EVT_SHAFT_BURN;
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), IVY_ANIM_SPEED_HALF);
    if (--actor->timer_a.s == 0) {
        actor->flags &= ~IVY_BE_FLAG_BURN_SCALE;
        for (i = 0; i < 3U; i++) {
            ivy_tendril_spawn_esp((IvyEspActor *)actor, i & BYTE_MASK, (actor->burn_scale >= IVY_BURN_ESP_SCALE_THRESH) ? 4 : 5);
        }
        actor->timer_a.s = IVY_BURN_ESP_INTERVAL;
        actor->flags |= IVY_BE_FLAG_BURN_SCALE;
    }
    ivy_tendril_fade_part_tint(actor);
    if ((actor->burn_scale -= IVY_BURN_SCALE_STEP) < 0) {
        actor->burn_scale = 0;
        actor->state.word = IVY_RTN_DESPAWN;
        actor->type_info.flags |= IVY_TYPE_FLAG_NO_TARGET;
    }
}

void ivy_tendril_event_noop(void) {

}

void ivy_tendril_despawn(IvyTendrilActor *actor) {
    actor->type_info.flags = (u16) (actor->type_info.flags | IVY_TYPE_FLAG_DESPAWN);
}

IvyTendrilPart *ivy_tendril_get_part_pos(IvyTendrilActor *actor, SVECTOR *out_pos, s32 part_idx) {
    IvyTendrilPart *part;

    part = &F5_PTR_GET(actor->parts, IvyTendrilPart)[part_idx];
    out_pos->x = part->world_x.half.lo;
    out_pos->y = part->world_y.half.lo;
    out_pos->z = part->world_z.half.lo;
    return part;
}

void ivy_tendril_attach_to_parent(IvyAttachWork *work, s32 add_part_rot) {
    SVECTOR v1;
    SVECTOR v2;
    MATRIX mat;
    IvyAttachWork *parent;
    IvyAttachPart *part;

    parent = F5_PTR_GET(work->parent_actor, IvyAttachWork);
    part = (IvyAttachPart *)ivy_tendril_get_part_pos((IvyTendrilActor *)parent, &v1, work->parent_bone_idx - 1);
    work->pos_x = v1.x;
    work->pos_y = v1.y;
    work->pos_z = v1.z;
    v1.x = parent->rot_x + part->rot_x;
    v1.y = parent->rot_y + part->rot_y;
    v1.z = parent->rot_z + part->rot_z;
    gte_rot_matrix_yxz(&v1, &mat);
    v2.x = work->attach_off_x;
    v2.y = work->attach_off_y;
    v2.z = work->attach_off_z;
    gte_apply_matrix_sv_asm(&mat, &v2, &v1);
    work->rot_x = parent->rot_x;
    work->rot_y = parent->rot_y + work->yaw_offset;
    work->rot_z = parent->rot_z + work->pitch_offset;
    if (add_part_rot != 0) {
        work->rot_x += part->rot_x;
        work->rot_y += part->rot_y;
        work->rot_z += part->rot_z;
    }
}

s32 ivy_tendril_hit_target(IvyTendrilActor *actor, s32 target_partner, s16 damage) {

    IvyTargetActor *s0;
    s32 i;
    s32 v1;

    if (target_partner != 0) {
        s0 = F5_PTR_GET(((GameStateHitTarget *)g_game_state)->partner_actor, IvyTargetActor);
    } else {
        s0 = (IvyTargetActor *)g_player_actor;
    }
    for (i = 1; i < 3; i++) {
        IvyTendrilPart *p = &F5_PTR_GET(actor->parts, IvyTendrilPart)[i];
        if (s0->hp >= 0 &&
            actor_within_xz_dist(&s0->pos_x, &p->world_x, IVY_HIT_XZ_RADIUS) != 0 &&
            actor->floor_id == s0->floor_id) {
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
                ((GameStateHitTarget *)g_game_state)->room_event_flags |= IVY_ROOM_EVT_DANGER_HIT;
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
    if (((GameStateStatusFlags *)g_game_state)->status_flags & IVY_STATUS_PARTNER_ACTIVE) {
        ret = ivy_tendril_hit_target(actor, 1, damage);
        if (ret != 0) {
            return ret;
        }
    }
    return 0;
}

s32 ivy_tendril_apply_hit_stagger(IvyTargetActor *target, s32 hit_dir) {
    target->routine_1 = (s8) hit_dir;
    target->routine_0 = RE2_ROUTINE_DAMAGE;
    target->routine_2 = 0;
    target->routine_3 = 0;
    target->invuln_timer = (u8) (target->invuln_timer | IVY_INVULN_LOCK_BIT);
    pad_rumble_add_small(3, 0);
    pad_rumble_add_large(4, IVY_HIT_RUMBLE_POWER, 3);
}

void ivy_tendril_apply_kill(IvyTargetActor *target) {
    target->routine_0 = RE2_ROUTINE_DEAD;
    target->routine_1 = 0;
    target->routine_2 = 0;
    target->routine_3 = 0;
}

void ivy_tendril_set_command(IvyTendrilActor *actor, s32 cmd, void *parent_ctrl) {
    if (!(cmd & IVY_CMD_PARENT_DIE_BIT)) {
        actor->state.s.sub.s = cmd;
        actor->state.s.lo.pair_s = 0;
        return;
    }
    actor->state.word = (s32) (((cmd & BIT_MASK_4) << 16) + RE2_RTN_DAMAGE_0);
}

void ivy_tendril_fade_part_tint(IvyTendrilActor *actor) {
    s32 tint;
    s32 g_ch;
    s32 r_ch;
    s32 unused_ch;
    s32 b_ch;
    u32 part_idx;
    IvyTendrilPart *part;

    for (part_idx = 0; part_idx < 3U; part_idx++) {
        part = &F5_PTR_GET(actor->parts, IvyTendrilPart)[part_idx];
        tint = part->tint_rgb;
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
        part->tint_rgb = (s32) (b_ch | g_ch | r_ch);
    }
}

void ivy_tendril_spawn_esp(IvyEspActor *actor, u8 part_idx, u8 esp_idx) {
    SVECTOR vec;
    IvyEspDef *e = &k_ivy_tendril_esp_def_tbl[esp_idx];
    s32 rot = actor->rot_y;
    void *ptr = &F5_PTR_GET(actor->parts_work, IvyPartMtx)[part_idx].world_mtx;

    vec.x = 0;
    vec.y = 0;
    vec.z = 0;
    esp_spawn_basic((e->esp_id << 24) | (e->esp_type << 16) | e->esp_param, rot, ptr, &vec);
}

s32 ivy_tendril_register_mesh(IvyTendrilActor *actor, s32 heap_cursor) {
    return F5_PTR_ADDR(skin_alloc_joint_blend_bufs(actor, F5_PTR_GET(actor->parts, IvyTendrilPart), &g_ivy_tendril_skin_joint_1, skin_alloc_joint_blend_bufs(actor, F5_PTR_GET(actor->parts, IvyTendrilPart), &g_ivy_tendril_skin_joint_0, F5_PTR(void, heap_cursor))));
}

void ivy_tendril_draw_mesh(IvyTendrilActor *actor) {
    IvyTendrilPart *parts;

    if (actor->sub.is_dissolved.u == 0) {
        parts = F5_PTR_GET(actor->parts, IvyTendrilPart);
        skin_blend_joint_vertices(actor, parts, &g_ivy_tendril_skin_joint_0);
        skin_blend_joint_vertices(actor, parts, &g_ivy_tendril_skin_joint_1);
        skin_submit_root_part_dl(actor);
    }
}
