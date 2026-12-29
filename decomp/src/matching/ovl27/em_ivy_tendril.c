/* Merged Pure-C TU: ovl27/ovl27_mod_01 (3 TUs, profile=gcc281_o2_asn64) */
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
    u8 pad00[0x20];
    u16 fade_trigger;
} IvyParentCtrl;
typedef struct {
    u8 pad00[0x2B4];
    IvyParentCtrl ctrl;
} IvyParentWork;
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
    u8 *partner_actor;
} GameStatePartnerPtrU8;
typedef struct {
    u8 pad[0x19D3C];
    s32 *partner_actor;
} GameStatePartnerPtrS32;
typedef struct {
    u8 pad0[0x19D3C];
    void *partner_actor;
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
    void *partner_actor;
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
extern s32 k_ivy_tendril_move_state_tbl;
extern void (*k_ivy_tendril_lash_state_tbl[])(void *);
extern s32 k_ivy_tendril_parent_die_tbl;
extern void (*k_ivy_tendril_corpse_ambush_tbl[])(void *, s32, s32);
extern s32 k_ivy_tendril_shaft_dmg_tbl[];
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
void ivy_tendril_move_dispatch(void *arg0);
void ivy_tendril_return_to_idle(void *arg0);
void ivy_tendril_shaft_idle(void *arg0, s32 arg1, s32 arg2);
void ivy_tendril_shaft_attack(void *arg0, s32 arg1, s32 arg2);
void ivy_tendril_attach_to_parent(IvyAttachWork *arg0, s32 arg1);
s32 ivy_tendril_check_attack_hit(s32 arg0, s16 arg1);
s32 ivy_tendril_apply_hit_stagger(s32 arg0, s32 arg1);
void ivy_tendril_apply_kill(void *arg0);
void ivy_tendril_set_command(void *arg0, s32 arg1, void *arg2);
void ivy_tendril_fade_part_tint(void *arg0);
void ivy_tendril_spawn_esp(IvyEspActor *arg0, u8 arg1, u8 arg2);
s32 ivy_tendril_register_mesh(s32 arg0, s32 arg1);
void ivy_tendril_draw_mesh(void *arg0);

void ivy_tendril_update(IvyTendrilWork *arg0) {
    extern GameStateFlags g_game_state;

    if (!(g_game_state.event_flags & 0x20000000)) {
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
                ivy_tendril_fade_part_tint(arg0);
            }
        }
        col_resolve_actor_all(arg0);
        col_check_actor_bg(arg0, 0x400);
    }
}

void ivy_tendril_render_cb(void *arg0) {
    ivy_tendril_draw_mesh(arg0);
}

void ivy_tendril_init(IvyTendrilInitWork *arg0) {
    extern u32 actor_rand_u8(void);

    extern GameStateMeshAlloc g_game_state;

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
        g_game_state.heap_cursor = ivy_tendril_register_mesh(arg0, g_game_state.heap_cursor);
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

void ivy_tendril_move(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (0x1AB))) == 0) {
        ivy_tendril_master_noop();
        return;
    }
    ivy_tendril_move_dispatch(arg0);
}

void ivy_tendril_master_noop(void) {

}

void ivy_tendril_move_dispatch(void *arg0) {
    s32 temp_a1;
    u8 temp_a0;
    void *temp_a2;

    ((s32 (*)()) (&k_ivy_tendril_move_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
    if (((*(u8 *)((s8 *)(arg0) + (0x2C8))) == 0) && (temp_a2 = (*(s32 *)((s8 *)(arg0) + (0x250))) + 0x2B4, temp_a0 = (*(u8 *)((s8 *)(temp_a2) + (0xD))), (temp_a0 != 0)) && (temp_a1 = ((temp_a0 & 0x7F) - 1) & 0xFF, ((*(u8 *)((s8 *)(arg0) + (5))) != temp_a1))) {
        if (temp_a0 & 0x80) {
            if ((*(u8 *)((s8 *)(temp_a2) + (0xF))) != (*(u8 *)((s8 *)(arg0) + (0x2B4)))) {
                return;
            }
            goto apply_command;
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x2B5))) & (*(u8 *)((s8 *)(temp_a2) + (0xF)))) {
apply_command:
            ivy_tendril_set_command(arg0, temp_a1, temp_a2);
        }
    }
}

void ivy_tendril_idle_sway(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((u8 *)arg0 + 6)) == 0) {
        (*(u8 *)((u8 *)arg0 + 6)) = 1;
        (*(s16 *)((u8 *)arg0 + 0x2C2)) = 0;
        (*(u16 *)((u8 *)arg0 + 0x2BC)) = (*(u16 *)((u8 *)arg0 + 0x2C0));
        (*(s32 *)((u8 *)arg0 + 0x1E8)) = ((*(u8 *)((u8 *)arg0 + 5)) << 24) + (((*(u8 *)((u8 *)arg0 + 0x2B4)) << ((*(u8 *)((u8 *)arg0 + 5)) + 2)) << 16) + 0x700;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    ivy_tendril_attach_to_parent(arg0, 0);
}

void ivy_tendril_lash_attack(void *arg0) {
    extern GameStatePartnerPtrU8 g_game_state;
    extern u8 g_player_actor[];

    u8 *p;
    k_ivy_tendril_lash_state_tbl[(*(u8 *)((u8 *)arg0 + 6))](arg0);
    if ((*(u8 *)((*(u8 **)((u8 *)arg0 + 0x250)) + 0x2B4)) != 0) {
        p = g_game_state.partner_actor;
    } else {
        p = g_player_actor;
    }
    if (p[0x26F] & 0x80) {
        (*(s8 *)((u8 *)arg0 + 0x2C5)) = 1;
    }
    ivy_tendril_attach_to_parent(arg0, 0);
}

void ivy_tendril_lash_delay(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    s32 r;
    (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
    r = (actor_rand_u8() & 3) + 1;
    (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) (((*(u8 *)((s8 *)(arg0) + (0x2B4))) * 2) + r);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
}

void ivy_tendril_lash_aim(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();
    extern GameStatePartnerPtrS32 g_game_state;
    extern s32 g_player_actor;

    s32 *var_s1;
    u16 temp_v0;
    u16 temp_v1;
    void *temp_a0;

    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000700;
        temp_a0 = (*(s32 **)((s8 *)(arg0) + (0x250)));
        (*(s8 *)((s8 *)(arg0) + (0x2C5))) = 0;
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;
        if ((*(u8 *)((s8 *)(temp_a0) + (0x2B4))) != 0) {
            var_s1 = g_game_state.partner_actor;
        } else {
            var_s1 = &g_player_actor;
        }
        temp_v1 = (*(u16 *)((s8 *)(temp_a0) + (0x66)));
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = temp_v1;
        if ((*(u8 *)((s8 *)(arg0) + (0x2B5))) == 3) {
            s32 r = actor_rand_u8() & 1;
            s32 cur = (*(u16 *)((s8 *)(arg0) + (0x1F6))) + 0x400;
            (*(u16 *)((s8 *)(arg0) + (0x1F6))) = cur + (r << 0xB);
        } else {
            s32 ang = (s16) temp_v1;
            if ((*(u8 *)((s8 *)(arg0) + (0x2B5))) & 2) {
                (*(s16 *)((s8 *)(arg0) + (0x1F6))) = ang + 0x400;
            } else {
                (*(s16 *)((s8 *)(arg0) + (0x1F6))) = ang - 0x400;
            }
        }
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) += actor_calc_turn_step_xz(arg0, (*(s32 *)((s8 *)(var_s1) + (0x28))), (*(s32 *)((s8 *)(var_s1) + (0x30))), 0x100);
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
}

void ivy_tendril_lash_swing(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    s32 temp_s1;
    s32 temp_s2;

    (*(s16 *)((s8 *)(arg0) + (0x2BC))) = (s16) ((*(u16 *)((s8 *)(arg0) + (0x1F6))) - (*(u16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x250)))) + (0x66))));
    temp_s2 = skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    actor_trigger_anim_sfx(arg0);
    temp_s1 = *(*(s32 **)((s8 *)(arg0) + (0x214)));
    if ((temp_s1 & 0x20000) && ((*(u8 *)((s8 *)(arg0) + (0x2C5))) == 0)) {
        (*(u8 *)((s8 *)(arg0) + (0x2C5))) = ivy_tendril_check_attack_hit(arg0, 5);
    }
    if (!(temp_s1 & 0x10000)) {
        (*(s16 *)((s8 *)(arg0) + (0x2C2))) = (*(s16 *)((s8 *)(arg0) + (0x2C2))) + (((*(u8 *)((s8 *)(arg0) + (0x2B5))) & 1) ? -0x14 : 0x14);
    } else {
        (*(s16 *)((s8 *)(arg0) + (0x2C2))) = (*(s16 *)((s8 *)(arg0) + (0x2C2))) + (((*(u8 *)((s8 *)(arg0) + (0x2B5))) & 1) ? 0x14 : -0x14);
    }
    if (temp_s2 != 0) {
        ivy_tendril_return_to_idle(arg0);
    }
}

void ivy_tendril_return_to_idle(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (4))) == 1) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x2BF))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2BF))) & 0x7F);
    }
}

void ivy_tendril_stub_noop(void) {

}

void ivy_tendril_curl_back(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern s32 skelanim_step_euler_keyframe();
    extern GameStatePartnerPtrVoid g_game_state;
    extern s32 g_player_actor;

    void *v0;
    s32 s0;
    void *s2;
    u8 *s3;

    s2 = *(void **)((s8 *)arg0 + 0x250);
    s3 = (u8 *)s2 + 0x2B4;
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case IVY_CURL_DONE:
        break;
    case IVY_CURL_INIT:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        s0 = actor_rand_u8();
        *(s32 *)((s8 *)arg0 + 0x1E8) = (((s0 & 1) + 5) << 0x18) + ((actor_rand_u8() & 7) << 0x10) + 0x700;
        if (*s3 != 0) {
            v0 = g_game_state.partner_actor;
        } else {
            v0 = &g_player_actor;
        }
        *(s16 *)((s8 *)arg0 + 0x1F4) = actor_atan2_xz(
            *(s16 *)((s8 *)arg0 + 0x2A),
            *(s16 *)((s8 *)arg0 + 0x32),
            *(s16 *)((s8 *)v0 + 0x2A),
            *(s16 *)((s8 *)v0 + 0x32));
    case IVY_CURL_RETRACT:
        *(s16 *)((s8 *)arg0 + 0x2BC) = *(u16 *)((s8 *)arg0 + 0x1F4) - *(u16 *)((s8 *)s2 + 0x66);
        *(s16 *)((s8 *)arg0 + 0x2C2) -= (actor_rand_u8() & 0x1F) | 0x100;
        if (*(s16 *)((s8 *)arg0 + 0x2C2) < -0x3FF) {
            *(u8 *)((s8 *)arg0 + 6) = 2;
        }
        break;
    case IVY_CURL_WAIT_PARENT:
        if (s3[0xF] != 0) {
            *(u8 *)((s8 *)arg0 + 6) = 3;
            *(s32 *)((s8 *)arg0 + 0x1E8) = (*(u8 *)((s8 *)arg0 + 0x2B4) << 0x13) + 0x01000700;
        }
        break;
    case IVY_CURL_UNFURL:
        *(s16 *)((s8 *)arg0 + 0x2BC) = *(u16 *)((s8 *)arg0 + 0x1F4) - *(u16 *)((s8 *)s2 + 0x66);
        *(s16 *)((s8 *)arg0 + 0x2C2) += (actor_rand_u8() & 0x1F) | 0x100;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (*(s16 *)((s8 *)arg0 + 0x2C2) >= 0) {
            *(u8 *)((s8 *)arg0 + 6) = 4;
        }
        break;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    ivy_tendril_attach_to_parent(arg0, 0);
}

void ivy_tendril_flinch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((actor_rand_u8() & 7) << 0x10) + 0x05000700);
        (*(s16 *)((s8 *)(arg0) + (0x2C2))) = 0;
        (*(u16 *)((s8 *)(arg0) + (0x2BC))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x2C0)));
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
    ivy_tendril_attach_to_parent(arg0, 0);
}

void ivy_tendril_begin_fade(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    (*(s8 *)((s8 *)(arg0) + (0x2C6))) = 1;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    (*(u8 *)((s8 *)(arg0) + (0x2BF))) &= 0x7F;
    if ((*(u8 *)((s8 *)(arg0) + (0x2C7))) == 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
    } else {
        (*(s8 *)((s8 *)(arg0) + (5))) = 8;
    }
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
}

typedef struct {
    u8 pad00[0x0E];
    s16 pitch_offset;
} IvyTendrilJointCtrl;

void ivy_tendril_extend_upright(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    IvyTendrilJointCtrl *ctrl = (IvyTendrilJointCtrl *)((u8 *)arg0 + 0x2B4);

    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    ctrl->pitch_offset = 0x400;
    ivy_tendril_attach_to_parent(arg0, 0);
}

void ivy_tendril_downed(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x2C7))) = 1;
        (*(s16 *)((s8 *)(arg0) + (0x2C2))) = 0x400;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) ((actor_rand_u8() & 7) << 0x10);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2BF)));
        if ((temp_v1 == 1) && ((*(u8 *)((s8 *)(arg0) + (0x2C6))) == 0)) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x02020000;
            (*(s8 *)((s8 *)(arg0) + (0x2BE))) = 0;
            (*(u8 *)((s8 *)(arg0) + (0x206))) = temp_v1;
        }
    }
    ivy_tendril_attach_to_parent(arg0, 0);
}

void ivy_tendril_shaft_update(void *arg0, s32 arg1, s32 arg2) {
    extern GameStateRoomEventU16 g_game_state;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ivy_tendril_shaft_idle(arg0, arg1, arg2);
    } else {
        ivy_tendril_shaft_attack(arg0, arg1, arg2);
    }
    (*(u8 *)((s8 *)(arg0) + (0x2C9))) = (*(u8 *)((s8 *)(arg0) + (6)));
    (*(u8 *)((s8 *)(arg0) + (0x2CA))) = (*(u8 *)((s8 *)(arg0) + (7)));
    if (((*(s16 *)((s8 *)(arg0) + (0x270))) == 1) || (g_game_state.room_event_flags & 0x10)) {
        (*(s16 *)((s8 *)(arg0) + (0x1F2))) = -1;
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x030A0000;
    }
}

void ivy_tendril_shaft_idle(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    s32 temp_s0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        temp_s0 = actor_rand_u8();
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) ((((temp_s0 & 1) + 1) << 0x18) + ((actor_rand_u8() & 0xF) << 0x10) + 0x700);
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) ((((actor_rand_u8() & 1) + 1) << 0x18) + 0x700);
    }
    if (((*(u16 *)((s8 *)(arg0) + (0x1AA))) != 0x2021) && ((*(u8 *)((s8 *)(arg0) + (0x2BE))) == 0) && ((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x7D0U)) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    }
}

void ivy_tendril_shaft_attack(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000700;
        (*(s16 *)((s8 *)(arg0) + (0x66))) = 0x400;
        (*(u8 *)((s8 *)(arg0) + (0x2C5))) = 0U;
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2BE))) = (s8) ((actor_rand_u8() & 0xF) + 0x1E);
        (*(s16 *)((s8 *)(arg0) + (0x66))) = 0x800;
    }
    actor_trigger_anim_sfx(arg0);
    if ((*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x20000) && ((*(u8 *)((s8 *)(arg0) + (0x2C5))) == 0)) {
        (*(u8 *)((s8 *)(arg0) + (0x2C5))) = ivy_tendril_check_attack_hit(arg0, 1);
    }
}

void ivy_tendril_parent_die(void *arg0) {
    ((s32 (*)()) (&k_ivy_tendril_parent_die_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ivy_tendril_collapse(IvyCollapseWork *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern s32 skelanim_step_euler_keyframe(IvyCollapseWork *, s32, s32, s32);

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
    extern u32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);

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

void ivy_tendril_corpse_ambush(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;
    void *temp_s3 = (u8 *)(*(s32 *)((u8 *)arg0 + 0x250)) + 0x2B4;
    if ((*(u8 *)((u8 *)arg0 + 6)) < 2U) {
        k_ivy_tendril_corpse_ambush_tbl[(*(u8 *)((u8 *)arg0 + 6))](arg0, arg1, arg2);
    }
    if ((*(u8 *)((u8 *)arg0 + 0x2C7)) != 0) {
        temp_v1 = (*(u8 *)((u8 *)temp_s3 + 0xD));
        if (temp_v1 == 7) {
            ivy_tendril_begin_fade(arg0, arg1, arg2);
            (*(s8 *)((u8 *)arg0 + 4)) = 1;
            return;
        }
        if (temp_v1 == 0x45) {
            ivy_tendril_begin_fade(arg0, arg1, arg2);
            (*(s8 *)((u8 *)arg0 + 5)) = 4;
            (*(u16 *)((u8 *)arg0 + 6)) = 0;
        }
    }
    ivy_tendril_attach_to_parent(arg0, 0);
}

void ivy_tendril_corpse_wait(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;
    u8 *temp_s1;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    temp_s1 = (*(s32 *)((s8 *)(arg0) + (0x250))) + 0x2B4;
    switch (temp_v1) {                              
    case IVY_CORPSE_WAIT_INIT:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((actor_rand_u8() & 0x1F) + 0x1E);
        
    case IVY_CORPSE_WAIT_COUNTDOWN:
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x033C0700;
        }
        break;
    case IVY_CORPSE_WAIT_TWITCH:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 0U;
        }
        break;
    }
    if (((*temp_s1 != 0) && ((u32) ((*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF) < 0x3E8U)) || ((*temp_s1 == 0) && ((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x3E8U))) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2BE))) == 0) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        }
    }
}

typedef struct {
    s32 flags;
    u8 pad04[0x5C];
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
    extern s32 skelanim_step_euler_keyframe();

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
            arg0->hit_landed = ivy_tendril_check_attack_hit(arg0, 5);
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

void ivy_tendril_rise_up(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    s16 temp_v0;
    u8 temp_v1;
    void *temp_a0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_a0 = (unsigned char *)(arg0) + 0x2B4;
    switch (temp_v1) {
    case IVY_RISE_INIT:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(temp_a0) + (0xE))) = 0x400U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((*(u8 *)((s8 *)(arg0) + (0x2B4))) << 0x13) + 0xF00);
    case IVY_RISE_UNPITCH:
        temp_v0 = (*(s16 *)((s8 *)(temp_a0) + (0xE))) - 0x20;
        (*(s16 *)((s8 *)(temp_a0) + (0xE))) = temp_v0;
        if (temp_v0 < 0) {
            (*(u16 *)((s8 *)(temp_a0) + (0xE))) = 0U;
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        }
        break;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    ivy_tendril_attach_to_parent(arg0, 0);
}

void ivy_tendril_burn_shrink(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern s32 skelanim_step_euler_keyframe();

    u32 i;
    IvyTendrilPart *p;

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case IVY_BURN_INIT:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s16 *)((s8 *)arg0 + 0x212) = 0x1000;
        *(s32 *)arg0 |= 0x800;
        for (i = 0; i < 3U; i++) {
            p = &(*(IvyTendrilPart **)((s8 *)arg0 + 0x234))[i];
            p->tint_rgb = 0x3F2F5F;
        }
        ivy_tendril_spawn_esp(arg0, 0, 2);
        if (*(u8 *)((s8 *)arg0 + 0x2C7) == 0) {
            *(s32 *)((s8 *)arg0 + 0x1E8) = ((actor_rand_u8() & 7) << 0x10) + 0x05000700;
        }
    case IVY_BURN_SHRINK:
        *(s16 *)((s8 *)arg0 + 0x212) -= 0x20;
        if (*(s16 *)((s8 *)arg0 + 0x212) < 0xA00) {
            *(u8 *)((s8 *)arg0 + 6) = 2;
            *(s16 *)((s8 *)arg0 + 0x212) = 0xA00;
            for (i = 0; i < 3U; i++) {
                p = &(*(IvyTendrilPart **)((s8 *)arg0 + 0x234))[i];
                p->burn_rot_x = 0;
                p->burn_rot_y = 0;
                p->burn_timer = 0x1E;
                p->burn_scale_x = 0x14;
                p->burn_scale_y = 0x14;
                p->flags |= 0x10;
            }
        }
        if (*(u8 *)((s8 *)arg0 + 0x2C7) == 0) {
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        }
        break;
    case IVY_BURN_DONE:
        break;
    }
    ivy_tendril_attach_to_parent(arg0, 0);
}

void ivy_tendril_dissolve(void *arg0) {

    u32 var_s0;
    IvyTendrilPart *p;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x2CC))) = 1;
        for (var_s0 = 0; var_s0 < 3U; var_s0++) {
            p = &(*(IvyTendrilPart **)((s8 *)(arg0) + (0x234)))[var_s0];
            p->tint_rgb = 0x104010;
            ivy_tendril_spawn_esp(arg0, var_s0 & 0xFF, 0);
        }
    }
}

void ivy_tendril_shaft_damage(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (0x2C8))) != 0) {
        ((s32 (*)()) (k_ivy_tendril_shaft_dmg_tbl)[(*(u8 *)((s8 *)(arg0) + (5))) - 1])();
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
    ivy_tendril_shaft_update(arg0, arg1, arg2);
}

void ivy_tendril_shaft_burn_die(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern s32 skelanim_step_euler_keyframe();
    extern GameStateRoomEventU16 g_game_state;

    s32 s0;
    u32 i;

    if (*(u8 *)((s8 *)arg0 + 6) == 0) {
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s16 *)((s8 *)arg0 + 0x212) = 0x1000;
        *(s32 *)arg0 |= 0x800;
        s0 = actor_rand_u8();
        *(s32 *)((s8 *)arg0 + 0x1E8) = (((s0 & 1) + 5) << 0x18) + ((actor_rand_u8() & 7) << 0x10) + 0x700;
        *(s16 *)((s8 *)arg0 + 0x1F4) = 1;
        *(s16 *)((s8 *)arg0 + 0x66) = 0x800;
        actor_set_defeated_flag(arg0);
        if (!(g_game_state.room_event_flags & 0x10)) {
            sndmgr_queue_actor_sfx(8, arg0);
        }
        g_game_state.room_event_flags |= 0x10;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    if (--(*(s16 *)((s8 *)arg0 + 0x1F4)) == 0) {
        *(s32 *)arg0 &= ~0x800;
        for (i = 0; i < 3U; i++) {
            ivy_tendril_spawn_esp(arg0, i & 0xFF, (*(s16 *)((s8 *)arg0 + 0x212) >= 0x801) ? 4 : 5);
        }
        *(s16 *)((s8 *)arg0 + 0x1F4) = 0xC;
        *(s32 *)arg0 |= 0x800;
    }
    ivy_tendril_fade_part_tint(arg0);
    if ((*(s16 *)((s8 *)arg0 + 0x212) -= 0x20) < 0) {
        *(s16 *)((s8 *)arg0 + 0x212) = 0;
        *(s32 *)((s8 *)arg0 + 4) = 0x07000000;
        *(u16 *)((s8 *)arg0 + 0x1AA) |= 0x4000;
    }
}

void ivy_tendril_event_noop(void) {

}

void ivy_tendril_despawn(void *arg0) {
    (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) | 0x4400);
}

s32 ivy_tendril_get_part_pos(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (*(s32 *)((s8 *)(arg0) + (0x234))) + (arg2 * 0x178);
    (*(u16 *)(arg1)) = (u16) (*(u16 *)((s8 *)(temp_v0) + (0x4E)));
    (*(u16 *)((s8 *)(arg1) + (2))) = (u16) (*(u16 *)((s8 *)(temp_v0) + (0x52)));
    (*(u16 *)((s8 *)(arg1) + (4))) = (u16) (*(u16 *)((s8 *)(temp_v0) + (0x56)));
    return (s32) temp_v0;
}

void ivy_tendril_attach_to_parent(IvyAttachWork *arg0, s32 arg1) {
    SVECTOR v1;
    SVECTOR v2;
    MATRIX mat;
    IvyAttachWork *parent;
    IvyAttachPart *part;

    parent = arg0->parent_actor;
    part = ivy_tendril_get_part_pos(parent, &v1, arg0->parent_bone_idx - 1);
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

s32 ivy_tendril_hit_target(void *arg0, s32 arg1, s16 arg2) {
    extern GameStateHitTarget g_game_state;
    extern s32 g_player_actor;

    void *s0;
    s32 i;
    s32 v1;

    if (arg1 != 0) {
        s0 = g_game_state.partner_actor;
    } else {
        s0 = &g_player_actor;
    }
    for (i = 1; i < 3; i++) {
        u8 *p = *(u8 **)((s8 *)arg0 + 0x234) + i * 0x178;
        if (*(s16 *)((s8 *)s0 + 0x1F2) >= 0 &&
            actor_within_xz_dist((s8 *)s0 + 0x28, p + 0x4C, 0x2BC) != 0 &&
            *(u8 *)((s8 *)arg0 + 0x1A2) == *(u8 *)((s8 *)s0 + 0x1A2)) {
            if (*(u8 *)((s8 *)s0 + 0x26F) & 0x80) {
                return -1;
            }
            if (arg1 == 0) {
                v1 = pl_apply_damage(arg2, 1);
            } else {
                v1 = partner_ai_apply_damage(arg0, arg2, 1);
            }
            switch (v1) {
            case IVY_HIT_RES_DANGER:
                g_game_state.room_event_flags |= 0x20;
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

s32 ivy_tendril_check_attack_hit(s32 arg0, s16 arg1) {
    extern GameStateStatusFlags g_game_state;

    s32 ret;

    ret = ivy_tendril_hit_target(arg0, 0, arg1);
    if (ret != 0) {
        return ret;
    }
    if (g_game_state.status_flags & 0x10000000) {
        ret = ivy_tendril_hit_target(arg0, 1, arg1);
        if (ret != 0) {
            return ret;
        }
    }
    return 0;
}

s32 ivy_tendril_apply_hit_stagger(s32 arg0, s32 arg1) {
    (*(s8 *)((s8 *)(arg0) + (5))) = (s8) arg1;
    (*(s8 *)((s8 *)(arg0) + (4))) = 2;
    (*(s8 *)((s8 *)(arg0) + (6))) = 0;
    (*(s8 *)((s8 *)(arg0) + (7))) = 0;
    (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
    pad_rumble_add_small(3, 0);
    return pad_rumble_add_large(4, 0xC8, 3);
}

void ivy_tendril_apply_kill(void *arg0) {
    (*(s8 *)((s8 *)(arg0) + (4))) = 3;
    (*(s8 *)((s8 *)(arg0) + (5))) = 0;
    (*(s8 *)((s8 *)(arg0) + (6))) = 0;
    (*(s8 *)((s8 *)(arg0) + (7))) = 0;
}

void ivy_tendril_set_command(void *arg0, s32 arg1, void *arg2) {
    if (!(arg1 & 0x40)) {
        (*(s8 *)((s8 *)(arg0) + (5))) = arg1;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        return;
    }
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((arg1 & 0xF) << 0x10) + 0x02000000);
}

void ivy_tendril_fade_part_tint(void *arg0) {
    s32 temp_v0;
    s32 var_a1;
    s32 var_a2;
    s32 var_t0;
    s32 var_v1;
    u32 var_t1;
    void *temp_a3;

    for (var_t1 = 0; var_t1 < 3U; var_t1++) {
        temp_a3 = (*(u8 **)((s8 *)(arg0) + (0x234))) + var_t1 * 0x178;
        temp_v0 = (*(s32 *)((s8 *)(temp_a3) + (0x60)));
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
        (*(s32 *)((s8 *)(temp_a3) + (0x60))) = (s32) (var_v1 | var_a1 | var_a2);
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

s32 ivy_tendril_register_mesh(s32 arg0, s32 arg1) {
    return skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_ivy_tendril_skin_joint_1, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_ivy_tendril_skin_joint_0, arg1));
}

void ivy_tendril_draw_mesh(void *arg0) {
    s32 *temp_s0;

    if ((*(u8 *)((s8 *)(arg0) + (0x2CC))) == 0) {
        temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        skin_blend_joint_vertices(arg0, temp_s0, &g_ivy_tendril_skin_joint_0);
        skin_blend_joint_vertices(arg0, temp_s0, &g_ivy_tendril_skin_joint_1);
        skin_submit_root_part_dl(arg0);
    }
}
