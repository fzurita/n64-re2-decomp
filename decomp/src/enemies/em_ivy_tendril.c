/* enemies/em_ivy_tendril.c (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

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
    s32 *anim_event_ptr;
    u8 pad218[0x1C];
    IvyTendrilPart *parts;
    u8 pad238[0x18];
    IvyParentWork *parent_actor;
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
    IvyParentWork *parent_actor;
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
    IvyBonePart *parts_work;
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
    void (*render_cb)(void *);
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
    IvyTargetActor *partner_actor;
} GameStatePartnerPtrU8;
typedef struct {
    u8 pad[0x19D3C];
    IvyTargetActor *partner_actor;
} GameStatePartnerPtrS32;
typedef struct {
    u8 pad0[0x19D3C];
    IvyTargetActor *partner_actor;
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
    IvyCollapseParts *parts_work;
    u8 pad238[0x18];
    IvyCollapseWork *parent_actor;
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
    s16 pad;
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
    IvyAttachWork *parent_actor;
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
    IvyTargetActor *partner_actor;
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
    IvyPartMtx *parts_work;
} IvyEspActor;

extern void (*k_ivy_tendril_main_state_tbl[])(IvyTendrilWork *, s32, s32);
extern s32 g_ivy_tendril_shaft_resist_cnt;
typedef s32 (*IvyTendrilStateFn)();

extern IvyTendrilStateFn k_ivy_tendril_move_state_tbl[];
extern void (*k_ivy_tendril_lash_state_tbl[])(void *);
extern IvyTendrilStateFn k_ivy_tendril_parent_die_tbl[];
extern void (*k_ivy_tendril_corpse_ambush_tbl[])(void *, s32, s32);
extern IvyTendrilStateFn k_ivy_tendril_shaft_dmg_tbl[];
extern u8 g_game_state[];
extern u8 g_player_actor[];
extern u32 actor_rand_u8(void);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern s32 g_room_flags;
extern IvyEspDef k_ivy_tendril_esp_def_tbl[];
extern s32 g_ivy_tendril_skin_joint_0;
extern s32 g_ivy_tendril_skin_joint_1;

extern void col_resolve_actor_all(IvyTendrilWork *);
extern void col_check_actor_bg(IvyTendrilWork *, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s32 actor_calc_turn_step_xz();
extern s32 actor_trigger_anim_sfx();
extern s32 actor_atan2_xz();
extern s32 bitflag_set();
extern s32 actor_set_defeated_flag();
extern s32 sndmgr_queue_actor_sfx();
extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);
extern s32 actor_within_xz_dist();
extern s32 actor_same_facing_hemi();
extern s32 pl_apply_damage();
extern s32 partner_ai_apply_damage();
extern s32 pad_rumble_add_small();
extern s32 pad_rumble_add_large();
extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
extern s32 skin_alloc_joint_blend_bufs();
extern s32 skin_blend_joint_vertices();
extern s32 skin_submit_root_part_dl();
void ivy_tendril_master_noop(void);
void ivy_tendril_move_dispatch(IvyTendrilActor *arg0);
void ivy_tendril_return_to_idle(IvyTendrilActor *arg0);
void ivy_tendril_shaft_idle(IvyTendrilActor *arg0, s32 arg1, s32 arg2);
void ivy_tendril_shaft_attack(IvyTendrilActor *arg0, s32 arg1, s32 arg2);
void ivy_tendril_attach_to_parent(IvyAttachWork *arg0, s32 arg1);
s32 ivy_tendril_check_attack_hit(IvyTendrilActor *arg0, s16 arg1);
s32 ivy_tendril_apply_hit_stagger(IvyTargetActor *arg0, s32 arg1);
void ivy_tendril_apply_kill(IvyTargetActor *arg0);
void ivy_tendril_set_command(IvyTendrilActor *arg0, s32 arg1, void *arg2);
void ivy_tendril_fade_part_tint(IvyTendrilActor *arg0);
void ivy_tendril_spawn_esp(IvyEspActor *arg0, u8 arg1, u8 arg2);
s32 ivy_tendril_register_mesh(IvyTendrilActor *arg0, s32 arg1);
void ivy_tendril_draw_mesh(IvyTendrilActor *arg0);

void ivy_tendril_update(IvyTendrilWork *arg0) {

    if (!(((GameStateFlags *)g_game_state)->event_flags & 0x20000000)) {
        if (arg0->invuln_timer & 0x7F) {
            arg0->invuln_timer--;
        }
        if (arg0->attack_cooldown != 0) {
            arg0->attack_cooldown--;
        }
        k_ivy_tendril_main_state_tbl[arg0->routine_0](arg0, arg0->anim_data_ptr, arg0->anim_work_ptr);
        if (arg0->is_shaft_tendril == 0) {
            IvyParentCtrl *p = &arg0->parent_actor->ctrl;
            if (arg0->fade_active != 0 && p->fade_trigger != 0) {
                ivy_tendril_fade_part_tint((IvyTendrilActor *)arg0);
            }
        }
        col_resolve_actor_all(arg0);
        col_check_actor_bg(arg0, 0x400);
    }
}

void ivy_tendril_render_cb(void *arg0) {
    ivy_tendril_draw_mesh((IvyTendrilActor *)arg0);
}

void ivy_tendril_init(IvyTendrilInitWork *arg0) {


    u32 i;
    IvyBonePart *p;

    arg0->state.w = 0x01000000;
    arg0->hp = -1;
    arg0->part_count_flag = 1;
    arg0->shadow_flag = 0;
    arg0->hit_dir_flags = 0;
    arg0->hit_param_1 = 0;
    arg0->hit_param_0 = 0;
    arg0->attack_cooldown = 0;
    arg0->pitch_offset = 0;
    arg0->state_flag_0 = 0;
    arg0->hit_landed = 0;
    arg0->fade_active = 0;
    arg0->is_downed = 0;
    arg0->flags |= 0x44A;
    for (i = 1; i < 3; i++) {
        p = &arg0->parts_work[i];
        p->flags |= 0x8000;
    }
    arg0->target_mask = 1;
    arg0->col_y_off = -0x1F4;
    arg0->col_height_a = 0x1F4;
    arg0->col_height_b = 0x1F4;
    arg0->col_half_height = 0x1F4;
    arg0->col_off_x = 0x1F4;
    arg0->col_off_z = 0x1F4;
    arg0->col_radius_x = 0;
    arg0->col_radius_z = 0;
    arg0->hit_radius_bonus = 0x4B0;
    arg0->anim_cmd = ((actor_rand_u8() & 0xF) << 16) + 0x700;
    arg0->type_flags |= 0x2000;
    if ((arg0->type_flags & 0xFF) == 0) {
        shadow_alloc_slot(arg0->shadow_work, 0, 0x320190, 0, &p->world_pos_x);
        ((GameStateMeshAlloc *)g_game_state)->heap_cursor = ivy_tendril_register_mesh((IvyTendrilActor *)arg0, ((GameStateMeshAlloc *)g_game_state)->heap_cursor);
        g_ivy_tendril_shaft_resist_cnt = 0;
        arg0->flags |= 0x80400;
        arg0->type_flags |= 0x4000;
        return;
    }
    p = arg0->parts_work;
    p->flags |= 0x4000;
    arg0->render_cb = ivy_tendril_render_cb;
    arg0->is_shaft_tendril = 0;
    arg0->is_dissolved = 0;
    if ((arg0->type_flags & 0xFF) < 0x20U) {
        arg0->type_flags |= 0x4000;
        arg0->base_yaw_offset = arg0->rot_y = (actor_rand_u8() & 0xFF) * 2;
        ivy_tendril_attach_to_parent(arg0, 0);
        return;
    }
    arg0->rot_x = 0x400;
    arg0->state.b.b1 = 9;
    arg0->is_shaft_tendril = 1;
    arg0->flags |= 0x18010000;
    shadow_alloc_slot(arg0->shadow_work, 0, 0x320190, 0, &p->world_pos_x);
    if (arg0->type_flags == 0x2021) {
        arg0->hp = -1;
    } else {
        arg0->hp = 1;
        arg0->rot_y = 0x800;
    }
}

void ivy_tendril_move(IvyTendrilActor *arg0) {
    if (arg0->type_info.bytes.lo == 0) {
        ivy_tendril_master_noop();
        return;
    }
    ivy_tendril_move_dispatch(arg0);
}

void ivy_tendril_master_noop(void) {

}

void ivy_tendril_move_dispatch(IvyTendrilActor *arg0) {
    s32 temp_a1;
    u8 temp_a0;
    IvyParentCtrl *temp_a2;

    k_ivy_tendril_move_state_tbl[arg0->state.s.sub.u]();
    if ((arg0->sub.is_shaft_tendril == 0) && (temp_a2 = &arg0->parent_actor->ctrl, temp_a0 = temp_a2->command_id, (temp_a0 != 0)) && (temp_a1 = ((temp_a0 & 0x7F) - 1) & 0xFF, (arg0->state.s.sub.u != temp_a1))) {
        if (temp_a0 & 0x80) {
            if (temp_a2->command_mask != arg0->sub.tendril_idx) {
                return;
            }
            goto apply_command;
        }
        if (arg0->sub.side_mask & temp_a2->command_mask) {
apply_command:
            ivy_tendril_set_command(arg0, temp_a1, temp_a2);
        }
    }
}

void ivy_tendril_idle_sway(IvyTendrilActor *arg0, s32 arg1, s32 arg2) {

    if (arg0->state.s.lo.b.sub_state == 0) {
        arg0->state.s.lo.b.sub_state = 1;
        arg0->sub.pitch_offset.s = 0;
        arg0->sub.yaw_offset.u = arg0->sub.base_yaw_offset;
        arg0->anim_cmd = (arg0->state.s.sub.u << 24) + ((arg0->sub.tendril_idx << (arg0->state.s.sub.u + 2)) << 16) + 0x700;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    ivy_tendril_attach_to_parent((IvyAttachWork *)arg0, 0);
}

void ivy_tendril_lash_attack(IvyTendrilActor *arg0) {

    IvyTargetActor *p;
    k_ivy_tendril_lash_state_tbl[arg0->state.s.lo.b.sub_state](arg0);
    if (arg0->parent_actor->ctrl.target_partner != 0) {
        p = ((GameStatePartnerPtrU8 *)g_game_state)->partner_actor;
    } else {
        p = (IvyTargetActor *)g_player_actor;
    }
    if (p->invuln_timer & 0x80) {
        arg0->sub.hit_landed.s = 1;
    }
    ivy_tendril_attach_to_parent((IvyAttachWork *)arg0, 0);
}

void ivy_tendril_lash_delay(IvyTendrilActor *arg0, s32 arg1, s32 arg2) {

    s32 r;
    arg0->state.s.lo.b.sub_state = (u8) (arg0->state.s.lo.b.sub_state + 1);
    r = (actor_rand_u8() & 3) + 1;
    arg0->timer_a.s = (s16) ((arg0->sub.tendril_idx * 2) + r);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
}

void ivy_tendril_lash_aim(IvyTendrilActor *arg0, s32 arg1, s32 arg2) {

    IvyTargetActor *var_s1;
    u16 temp_v0;
    u16 temp_v1;
    IvyParentWork *temp_a0;

    temp_v0 = arg0->timer_a.u - 1;
    arg0->timer_a.u = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        arg0->anim_cmd = 0x04000700;
        temp_a0 = arg0->parent_actor;
        arg0->sub.hit_landed.s = 0;
        arg0->state.s.lo.b.sub_state += 1;
        if (temp_a0->ctrl.target_partner != 0) {
            var_s1 = ((GameStatePartnerPtrS32 *)g_game_state)->partner_actor;
        } else {
            var_s1 = (IvyTargetActor *)g_player_actor;
        }
        temp_v1 = temp_a0->rot_y;
        arg0->aim_yaw.u = temp_v1;
        if (arg0->sub.side_mask == 3) {
            s32 r = actor_rand_u8() & 1;
            s32 cur = arg0->aim_yaw.u + 0x400;
            arg0->aim_yaw.u = cur + (r << 0xB);
        } else {
            s32 ang = (s16) temp_v1;
            if (arg0->sub.side_mask & 2) {
                arg0->aim_yaw.s = ang + 0x400;
            } else {
                arg0->aim_yaw.s = ang - 0x400;
            }
        }
        arg0->aim_yaw.u += actor_calc_turn_step_xz(arg0, var_s1->pos_x.full, var_s1->pos_z.full, 0x100);
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
}

void ivy_tendril_lash_swing(IvyTendrilActor *arg0, s32 arg1, s32 arg2) {

    s32 temp_s1;
    s32 temp_s2;

    arg0->sub.yaw_offset.s = (s16) (arg0->aim_yaw.u - arg0->parent_actor->rot_y);
    temp_s2 = skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    actor_trigger_anim_sfx(arg0);
    temp_s1 = *arg0->anim_event_ptr;
    if ((temp_s1 & 0x20000) && (arg0->sub.hit_landed.u == 0)) {
        arg0->sub.hit_landed.u = ivy_tendril_check_attack_hit(arg0, 5);
    }
    if (!(temp_s1 & 0x10000)) {
        arg0->sub.pitch_offset.s = arg0->sub.pitch_offset.s + ((arg0->sub.side_mask & 1) ? -0x14 : 0x14);
    } else {
        arg0->sub.pitch_offset.s = arg0->sub.pitch_offset.s + ((arg0->sub.side_mask & 1) ? 0x14 : -0x14);
    }
    if (temp_s2 != 0) {
        ivy_tendril_return_to_idle(arg0);
    }
}

void ivy_tendril_return_to_idle(IvyTendrilActor *arg0) {
    if (arg0->state.s.main.u == 1) {
        arg0->state.s.sub.s = 2;
        arg0->state.s.lo.pair_s = 0;
        arg0->sub.ambush_flag = (u8) (arg0->sub.ambush_flag & 0x7F);
    }
}

void ivy_tendril_stub_noop(void) {

}

void ivy_tendril_curl_back(IvyTendrilActor *arg0, s32 arg1, s32 arg2) {

    IvyTargetActor *v0;
    s32 s0;
    IvyParentWork *s2;
    IvyParentCtrl *s3;

    s2 = arg0->parent_actor;
    s3 = &s2->ctrl;
    switch (arg0->state.s.lo.b.sub_state) {
    case IVY_CURL_DONE:
        break;
    case IVY_CURL_INIT:
        arg0->state.s.lo.b.sub_state = 1;
        s0 = actor_rand_u8();
        arg0->anim_cmd = (((s0 & 1) + 5) << 0x18) + ((actor_rand_u8() & 7) << 0x10) + 0x700;
        if (s3->target_partner != 0) {
            v0 = ((GameStatePartnerPtrVoid *)g_game_state)->partner_actor;
        } else {
            v0 = (IvyTargetActor *)g_player_actor;
        }
        arg0->timer_a.s = actor_atan2_xz(
            arg0->pos_x.half.lo,
            arg0->pos_z.half.lo,
            v0->pos_x.half.lo,
            v0->pos_z.half.lo);
    case IVY_CURL_RETRACT:
        arg0->sub.yaw_offset.s = arg0->timer_a.u - s2->rot_y;
        arg0->sub.pitch_offset.s -= (actor_rand_u8() & 0x1F) | 0x100;
        if (arg0->sub.pitch_offset.s < -0x3FF) {
            arg0->state.s.lo.b.sub_state = 2;
        }
        break;
    case IVY_CURL_WAIT_PARENT:
        if (s3->command_mask != 0) {
            arg0->state.s.lo.b.sub_state = 3;
            arg0->anim_cmd = (arg0->sub.tendril_idx << 0x13) + 0x01000700;
        }
        break;
    case IVY_CURL_UNFURL:
        arg0->sub.yaw_offset.s = arg0->timer_a.u - s2->rot_y;
        arg0->sub.pitch_offset.s += (actor_rand_u8() & 0x1F) | 0x100;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (arg0->sub.pitch_offset.s >= 0) {
            arg0->state.s.lo.b.sub_state = 4;
        }
        break;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    ivy_tendril_attach_to_parent((IvyAttachWork *)arg0, 0);
}

void ivy_tendril_flinch(IvyTendrilActor *arg0, s32 arg1, s32 arg2) {

    if (arg0->state.s.lo.b.sub_state == 0) {
        arg0->state.s.lo.b.sub_state = 1U;
        arg0->anim_cmd = (s32) (((actor_rand_u8() & 7) << 0x10) + 0x05000700);
        arg0->sub.pitch_offset.s = 0;
        arg0->sub.yaw_offset.u = arg0->sub.base_yaw_offset;
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
        arg0->state.s.sub.s = 2;
        arg0->state.s.lo.pair_s = 0;
    }
    ivy_tendril_attach_to_parent((IvyAttachWork *)arg0, 0);
}

void ivy_tendril_begin_fade(IvyTendrilActor *arg0, s32 arg1, s32 arg2) {

    arg0->sub.fade_active.s = 1;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    arg0->sub.ambush_flag &= 0x7F;
    if (arg0->sub.is_downed.u == 0) {
        arg0->state.s.sub.s = 2;
    } else {
        arg0->state.s.sub.s = 8;
    }
    arg0->state.s.lo.pair_s = 0;
}

void ivy_tendril_extend_upright(IvyTendrilActor *arg0, s32 arg1, s32 arg2) {

    IvyTendrilSub *ctrl = &arg0->sub;

    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    ctrl->pitch_offset.s = 0x400;
    ivy_tendril_attach_to_parent((IvyAttachWork *)arg0, 0);
}

void ivy_tendril_downed(IvyTendrilActor *arg0, s32 arg1, s32 arg2) {

    u8 temp_v1;

    if (arg0->state.s.lo.b.sub_state == 0) {
        arg0->state.s.lo.b.sub_state = 1U;
        arg0->sub.is_downed.s = 1;
        arg0->sub.pitch_offset.s = 0x400;
        arg0->anim_cmd = (s32) ((actor_rand_u8() & 7) << 0x10);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        temp_v1 = arg0->sub.ambush_flag;
        if ((temp_v1 == 1) && (arg0->sub.fade_active.u == 0)) {
            arg0->state.word = 0x02020000;
            arg0->sub.attack_cooldown.s = 0;
            arg0->downed_flag = temp_v1;
        }
    }
    ivy_tendril_attach_to_parent((IvyAttachWork *)arg0, 0);
}

void ivy_tendril_shaft_update(IvyTendrilActor *arg0, s32 arg1, s32 arg2) {

    if (arg0->state.s.lo.b.sub_state == 0) {
        ivy_tendril_shaft_idle(arg0, arg1, arg2);
    } else {
        ivy_tendril_shaft_attack(arg0, arg1, arg2);
    }
    arg0->sub.saved_sub_state = arg0->state.s.lo.b.sub_state;
    arg0->sub.saved_step = arg0->state.s.lo.b.step;
    if ((arg0->trigger_flag == 1) || (((GameStateRoomEventU16 *)g_game_state)->room_event_flags & 0x10)) {
        arg0->hp = -1;
        arg0->state.word = 0x030A0000;
    }
}

void ivy_tendril_shaft_idle(IvyTendrilActor *arg0, s32 arg1, s32 arg2) {

    s32 temp_s0;

    if (arg0->state.s.lo.b.step == 0) {
        arg0->state.s.lo.b.step = 1U;
        temp_s0 = actor_rand_u8();
        arg0->anim_cmd = (s32) ((((temp_s0 & 1) + 1) << 0x18) + ((actor_rand_u8() & 0xF) << 0x10) + 0x700);
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
        arg0->anim_cmd = (s32) ((((actor_rand_u8() & 1) + 1) << 0x18) + 0x700);
    }
    if ((arg0->type_info.flags != 0x2021) && (arg0->sub.attack_cooldown.u == 0) && (arg0->dist_to_player < 0x7D0U)) {
        arg0->state.s.lo.pair_s = 0x100;
    }
}

void ivy_tendril_shaft_attack(IvyTendrilActor *arg0, s32 arg1, s32 arg2) {

    if (arg0->state.s.lo.b.step == 0) {
        arg0->state.s.lo.b.step = 1U;
        arg0->anim_cmd = 0x04000700;
        arg0->rot_y = 0x400;
        arg0->sub.hit_landed.u = 0U;
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
        arg0->state.s.lo.pair_s = 0;
        arg0->sub.attack_cooldown.s = (s8) ((actor_rand_u8() & 0xF) + 0x1E);
        arg0->rot_y = 0x800;
    }
    actor_trigger_anim_sfx(arg0);
    if ((*arg0->anim_event_ptr & 0x20000) && (arg0->sub.hit_landed.u == 0)) {
        arg0->sub.hit_landed.u = ivy_tendril_check_attack_hit(arg0, 1);
    }
}

void ivy_tendril_parent_die(IvyTendrilActor *arg0) {
    k_ivy_tendril_parent_die_tbl[arg0->state.s.sub.u]();
}

void ivy_tendril_collapse(IvyCollapseWork *arg0, s32 arg1, s32 arg2) {

    s32 v;

    switch (arg0->state.b.b2) {
    case IVY_COLLAPSE_INIT:
        arg0->state.b.b2 = 1;
        arg0->pitch_step = (actor_rand_u8() & 1) ? 0x18 : -0x18;
        arg0->yaw_offset = arg0->base_yaw_offset;
        arg0->anim_cmd = (arg0->tendril_idx << 19) + 0x01000F00;
    case IVY_COLLAPSE_SWING_OUT:
        arg0->pitch_offset += arg0->pitch_step;
        v = arg0->pitch_offset;
        arg0->yaw_offset += 0x18;
        if (v < 0) {
            v = -v;
        }
        if (v >= 0x400) {
            arg0->state.b.b2 = 2;
            arg0->pitch_step = (arg0->pitch_step > 0) ? 8 : -8;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case IVY_COLLAPSE_DROP_TIP:
        arg0->yaw_offset -= 8;
        arg0->pitch_offset -= arg0->pitch_step;
        if (arg0->parts_work->tip_world_y >= arg0->parent_actor->floor_y) {
            arg0->state.b.b2 = 3;
            arg0->pitch_step = (actor_rand_u8() & 7) + 0xF;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case IVY_COLLAPSE_SETTLE_ANIM:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->state.b.b2 = 4;
            arg0->anim_cmd = (arg0->tendril_idx << 16) + 0x03000F00;
        }
        break;
    case IVY_COLLAPSE_END_CHECK:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            if (arg0->ambush_flag == 1 && arg0->fade_active == 0) {
                arg0->state.b.b1 = 2;
                arg0->state.h.h2 = 0;
                arg0->attack_cooldown = 0;
                arg0->lash_charges = 2;
            } else {
                arg0->state.b.b2 = 5;
            }
        }
        break;
    case IVY_COLLAPSE_IDLE:
        break;
    }
    ivy_tendril_attach_to_parent(arg0, 0);
}

void ivy_tendril_drop_to_floor(IvyDropWork *arg0, s32 arg1, s32 arg2) {

    switch (arg0->sub_state) {
    case IVY_DROP_INIT:
        arg0->sub_state = 1;
        arg0->yaw_offset = arg0->base_yaw_offset + 0x400;
        arg0->pitch_offset = (actor_rand_u8() & 1) ? 0x400 : -0x400;
        arg0->vel_y = 40;
        arg0->anim_cmd = ((actor_rand_u8() & 7) << 16) + 0x05000700;
        ivy_tendril_spawn_esp(arg0, 0, 1);
    case IVY_DROP_FALL:
        arg0->pos_y += arg0->vel_y;
        arg0->vel_y += 40;
        if (arg0->pos_y >= arg0->floor_y) {
            arg0->sub_state = 2;
            arg0->pos_y = arg0->floor_y;
            arg0->anim_cmd = ((actor_rand_u8() & 0x1F) << 16) + 0x02000700;
        }
        break;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
}

void ivy_tendril_corpse_ambush(IvyTendrilActor *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;
    IvyParentCtrl *temp_s3 = &arg0->parent_actor->ctrl;
    if (arg0->state.s.lo.b.sub_state < 2U) {
        k_ivy_tendril_corpse_ambush_tbl[arg0->state.s.lo.b.sub_state](arg0, arg1, arg2);
    }
    if (arg0->sub.is_downed.u != 0) {
        temp_v1 = temp_s3->command_id;
        if (temp_v1 == 7) {
            ivy_tendril_begin_fade(arg0, arg1, arg2);
            arg0->state.s.main.s = 1;
            return;
        }
        if (temp_v1 == 0x45) {
            ivy_tendril_begin_fade(arg0, arg1, arg2);
            arg0->state.s.sub.s = 4;
            arg0->state.s.lo.pair_u = 0;
        }
    }
    ivy_tendril_attach_to_parent((IvyAttachWork *)arg0, 0);
}

void ivy_tendril_corpse_wait(IvyTendrilActor *arg0, s32 arg1, s32 arg2) {

    u16 temp_v0;
    IvyParentCtrl *temp_s1;
    u8 temp_v1;

    temp_v1 = arg0->state.s.lo.b.step;
    temp_s1 = &arg0->parent_actor->ctrl;
    switch (temp_v1) {
    case IVY_CORPSE_WAIT_INIT:
        arg0->state.s.lo.b.step = 1U;
        arg0->timer_a.u = (u16) ((actor_rand_u8() & 0x1F) + 0x1E);

    case IVY_CORPSE_WAIT_COUNTDOWN:
        temp_v0 = arg0->timer_a.u - 1;
        arg0->timer_a.u = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            arg0->state.s.lo.b.step = 2U;
            arg0->anim_cmd = 0x033C0700;
        }
        break;
    case IVY_CORPSE_WAIT_TWITCH:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->state.s.lo.b.step = 0U;
        }
        break;
    }
    if (((temp_s1->target_partner != 0) && ((u32) (arg0->dist_to_partner & 0x3FFFFFFF) < 0x3E8U)) || ((temp_s1->target_partner == 0) && (arg0->dist_to_player < 0x3E8U))) {
        if (arg0->sub.attack_cooldown.u == 0) {
            arg0->state.s.lo.pair_s = 0x100;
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
    s32 *anim_event_ptr;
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

void ivy_tendril_corpse_lash(IvyTendrilLashWork *arg0, s32 arg1, s32 arg2) {

    s32 tmp;

    switch (arg0->state_lo.bytes.step) {
    case IVY_CORPSE_LASH_INIT:
        arg0->state_lo.bytes.step = 1;
        arg0->anim_cmd.word = 0x04000700;
        arg0->swing_steps = 0;
        arg0->anim_done_flag = 0;
        arg0->hit_landed = 0;
        arg0->saved_yaw = arg0->yaw_offset;
        arg0->saved_pitch = arg0->pitch_offset.s;
        arg0->pitch_offset.s &= 0xFFF;
    case IVY_CORPSE_LASH_SWING: {
        s16 diff;
        s32 abs_diff;
        u16 cur = arg0->pitch_offset.u;
        diff = 0x800 - cur;
        abs_diff = (diff < 0) ? -diff : diff;
        if (abs_diff > 0x100) {
            s32 val = (s16)cur;
            s32 out;
            if (diff > 0) {
                out = val + 0x100;
            } else {
                out = val - 0x100;
            }
            arg0->pitch_offset.s = out;
            arg0->swing_steps += 1;
        }
    }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        actor_trigger_anim_sfx(arg0);
        tmp = *arg0->anim_event_ptr;
        if ((tmp & 0x20000) && (arg0->hit_landed == 0)) {
            arg0->hit_landed = ivy_tendril_check_attack_hit((IvyTendrilActor *)arg0, 5);
        }
        if (tmp & 0x10000) {
            arg0->state_lo.bytes.step = 2;
        }
        break;
    case IVY_CORPSE_LASH_RETURN:
        if ((arg0->anim_done_flag == 0) && (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0)) {
            arg0->anim_done_flag = 1;
        }
        if (arg0->swing_steps != 0) {
            arg0->pitch_offset.s += (arg0->saved_pitch > 0) ? -0x100 : 0x100;
            arg0->swing_steps -= 1;
        } else {
            arg0->state_lo.bytes.step = 3;
            arg0->anim_cmd.word = 0x033C0700;
            arg0->pitch_offset.s = arg0->saved_pitch;
        }
        break;
    case IVY_CORPSE_LASH_RECOVER:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (arg0->anim_cmd.bytes.flags == 0) {
            u8 val = (arg0->hit_landed != 0) ? 0 : (arg0->lash_charges - 1);
            arg0->lash_charges = val;
            if (val != 0) {
                arg0->state_lo.sub_word = 0;
                arg0->lash_cooldown = 0x3C;
            } else {
                arg0->state_lo.sub_word = 0x200;
            }
        }
        break;
    }
}

void ivy_tendril_rise_up(IvyTendrilActor *arg0, s32 arg1, s32 arg2) {

    s16 temp_v0;
    u8 temp_v1;
    IvyTendrilSub *temp_a0;

    temp_v1 = arg0->state.s.lo.b.sub_state;
    temp_a0 = &arg0->sub;
    switch (temp_v1) {
    case IVY_RISE_INIT:
        arg0->state.s.lo.b.sub_state = 1U;
        temp_a0->pitch_offset.u = 0x400U;
        arg0->anim_cmd = (s32) ((arg0->sub.tendril_idx << 0x13) + 0xF00);
    case IVY_RISE_UNPITCH:
        temp_v0 = temp_a0->pitch_offset.s - 0x20;
        temp_a0->pitch_offset.s = temp_v0;
        if (temp_v0 < 0) {
            temp_a0->pitch_offset.u = 0U;
            arg0->state.word = 0x01000000;
        }
        break;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    ivy_tendril_attach_to_parent((IvyAttachWork *)arg0, 0);
}

void ivy_tendril_burn_shrink(IvyTendrilActor *arg0, s32 arg1, s32 arg2) {

    u32 i;
    IvyTendrilPart *p;

    switch (arg0->state.s.lo.b.sub_state) {
    case IVY_BURN_INIT:
        arg0->state.s.lo.b.sub_state = 1;
        arg0->burn_scale = 0x1000;
        arg0->flags |= 0x800;
        for (i = 0; i < 3U; i++) {
            p = &arg0->parts[i];
            p->tint_rgb = 0x3F2F5F;
        }
        ivy_tendril_spawn_esp((IvyEspActor *)arg0, 0, 2);
        if (arg0->sub.is_downed.u == 0) {
            arg0->anim_cmd = ((actor_rand_u8() & 7) << 0x10) + 0x05000700;
        }
    case IVY_BURN_SHRINK:
        arg0->burn_scale -= 0x20;
        if (arg0->burn_scale < 0xA00) {
            arg0->state.s.lo.b.sub_state = 2;
            arg0->burn_scale = 0xA00;
            for (i = 0; i < 3U; i++) {
                p = &arg0->parts[i];
                p->burn_rot_x = 0;
                p->burn_rot_y = 0;
                p->burn_timer = 0x1E;
                p->burn_scale_x = 0x14;
                p->burn_scale_y = 0x14;
                p->flags |= 0x10;
            }
        }
        if (arg0->sub.is_downed.u == 0) {
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        }
        break;
    case IVY_BURN_DONE:
        break;
    }
    ivy_tendril_attach_to_parent((IvyAttachWork *)arg0, 0);
}

void ivy_tendril_dissolve(IvyTendrilActor *arg0) {

    u32 var_s0;
    IvyTendrilPart *p;

    if (arg0->state.s.lo.b.sub_state == 0) {
        arg0->state.s.lo.b.sub_state = 1U;
        arg0->sub.is_dissolved.s = 1;
        for (var_s0 = 0; var_s0 < 3U; var_s0++) {
            p = &arg0->parts[var_s0];
            p->tint_rgb = 0x104010;
            ivy_tendril_spawn_esp((IvyEspActor *)arg0, var_s0 & 0xFF, 0);
        }
    }
}

void ivy_tendril_shaft_damage(IvyTendrilActor *arg0) {
    if (arg0->sub.is_shaft_tendril != 0) {
        k_ivy_tendril_shaft_dmg_tbl[arg0->state.s.sub.u - 1]();
    }
}

void ivy_tendril_shaft_hit_resist(IvyShaftResistWork *arg0, s32 arg1, s32 arg2) {
    s32 a;
    s32 b;

    if ((u32)g_ivy_tendril_shaft_resist_cnt < 4U) {
        g_ivy_tendril_shaft_resist_cnt += 1;
    } else {
        bitflag_set(&g_room_flags, 0x14);
    }
    arg0->hp = 1;
    a = arg0->saved_sub_state << 8;
    b = arg0->saved_step + 0x90000;
    arg0->state_word = (a + b) + 0x01000000;
    ivy_tendril_shaft_update((IvyTendrilActor *)arg0, arg1, arg2);
}

void ivy_tendril_shaft_burn_die(IvyTendrilActor *arg0, s32 arg1, s32 arg2) {

    s32 s0;
    u32 i;

    if (arg0->state.s.lo.b.sub_state == 0) {
        arg0->state.s.lo.b.sub_state = 1;
        arg0->burn_scale = 0x1000;
        arg0->flags |= 0x800;
        s0 = actor_rand_u8();
        arg0->anim_cmd = (((s0 & 1) + 5) << 0x18) + ((actor_rand_u8() & 7) << 0x10) + 0x700;
        arg0->timer_a.s = 1;
        arg0->rot_y = 0x800;
        actor_set_defeated_flag(arg0);
        if (!(((GameStateRoomEventU16 *)g_game_state)->room_event_flags & 0x10)) {
            sndmgr_queue_actor_sfx(8, arg0);
        }
        ((GameStateRoomEventU16 *)g_game_state)->room_event_flags |= 0x10;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    if (--arg0->timer_a.s == 0) {
        arg0->flags &= ~0x800;
        for (i = 0; i < 3U; i++) {
            ivy_tendril_spawn_esp((IvyEspActor *)arg0, i & 0xFF, (arg0->burn_scale >= 0x801) ? 4 : 5);
        }
        arg0->timer_a.s = 0xC;
        arg0->flags |= 0x800;
    }
    ivy_tendril_fade_part_tint(arg0);
    if ((arg0->burn_scale -= 0x20) < 0) {
        arg0->burn_scale = 0;
        arg0->state.word = 0x07000000;
        arg0->type_info.flags |= 0x4000;
    }
}

void ivy_tendril_event_noop(void) {

}

void ivy_tendril_despawn(IvyTendrilActor *arg0) {
    arg0->type_info.flags = (u16) (arg0->type_info.flags | 0x4400);
}

IvyTendrilPart *ivy_tendril_get_part_pos(IvyTendrilActor *arg0, SVECTOR *arg1, s32 arg2) {
    IvyTendrilPart *temp_v0;

    temp_v0 = &arg0->parts[arg2];
    arg1->x = temp_v0->world_x.half.lo;
    arg1->y = temp_v0->world_y.half.lo;
    arg1->z = temp_v0->world_z.half.lo;
    return temp_v0;
}

void ivy_tendril_attach_to_parent(IvyAttachWork *arg0, s32 arg1) {
    SVECTOR v1;
    SVECTOR v2;
    MATRIX mat;
    IvyAttachWork *parent;
    IvyAttachPart *part;

    parent = arg0->parent_actor;
    part = (IvyAttachPart *)ivy_tendril_get_part_pos((IvyTendrilActor *)parent, &v1, arg0->parent_bone_idx - 1);
    arg0->pos_x = v1.x;
    arg0->pos_y = v1.y;
    arg0->pos_z = v1.z;
    v1.x = parent->rot_x + part->rot_x;
    v1.y = parent->rot_y + part->rot_y;
    v1.z = parent->rot_z + part->rot_z;
    gte_rot_matrix_yxz(&v1, &mat);
    v2.x = arg0->attach_off_x;
    v2.y = arg0->attach_off_y;
    v2.z = arg0->attach_off_z;
    gte_apply_matrix_sv_asm(&mat, &v2, &v1);
    arg0->rot_x = parent->rot_x;
    arg0->rot_y = parent->rot_y + arg0->yaw_offset;
    arg0->rot_z = parent->rot_z + arg0->pitch_offset;
    if (arg1 != 0) {
        arg0->rot_x += part->rot_x;
        arg0->rot_y += part->rot_y;
        arg0->rot_z += part->rot_z;
    }
}

s32 ivy_tendril_hit_target(IvyTendrilActor *arg0, s32 arg1, s16 arg2) {

    IvyTargetActor *s0;
    s32 i;
    s32 v1;

    if (arg1 != 0) {
        s0 = ((GameStateHitTarget *)g_game_state)->partner_actor;
    } else {
        s0 = (IvyTargetActor *)g_player_actor;
    }
    for (i = 1; i < 3; i++) {
        IvyTendrilPart *p = &arg0->parts[i];
        if (s0->hp >= 0 &&
            actor_within_xz_dist(&s0->pos_x, &p->world_x, 0x2BC) != 0 &&
            arg0->floor_id == s0->floor_id) {
            if (s0->invuln_timer & 0x80) {
                return -1;
            }
            if (arg1 == 0) {
                v1 = pl_apply_damage(arg2, 1);
            } else {
                v1 = partner_ai_apply_damage(arg0, arg2, 1);
            }
            switch (v1) {
            case IVY_HIT_RES_DANGER:
                ((GameStateHitTarget *)g_game_state)->room_event_flags |= 0x20;
            case IVY_HIT_RES_NORMAL:
                ivy_tendril_apply_hit_stagger(s0, actor_same_facing_hemi(arg0, s0) & 0xFF);
                break;
            case IVY_HIT_RES_FATAL:
                ivy_tendril_apply_kill(s0);
                break;
            }
            sndmgr_queue_actor_sfx(0, arg0);
            return 1;
        }
    }
    return 0;
}

s32 ivy_tendril_check_attack_hit(IvyTendrilActor *arg0, s16 arg1) {

    s32 ret;

    ret = ivy_tendril_hit_target(arg0, 0, arg1);
    if (ret != 0) {
        return ret;
    }
    if (((GameStateStatusFlags *)g_game_state)->status_flags & 0x10000000) {
        ret = ivy_tendril_hit_target(arg0, 1, arg1);
        if (ret != 0) {
            return ret;
        }
    }
    return 0;
}

s32 ivy_tendril_apply_hit_stagger(IvyTargetActor *arg0, s32 arg1) {
    arg0->routine_1 = (s8) arg1;
    arg0->routine_0 = 2;
    arg0->routine_2 = 0;
    arg0->routine_3 = 0;
    arg0->invuln_timer = (u8) (arg0->invuln_timer | 0x80);
    pad_rumble_add_small(3, 0);
    return pad_rumble_add_large(4, 0xC8, 3);
}

void ivy_tendril_apply_kill(IvyTargetActor *arg0) {
    arg0->routine_0 = 3;
    arg0->routine_1 = 0;
    arg0->routine_2 = 0;
    arg0->routine_3 = 0;
}

void ivy_tendril_set_command(IvyTendrilActor *arg0, s32 arg1, void *arg2) {
    if (!(arg1 & 0x40)) {
        arg0->state.s.sub.s = arg1;
        arg0->state.s.lo.pair_s = 0;
        return;
    }
    arg0->state.word = (s32) (((arg1 & 0xF) << 0x10) + 0x02000000);
}

void ivy_tendril_fade_part_tint(IvyTendrilActor *arg0) {
    s32 temp_v0;
    s32 var_a1;
    s32 var_a2;
    s32 var_t0;
    s32 var_v1;
    u32 var_t1;
    IvyTendrilPart *temp_a3;

    for (var_t1 = 0; var_t1 < 3U; var_t1++) {
        temp_a3 = &arg0->parts[var_t1];
        temp_v0 = temp_a3->tint_rgb;
        var_a2 = temp_v0 & 0xFF;
        if (var_a2 != 0) {
            var_a2 -= 1;
        }
        var_a1 = temp_v0 & 0xFF00;
        if (var_a1 != 0) {
            var_a1 -= 0x100;
        }
        var_v1 = temp_v0 & 0xFF0000;
        if (var_v1 & 0xFF0000) {
            var_v1 += 0xFFFF0000;
        }
        temp_a3->tint_rgb = (s32) (var_v1 | var_a1 | var_a2);
    }
}

void ivy_tendril_spawn_esp(IvyEspActor *arg0, u8 arg1, u8 arg2) {
    SVECTOR vec;
    IvyEspDef *e = &k_ivy_tendril_esp_def_tbl[arg2];
    s32 rot = arg0->rot_y;
    void *ptr = &arg0->parts_work[arg1].world_mtx;

    vec.x = 0;
    vec.y = 0;
    vec.z = 0;
    esp_spawn_basic((e->esp_id << 24) | (e->esp_type << 16) | e->esp_param, rot, ptr, &vec);
}

s32 ivy_tendril_register_mesh(IvyTendrilActor *arg0, s32 arg1) {
    return skin_alloc_joint_blend_bufs(arg0, arg0->parts, (s32) &g_ivy_tendril_skin_joint_1, skin_alloc_joint_blend_bufs(arg0, arg0->parts, (s32) &g_ivy_tendril_skin_joint_0, arg1));
}

void ivy_tendril_draw_mesh(IvyTendrilActor *arg0) {
    IvyTendrilPart *temp_s0;

    if (arg0->sub.is_dissolved.u == 0) {
        temp_s0 = arg0->parts;
        skin_blend_joint_vertices(arg0, temp_s0, &g_ivy_tendril_skin_joint_0);
        skin_blend_joint_vertices(arg0, temp_s0, &g_ivy_tendril_skin_joint_1);
        skin_submit_root_part_dl(arg0);
    }
}
