/* Merged Pure-C TU: ovl33/ovl33_mod_01 (23 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef enum G5TentacleMountMode {
    G5_TENTACLE_MOUNT_BOSS = 0,
    G5_TENTACLE_MOUNT_FIXED = 1,
    G5_TENTACLE_MOUNT_BOSS_LOWER = 2
} G5TentacleMountMode;

typedef enum G5ProbeStep {
    G5_PROBE_INIT = 0,
    G5_PROBE_EXTEND_START = 1,
    G5_PROBE_EXTEND_FULL = 2,
    G5_PROBE_HOLD = 3,
    G5_PROBE_RETRACT = 4
} G5ProbeStep;

typedef enum G5WhipStep {
    G5_WHIP_INIT = 0,
    G5_WHIP_EXTEND = 1,
    G5_WHIP_STRIKE = 2,
    G5_WHIP_SWEEP = 3,
    G5_WHIP_RECOIL = 4,
    G5_WHIP_RETRACT = 5
} G5WhipStep;

typedef enum G5LashPhase {
    G5_LASH_INIT = 0,
    G5_LASH_WINDUP = 1,
    G5_LASH_EXTEND = 2,
    G5_LASH_ACTIVE = 3,
    G5_LASH_RETRACT = 4
} G5LashPhase;

typedef enum G5WrigglePhase {
    G5_WRIGGLE_INIT = 0,
    G5_WRIGGLE_TRACK = 1
} G5WrigglePhase;

typedef enum G5ExtendStep {
    G5_EXTEND_INIT = 0,
    G5_EXTEND_HALF = 1,
    G5_EXTEND_FULL = 2
} G5ExtendStep;

typedef enum G5RetractStep {
    G5_RETRACT_INIT = 0,
    G5_RETRACT_SHRINK = 1
} G5RetractStep;

typedef enum G5SwingStep {
    G5_SWING_INIT = 0,
    G5_SWING_TRACK = 1
} G5SwingStep;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad00[0x38];
    u8 world_mtx[0x14];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    u8 pad58[0xCC];
    u16 scale_x;
    u8 pad126[0x52];
} G5MainPart;
typedef struct G5MainWork G5MainWork;
struct G5MainWork {
    u32 flags;
    u8 routine;
    u8 pad05[0x23];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x170];
    s32 anim_bank_a;
    u8 pad1A8[0x2];
    u16 form_flags;
    u8 pad1AC[0x6C];
    s32 anim_bank_b;
    u8 pad21C[0x18];
    G5MainPart *parts;
    u8 pad238[0x37];
    u8 damage_cnt;
    u8 pad270[0x44];
    u8 slot_idx;
    u8 mount_mode;
    u8 pad2B6[0x6];
    u16 ai_flags;
};
typedef struct {
    u8 pad0[0x19A60];
    u32 sys_flags;
    u8 pad1[0x19D38 - 0x19A64];
    G5MainWork *enemy_slots[2];
    G5MainWork *boss_work;
} G5MainGameState;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct G5InitWork G5InitWork;
typedef struct {
    u8 pad00[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    s16 rot_x;
} G5BossParentWork;
typedef struct {
    u8 pad00[0x18284];
    s32 morph_pool_ptr;
    u8 pad18288[0x10];
    void (*pl_hit_cb_tbl[0x40])(void);
    void (*pl_dead_cb_tbl[0x40])(void);
    u8 pad18498[0x18A0];
    G5InitWork *enemy_slots[2];
    G5BossParentWork *boss_work;
} G5InitGameState;
typedef struct {
    u32 flags;
    u8 pad04[0x34];
    u8 world_mtx[0x14];
    s32 world_x;
    union {
        s32 l;
        struct {
            s16 hi, lo;
        } s;
    } world_y;
    union {
        s32 l;
        struct {
            s16 hi, lo;
        } s;
    } world_z;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad5E[0x6E];
    u32 tint_rgba;
    u8 padD0[0x54];
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad12A[0x4E];
} G5TentaclePart;
struct G5InitWork {
    u32 flags;
    union {
        s32 w;
        struct {
            u8 routine;
            u8 sub;
            u8 phase;
            u8 step;
        } b;
    } state;
    u8 enemy_id;
    u8 pad09[0x1F];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0xF8];
    s16 hitbox0_half_x;
    s16 hitbox0_half_z;
    s16 hitbox0_ofs_x;
    s16 hitbox0_ofs_z;
    s16 hitbox0_ofs_y;
    s16 hitbox0_size_x;
    s16 hitbox0_size_z;
    s16 hitbox0_size_y;
    u8 pad13C[0x10];
    s16 hitbox1_half_x;
    s16 hitbox1_half_z;
    s16 hitbox1_ofs_x;
    s16 hitbox1_ofs_z;
    s16 hitbox1_ofs_y;
    s16 hitbox1_size_x;
    s16 hitbox1_size_z;
    s16 hitbox1_size_y;
    u8 pad15C[0x10];
    s16 hitbox2_half_x;
    s16 hitbox2_half_z;
    s16 hitbox2_ofs_x;
    s16 hitbox2_ofs_z;
    s16 hitbox2_ofs_y;
    s16 hitbox2_size_x;
    s16 hitbox2_size_z;
    s16 hitbox2_size_y;
    u8 pad17C[0x10];
    s16 hitbox3_half_x;
    s16 hitbox3_half_z;
    s16 hitbox3_ofs_x;
    s16 hitbox3_ofs_z;
    s16 hitbox3_ofs_y;
    s16 hitbox3_size_x;
    s16 hitbox3_size_z;
    s16 hitbox3_size_y;
    u8 pad19C[0xE];
    u16 form_flags;
    u8 pad1AC[0x3C];
    s32 anim_state;
    u8 pad1EC[1];
    s8 hit_param_a;
    s8 hit_param_b;
    s8 hit_param_c;
    u8 pad1F0[2];
    s16 life;
    u8 pad1F4[0x14];
    u8 shadow_work[0x2C];
    G5TentaclePart *parts;
    u8 pad238[0x24];
    s8 shadow_flags;
    s8 floor_no;
    u8 pad25E[6];
    s16 col_param_a;
    u8 pad266[2];
    s16 col_param_b;
    u8 pad26A[2];
    s16 col_param_c;
    u8 pad26E[1];
    s8 damage_cnt;
    u8 pad270[0x14];
    s32 hitbox_mode;
    u8 pad288[2];
    s16 reach_dist;
    u8 pad28C[0x18];
    void (*morph_cb)(void);
    u8 pad2A8[0xC];
    s8 slot_idx;
    s8 mount_mode;
    u8 pad2B6[6];
    s16 ai_flags;
    s8 ai_param_a;
    s8 ai_param_b;
    s16 ai_param_c;
};
typedef struct {
    u32 flags;
    u8 pad04[0x120];
    s16 scale_x;
} G5ProbePart;
typedef struct {
    u8 pad0[0x4C];
    s32 world_x;
    s32 world_y;
    s32 world_z;
} G5PlayerRootPart;
typedef struct {
    u8 pad0[0x19CB4];
    G5PlayerRootPart *player_parts;
} G5ProbeGameState;
typedef struct {
    u32 flags;
    s32 routine;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x17E];
    s32 anim_state;
    u8 pad1EC[8];
    s16 timer;
    u8 pad1F6[0x3E];
    G5ProbePart *parts;
    u8 pad238[0x24];
    u8 shadow_flags;
} G5ProbeWork;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1CB4];
        G5TentaclePart *player_parts;
        u8 pad1CB8[0x1CD0 - 0x1CB8];
        void *grabber_work;
        u8 pad1CD4[0x1CEF - 0x1CD4];
        u8 player_grab_flags;
    } s18000;
} G5WhipGameState;
typedef struct {
    u32 flags;
    union {
        s32 w;
        struct {
            u8 main, ai, sub, step;
        } b;
    } state;
    u8 pad08[0x24];
    union {
        s32 l;
        struct {
            s16 hi, lo;
        } s;
    } pos_y;
    union {
        s32 l;
        struct {
            s16 hi, lo;
        } s;
    } pos_z;
    u8 pad34[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x17E];
    s32 anim_state;
    u8 pad1EC[8];
    s16 timer;
    s16 whip_vel;
    u8 pad1F8[0xE];
    s8 bend_flag;
    s8 phase_flag;
    u8 pad208[0x2C];
    G5TentaclePart *parts;
    u8 pad238[0x24];
    u8 shadow_flags;
    u8 pad25D[0x5F];
    u16 ai_flags;
} G5TentacleActionWork;
typedef struct {
    u32 flags;
    u8 pad04[0x120];
    s16 scale_x;
} G5LashPart;
typedef struct G5LashWork G5LashWork;
struct G5LashWork {
    u8 pad0[4];
    union {
        u32 w;
        struct {
            u8 routine;
            u8 sub;
            u8 phase;
            u8 step;
        } b;
    } state;
    u8 pad08[0x5C];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x17E];
    u32 anim_state;
    u8 pad1EC[6];
    s16 life;
    s16 timer;
    u8 pad1F6[0x11];
    s8 lash_variant;
    u8 pad208[0x1C];
    u32 grapple_anim_a;
    u32 grapple_anim_b;
    u8 pad22C[8];
    G5LashPart *parts;
    u8 pad238[0x24];
    u8 shadow_flags;
    u8 pad25D[0x2F];
    u32 dist_to_player;
    u8 pad290[0x24];
    u8 slot_idx;
    u8 pad2B5[7];
    u16 ai_flags;
    u8 pad2BE[6];
    u8 active_tentacle_mask;
};
typedef struct {
    u8 pad0[0x19AE6];
    s16 player_yaw;
    u8 pad19AE8[0x1BC];
    u32 player_grapple_anim_a;
    u32 player_grapple_anim_b;
    u8 pad19CAC[0x24];
    G5LashWork *grabber_work;
    u8 pad19CD4[0x1B];
    u8 player_grab_flags;
    u8 pad19CF0[0x50];
    G5LashWork *boss_work;
} G5LashGameState;
typedef struct {
    u8 pad0[0x50];
    s32 world_y;
    s32 world_z;
} G5PlayerTargetPos;
typedef struct {
    u8 pad[0x19CB4];
    G5PlayerTargetPos *player_parts;
} G5WriggleGameState;
typedef struct {
    u8 pad0[6];
    u8 phase;
    u8 pad7[0x1E1];
    s32 anim_state;
    u8 pad1EC[8];
    s16 timer;
    s16 wriggle_timer;
    u8 pad1F8[0xE];
    s8 wriggle_mode;
} G5WriggleWork;
typedef struct {
    u8 pad0[0x19CB4];
    G5TentaclePart *player_parts;
} G5ExtendGameState;
typedef struct {
    u8 pad[0x19CB4];
    s32 *player_parts;
} G5SwingGameState;

extern SVECTOR k_g5_tentacle_mount_ofs_tbl[];
extern void (*k_g5_tentacle_main_state_tbl[])(G5MainWork *, s32, s32);
extern SVECTOR k_g5_tentacle_init_ofs_tbl[];
extern s32 k_g5_tentacle_ai_mode_tbl;
extern void (*k_g5_tentacle_mode_a_think_tbl[])(void *);
extern void (*k_g5_tentacle_mode_a_exec_tbl[])(void *, s32, s32);
extern void (*k_g5_tentacle_mode_b_exec_tbl[])();
extern s32 g_player_actor;
extern s16 k_g5_tentacle_lash_pitch_tbl[];

extern void actor_trigger_anim_sfx(G5MainWork *);
extern void g5_tentacle_update_base_hitbox(G5MainWork *);
extern void g5_tentacle_update_tip_hitbox(G5MainWork *);
extern void g5_tentacle_update_rumble(G5MainWork *);
extern s32 g5_tentacle_step_morph(s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void gte_rot_matrix_yxz(s16 *, MATRIX *);
extern void g5_tentacle_player_hit_dispatch(void);
extern void g5_tentacle_player_dead_dispatch(void);
extern s32 g5_tentacle_init_morph(G5InitWork *, s32);
extern G5InitWork *g5_tentacle_spawn_tip_hitbox(s32, G5InitWork *);
extern s32 gte_ratan(s32);
extern s32 gte_sqrt_u32(s32);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void g5_tentacle_update_chain_mtx(void *, void *);
extern void g5_tentacle_update_part_rot(void *, void *);
extern s32 actor_same_facing_hemi(G5LashWork *, void *);
extern s32 pl_apply_damage(s32, s32);
extern void sndmgr_queue_actor_sfx(s32, G5LashWork *);

void g5_tentacle_main(G5MainWork *arg0) {
    extern void gte_apply_matrix_sv_asm(void *, SVECTOR *, SVECTOR *);
    extern G5MainGameState g_game_state;

    SVECTOR sv;
    G5MainPart *p;

    if (g_game_state.sys_flags & 0x20000000) {
        return;
    }

    if (arg0->form_flags == 8) {
        g5_tentacle_update_tip_hitbox(arg0);
        arg0->flags &= ~1;
        return;
    }

    if (arg0->damage_cnt & 0x7F) {
        arg0->damage_cnt--;
    }

    if (arg0->routine != 0) {
        switch (arg0->mount_mode) {
        case G5_TENTACLE_MOUNT_BOSS:
            p = &g_game_state.boss_work->parts[2];
            sv = k_g5_tentacle_mount_ofs_tbl[arg0->slot_idx];
            gte_apply_matrix_sv_asm(p->world_mtx, &sv, &sv);
            arg0->pos_x = p->world_x + sv.vx;
            arg0->pos_y = p->world_y + sv.vy;
            arg0->pos_z = p->world_z + sv.vz;
            break;
        case G5_TENTACLE_MOUNT_FIXED:
            break;
        case G5_TENTACLE_MOUNT_BOSS_LOWER:
            p = &g_game_state.boss_work->parts[2];
            sv = k_g5_tentacle_mount_ofs_tbl[arg0->slot_idx];
            sv.vz /= 2;
            sv.vy = sv.vy / 2 - 0x514;
            if (arg0->slot_idx == 1 || arg0->slot_idx == 2) {
                sv.vy -= 0xC8;
            }
            gte_apply_matrix_sv_asm(p->world_mtx, &sv, &sv);
            arg0->pos_x = p->world_x + sv.vx;
            arg0->pos_y = p->world_y + sv.vy;
            arg0->pos_z = p->world_z + sv.vz;
            break;
        }
    }

    k_g5_tentacle_main_state_tbl[arg0->routine](arg0, arg0->anim_bank_a, arg0->anim_bank_b);
    g5_tentacle_update_rumble(arg0);

    if (!(arg0->ai_flags & 1)) {
        G5MainPart *p0 = arg0->parts;
        p0[1].scale_x = p0[0].scale_x;
        p0[2].scale_x = p0[0].scale_x;
        p0[3].scale_x = p0[0].scale_x;
    }

    actor_trigger_anim_sfx(arg0);
    g5_tentacle_update_base_hitbox(arg0);

    g_game_state.enemy_slots[arg0->slot_idx + 7]->flags |= 1;
    g_game_state.enemy_slots[arg0->slot_idx + 7]->flags &= ~0x100000;
    if (arg0->flags & 0x100000) {
        g_game_state.enemy_slots[arg0->slot_idx + 7]->flags |= 0x100000;
    }
}

void g5_tentacle_morph_callback(void *arg0) {
    if (*(*(s32 **)((s8 *)(arg0) + (0x234))) & 1) {
        g5_tentacle_step_morph((s32)arg0);
    }
}

void g5_tentacle_init(G5InitWork *arg0, s32 arg1, s32 arg2) {
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);
    extern void skelanim_step_euler_keyframe(G5InitWork *, s32, s32, s32);
    extern G5InitGameState g_game_state;

    SVECTOR sv;
    MATRIX mat;
    s32 i;
    G5TentaclePart *parts;
    G5InitWork *child;
    G5InitGameState *gs = &g_game_state;

    arg0->state.w = 0x01000000;
    arg0->life = -1;
    arg0->hit_param_a = -0x7E;
    arg0->hit_param_b = -0x7E;
    arg0->hit_param_c = -0x7E;
    arg0->col_param_c = 0;
    arg0->col_param_b = 0;
    arg0->col_param_a = 0;
    arg0->damage_cnt = 0;
    arg0->shadow_flags = 0;
    arg0->floor_no = 3;
    arg0->mount_mode = 0;
    arg0->ai_flags = 0;
    arg0->ai_param_a = 0;
    arg0->ai_param_c = 0;
    arg0->ai_param_b = 0;
    arg0->hitbox_mode = 0;

    arg0->hitbox0_ofs_x = 0;
    arg0->hitbox0_ofs_y = -0x1F4;
    arg0->hitbox0_ofs_z = 0;
    arg0->hitbox0_size_x = 0x1F4;
    arg0->hitbox0_size_y = 0x1F4;
    arg0->hitbox0_size_z = 0x1F4;
    arg0->hitbox0_half_x = 0x1F4;
    arg0->hitbox0_half_z = 0x1F4;

    arg0->hitbox1_ofs_x = 0;
    arg0->hitbox1_ofs_y = -0x1F4;
    arg0->hitbox1_ofs_z = 0;
    arg0->hitbox1_size_x = 0x4B0;
    arg0->hitbox1_size_y = 0x1F4;
    arg0->hitbox1_size_z = 0x4B0;
    arg0->flags |= 8;
    arg0->hitbox1_half_x = 0x4B0;
    arg0->hitbox1_half_z = 0x4B0;

    arg0->hitbox2_size_x = 0x258;
    arg0->hitbox2_size_z = 0x258;
    arg0->hitbox2_half_x = 0x258;
    arg0->hitbox2_half_z = 0x258;
    arg0->hitbox3_size_x = 0x2BC;
    arg0->hitbox3_size_z = 0x2BC;
    arg0->hitbox3_half_x = 0x2BC;
    arg0->hitbox3_half_z = 0x2BC;

    arg0->hitbox2_ofs_x = 0;
    arg0->hitbox2_ofs_y = -0x1F4;
    arg0->hitbox2_ofs_z = 0;
    arg0->hitbox2_size_y = 0x1F4;
    arg0->hitbox3_ofs_x = 0;
    arg0->hitbox3_ofs_y = -0x1F4;
    arg0->hitbox3_ofs_z = 0;
    arg0->hitbox3_size_y = 0x1F4;

    shadow_alloc_slot(arg0->shadow_work, 0, 0, 0, &arg0->parts->world_x);

    for (i = 3; arg0 != gs->enemy_slots[i]; i++) {
    }
    arg0->slot_idx = i - 3;

    if (arg0->form_flags == 8) {
        arg0->hitbox_mode = 4;
        arg0->hitbox0_size_x = 0x320;
        arg0->hitbox0_size_z = 0x320;
        arg0->hitbox0_half_x = 0x320;
        arg0->hitbox0_half_z = 0x320;
        arg0->hitbox1_size_x = 0x258;
        arg0->hitbox1_size_z = 0x258;
        arg0->hitbox1_half_x = 0x258;
        arg0->hitbox1_half_z = 0x258;
        arg0->hitbox2_size_x = 0x258;
        arg0->hitbox2_size_z = 0x258;
        arg0->hitbox2_half_x = 0x258;
        arg0->hitbox2_half_z = 0x258;
        arg0->hitbox3_size_x = 0x258;
        arg0->hitbox3_size_z = 0x258;
        arg0->hitbox3_half_x = 0x258;
        arg0->hitbox3_half_z = 0x258;
        return;
    }

    arg0->reach_dist = 0x320;
    arg0->anim_state = 0;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);

    g_game_state.pl_hit_cb_tbl[arg0->enemy_id - 0x10] = g5_tentacle_player_hit_dispatch;
    g_game_state.pl_dead_cb_tbl[arg0->enemy_id - 0x10] = g5_tentacle_player_dead_dispatch;
    arg0->flags |= 0xC;
    parts = arg0->parts;
    parts[0].tint_rgba = 0x808080FF;
    parts[0].flags |= 0x4400;
    parts[0].scale_x = 0;
    parts[0].scale_y = 0x1000;
    parts[0].scale_z = 0x1000;
    parts[1].flags |= 0x4800;
    parts[1].scale_x = 0;
    parts[1].scale_y = 0x1000;
    parts[1].scale_z = 0x1000;
    parts[2].flags |= 0x4800;
    parts[2].scale_x = 0;
    parts[2].scale_y = 0x1000;
    parts[2].scale_z = 0x1000;
    parts[3].flags |= 0x4800;
    parts[3].scale_x = 0;
    parts[3].scale_y = 0x1000;
    parts[3].scale_z = 0x1000;
    if (arg0->pos_y == 0) {
        g_game_state.morph_pool_ptr = g5_tentacle_init_morph(arg0, g_game_state.morph_pool_ptr);
    }

    arg0->morph_cb = g5_tentacle_morph_callback;
    if ((arg0->form_flags & 0xFFF) == 0) {
        sv = k_g5_tentacle_init_ofs_tbl[i];
        gte_rot_matrix_yxz(&gs->boss_work->rot_x, &mat);
        gte_apply_matrix_sv_asm(&mat, &sv, &sv);
        arg0->pos_x = gs->boss_work->pos_x + sv.vx;
        arg0->pos_y = gs->boss_work->pos_y + sv.vy;
        arg0->pos_z = gs->boss_work->pos_z + sv.vz;
    }

    arg0->state.b.sub = 8;
    child = g5_tentacle_spawn_tip_hitbox(0x34, arg0);
    child->flags = 0;
    child->form_flags = 8;
    g5_tentacle_init(child, arg1, arg2);
    if ((arg0->form_flags & 0xFFF) == 1) {
        arg0->state.b.sub = 0xF;
        arg0->mount_mode = 1;
    }
}

void g5_tentacle_ai_dispatch(void *arg0) {
    ((s32 (*)()) (&k_g5_tentacle_ai_mode_tbl)[(*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x3F])();
}

void g5_tentacle_mode_a_dispatch(void *arg0, s32 arg1, s32 arg2) {
    k_g5_tentacle_mode_a_think_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0);
    k_g5_tentacle_mode_a_exec_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void g5_tentacle_mode_b_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_g5_tentacle_lash_frame_tbl[])();

    ((void (*)(void *))k_g5_tentacle_lash_frame_tbl[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0);
    ((void (*)(void *, s32, s32))k_g5_tentacle_mode_b_exec_tbl[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void g5_tentacle_idle_think_noop(void) {

}

void g5_tentacle_idle(void *arg0) {
    extern s32 actor_rand_u8(void);

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x3F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) &= 0xFD;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((actor_rand_u8() & 0x3F) + 0x3C);
        *(*(s32 **)((s8 *)(arg0) + (0x234))) &= ~1;
    }
}

void g5_tentacle_probe_think_noop(void) {

}

void g5_tentacle_probe_thrust(G5ProbeWork *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern s32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(G5ProbeWork *, s32, s32, s32);
    extern G5ProbeGameState g_game_state;

    G5ProbePart *p = arg0->parts;
    G5PlayerRootPart *sub;
    s32 dy, dz;

    switch (*((u8 *)&arg0->routine + 2)) {
    case G5_PROBE_INIT:
        p = arg0->parts;
        arg0->anim_state = 0x09000000;
        *((u8 *)&arg0->routine + 2) = 1;
        arg0->shadow_flags &= ~2;
        p->flags |= 1;
        sub = g_game_state.player_parts;
        dy = sub->world_y - arg0->pos_y;
        dz = sub->world_z - arg0->pos_z;
        arg0->rot_z = gte_ratan((gte_sqrt_u32((dy * dy) + (dz * dz)) << 12) / (sub->world_x - arg0->pos_x));
        sub = g_game_state.player_parts;
        arg0->rot_x = actor_atan2_xz(
            *((s16 *)&arg0->pos_y + 1),
            (s16)(-*((s16 *)&arg0->pos_z + 1)),
            *((s16 *)&sub->world_y + 1),
            (s16)(-*((s16 *)&sub->world_z + 1))
        );
    case G5_PROBE_EXTEND_START:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        p->scale_x += 0x100;
        if (p->scale_x > 0x800) {
            *((u8 *)&arg0->routine + 2) = 2;
            arg0->anim_state = 0xF00;
        }
        break;
    case G5_PROBE_EXTEND_FULL:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        p->scale_x += 0x100;
        if (p->scale_x > 0x1000) {
            p->scale_x = 0x1000;
            *((u8 *)&arg0->routine + 2) = 3;
            arg0->timer = (actor_rand_u8() & 0xF) + 0xA;
        }
        break;
    case G5_PROBE_HOLD:
        if (--arg0->timer == -1) {
            *((u8 *)&arg0->routine + 2) = 4;
            arg0->anim_state = 0xF00;
        }
        break;
    case G5_PROBE_RETRACT:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x7D);
        p->scale_x -= 0x200;
        if (p->scale_x < 0) {
            p->scale_x = 0;
            arg0->routine = 0x01000000;
        }
        break;
    }
}

void g5_tentacle_whip_think_noop(void) {

}

void g5_tentacle_whip_strike(G5TentacleActionWork *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void gte_apply_matrix_sv_asm(void *, SVECTOR *, SVECTOR *);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern G5WhipGameState g_game_state;
    extern s32 g_player_state_word;

    SVECTOR sv;
    G5TentaclePart *p;
    G5TentaclePart *p2;

    p = arg0->parts;
    switch (arg0->state.b.sub) {
    case G5_WHIP_INIT:
        arg0->anim_state = 0;
        arg0->state.b.sub = 1;
        arg0->shadow_flags &= 0xFD;
        p = arg0->parts;
        p->flags |= 1;
        actor_turn_toward_xz(arg0, g_game_state.s18000.player_parts->world_x, g_game_state.s18000.player_parts->world_z.l, 0x800);
        arg0->rot_z = -0x40;
        arg0->whip_vel = 0x28;
        arg0->bend_flag = 0;
        arg0->timer = 0;
        arg0->rot_x = 0;
        arg0->phase_flag = 0;
        /* fallthrough */
    case G5_WHIP_EXTEND:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        p->scale_x += arg0->timer;
        arg0->timer += 2;
        if (p->scale_x > 0xDDC) {
            arg0->state.b.sub = 2;
            arg0->anim_state = 0x01003F00;
        }
        if (p->scale_x > 0x800 && arg0->phase_flag == 0) {
            arg0->anim_state = 0x09003F00;
            arg0->phase_flag = 1;
        }
        if (arg0->bend_flag == 0) {
            arg0->rot_z -= arg0->whip_vel;
            arg0->whip_vel--;
        }
        break;
    case G5_WHIP_STRIKE:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        p->scale_x += arg0->timer;
        if (p->scale_x > 0x1000) {
            p->scale_x = 0x1000;
            arg0->state.b.sub = 3;
            arg0->timer = (actor_rand_u8() & 0xF) + 0xA;
        }
        if (arg0->bend_flag == 0) {
            arg0->rot_z -= arg0->whip_vel;
            arg0->whip_vel -= 8;
        }
        g5_tentacle_update_chain_mtx(arg0, arg0->parts);
        p2 = arg0->parts;
        sv.vx = 0x5DC;
        sv.vy = 0;
        sv.vz = 0;
        p = &p2[3];
        gte_apply_matrix_sv_asm(p2[3].world_mtx, &sv, &sv);
        sv.vy += p->world_y.s.lo;
        sv.vz += p->world_z.s.lo;
        if (sv.vy > -0x190 && arg0->bend_flag == 0) {
            arg0->state.b.sub = 4;
            arg0->timer = (actor_rand_u8() & 0xF) + 0x1E;
            arg0->bend_flag = 1;
            arg0->whip_vel = 0x40;
        }
        if ((arg0->ai_flags & 2) && g_game_state.s18000.player_grab_flags == 0) {
            g_player_state_word = 0x02020000;
            g_game_state.s18000.player_grab_flags |= 0x80;
            g_game_state.s18000.grabber_work = arg0;
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(0xA, 0xFA, 0);
        }
        if (sv.vz < -0x6978) {
            arg0->rot_y -= 0x20;
        }
        if (sv.vz > -0x4D58) {
            arg0->rot_y += 0x20;
        }
        break;
    case G5_WHIP_SWEEP:
        if (arg0->bend_flag == 0) {
            arg0->rot_z -= arg0->whip_vel;
            arg0->whip_vel -= 8;
        }
        g5_tentacle_update_chain_mtx(arg0, arg0->parts);
        p2 = arg0->parts;
        sv.vx = 0x5DC;
        sv.vy = 0;
        sv.vz = 0;
        p = &p2[3];
        gte_apply_matrix_sv_asm(p2[3].world_mtx, &sv, &sv);
        sv.vy += p->world_y.s.lo;
        sv.vz += p->world_z.s.lo;
        if (sv.vz < -0x6978) {
            arg0->rot_y -= 0x20;
        }
        if (sv.vz > -0x4D58) {
            arg0->rot_y += 0x20;
        }
        if (sv.vy > -0x190 && arg0->bend_flag == 0) {
            arg0->bend_flag = 1;
            arg0->whip_vel = 0x40;
            arg0->timer = (actor_rand_u8() & 0xF) + 0x14;
            arg0->state.b.sub = 4;
        }
        if ((arg0->ai_flags & 2) && g_game_state.s18000.player_grab_flags == 0) {
            g_player_state_word = 0x02020000;
            g_game_state.s18000.player_grab_flags |= 0x80;
            g_game_state.s18000.grabber_work = arg0;
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(0xA, 0xFA, 0);
        }
        break;
    case G5_WHIP_RECOIL:
        if (--arg0->timer == -1) {
            arg0->state.b.sub = 5;
            arg0->anim_state = 0x3F00;
            arg0->timer = 8;
        }
        p = arg0->parts;
        p[0].rot_z += arg0->whip_vel;
        p[1].rot_z -= arg0->whip_vel;
        p[2].rot_z -= arg0->whip_vel;
        p[3].rot_z -= arg0->whip_vel >> 1;
        arg0->whip_vel -= arg0->bend_flag * 2;
        g5_tentacle_update_part_rot(arg0, arg0->parts);
        p = arg0->parts;
        if ((((arg0->rot_z + p[0].rot_z + p[1].rot_z + p[2].rot_z + p[3].rot_z) & 0xFFF) > 0x800) &&
            (((arg0->rot_z + p[0].rot_z + p[1].rot_z + p[2].rot_z + p[3].rot_z) & 0xFFF) < 0x1000)) {
            p[0].rot_z -= arg0->whip_vel;
            p[1].rot_z += arg0->whip_vel;
            p[2].rot_z += arg0->whip_vel;
            p[3].rot_z += arg0->whip_vel >> 1;
            g5_tentacle_update_part_rot(arg0, arg0->parts);
            arg0->whip_vel = 0;
            arg0->bend_flag = 0;
            arg0->timer = 5;
        }
        break;
    case G5_WHIP_RETRACT:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        p->scale_x -= arg0->timer;
        arg0->timer += 8;
        arg0->rot_z += 4;
        if (p->scale_x < 0) {
            p->scale_x = 0;
            arg0->state.w = 0x01000000;
        }
        break;
    }
}

void g5_tentacle_lash_think_noop(void) {

}

void g5_tentacle_lash_attack(G5LashWork *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern u32 skelanim_step_euler_keyframe(G5LashWork *, s32, s32, s32);
    extern G5LashGameState g_game_state;
    extern u32 g_player_state_word;
    extern u8 k_g5_tentacle_lash_frame_tbl[][4];

    G5LashPart *p = arg0->parts;

    switch (arg0->state.b.phase) {
    case G5_LASH_INIT:
        p = arg0->parts;
        arg0->anim_state = 0;
        arg0->shadow_flags &= ~2;
        arg0->state.b.phase = 1;
        p->flags |= 1;
        arg0->rot_z = -0x240;
        arg0->rot_y = 0;
        arg0->rot_x = k_g5_tentacle_lash_pitch_tbl[arg0->slot_idx];
        g_game_state.boss_work->active_tentacle_mask |= 1 << (arg0->slot_idx + 4);
        sndmgr_queue_actor_sfx(0, arg0);
    case G5_LASH_WINDUP:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        p->scale_x += 0x40;
        if (p->scale_x > 0xC00) {
            arg0->state.b.phase = 2;
            arg0->lash_variant = actor_rand_u8() & 1;
            arg0->anim_state = ((arg0->lash_variant + 7) << 24) + 0x1F00;
        }
        if (p->scale_x >= 0x7E9) {
            arg0->rot_z += 0x20;
            if (arg0->rot_z > 0x20) {
                arg0->rot_z = 0x20;
            }
        }
        break;
    case G5_LASH_EXTEND:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        p->scale_x += 0x40;
        if (p->scale_x > 0x1000) {
            p->scale_x = 0x1000;
            arg0->state.b.phase = 3;
            arg0->timer = (actor_rand_u8() & 0xF) + 10;
        }
        if (k_g5_tentacle_lash_frame_tbl[arg0->lash_variant][0] < *((u8 *)arg0 + 0x1E9) &&
            *((u8 *)arg0 + 0x1E9) < k_g5_tentacle_lash_frame_tbl[arg0->lash_variant][1]) {
            arg0->rot_z += 8;
        }
        break;
    case G5_LASH_ACTIVE:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            arg0->state.b.phase = 4;
            arg0->anim_state = 0x1F00;
        }
        if (k_g5_tentacle_lash_frame_tbl[arg0->lash_variant][0] < *((u8 *)arg0 + 0x1E9) &&
            *((u8 *)arg0 + 0x1E9) < k_g5_tentacle_lash_frame_tbl[arg0->lash_variant][1]) {
            arg0->rot_z += 8;
        }
        if (k_g5_tentacle_lash_frame_tbl[arg0->lash_variant][2] < *((u8 *)arg0 + 0x1E9) &&
            *((u8 *)arg0 + 0x1E9) < k_g5_tentacle_lash_frame_tbl[arg0->lash_variant][3]) {
            arg0->rot_z += 4;
            if ((arg0->ai_flags & 4) && g_game_state.player_grab_flags == 0 && g_game_state.boss_work->life >= 0) {
                if (pl_apply_damage(15, 0) == 2) {
                    g_player_state_word = 0x03000000;
                } else {
                    s32 t = actor_same_facing_hemi(arg0, &g_player_actor);
                    g_player_state_word = ((~t & 1) << 16) + 0x05000000;
                    if (arg0->dist_to_player > 6000) {
                        g_player_state_word = 0x05020000;
                        g_game_state.player_yaw = 0xD80;
                        if (arg0->slot_idx < 2) {
                            g_game_state.player_yaw = 0x280;
                        }
                    }
                }
                g_game_state.grabber_work = arg0;
                g_game_state.player_grab_flags |= 0x80;
                g_game_state.player_grapple_anim_a = arg0->grapple_anim_a;
                g_game_state.player_grapple_anim_b = arg0->grapple_anim_b;
                sndmgr_queue_actor_sfx(3, arg0);
                pad_rumble_add_small(3, 0);
                pad_rumble_add_large(10, 250, 0);
            }
        }
        break;
    case G5_LASH_RETRACT:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        p->scale_x -= 0x40;
        if (p->scale_x < 0) {
            p->scale_x = 0;
            arg0->state.w = 0x01000000;
            g_game_state.boss_work->active_tentacle_mask &= ~(1 << (arg0->slot_idx + 4));
        }
        break;
    }
}

void g5_tentacle_wriggle_think_noop(void) {

}

void g5_tentacle_wriggle_track(G5WriggleWork *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern void g5_tentacle_turn_pitch(void *, s32, s32, s32);
    extern G5WriggleGameState g_game_state;

    u32 r0, r1;

    switch (arg0->phase) {
    case G5_WRIGGLE_INIT:
        arg0->anim_state = (((actor_rand_u8() & 3) + 9) << 24) + ((((actor_rand_u8() & 0xFF) % 90) & 0xFF) << 16) + 0x3F00;
        arg0->phase = 1;
        arg0->wriggle_timer = (actor_rand_u8() & 0xF) + 60;
        arg0->wriggle_mode = 3;
    case G5_WRIGGLE_TRACK:
        g5_tentacle_turn_pitch(arg0, g_game_state.player_parts->world_y, g_game_state.player_parts->world_z, 8);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        if (--arg0->wriggle_timer == -1) {
            arg0->anim_state = (((((actor_rand_u8() & 0xFF) % 3) & 0xFF) + 9) << 24) + ((((actor_rand_u8() & 0xFF) % 90) & 0xFF) << 16) + 0x3F00;
            arg0->timer = (actor_rand_u8() & 0xF) + 60;
        }
        break;
    }
}

void g5_tentacle_extend_think_noop(void) {

}

void g5_tentacle_extend(G5TentacleActionWork *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz();
    extern s32 skelanim_step_euler_keyframe();
    extern G5ExtendGameState g_game_state;

    G5TentaclePart *s0;

    s0 = arg0->parts;
    switch (arg0->state.b.sub) {
    case G5_EXTEND_INIT:
        arg0->anim_state = 0;
        arg0->state.b.sub = 1;
        s0->flags |= 1;
        arg0->rot_z = -0x20;
        arg0->rot_y = 0;
        arg0->rot_x = actor_atan2_xz(
            arg0->pos_y.s.lo,
            (s16)-arg0->pos_z.s.lo,
            g_game_state.player_parts->world_y.s.lo,
            (s16)-g_game_state.player_parts->world_z.s.lo);
    case G5_EXTEND_HALF:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        s0->scale_x += 0x40;
        if (s0->scale_x >= 0x801) {
            arg0->state.b.sub = 2;
            arg0->anim_state = 0x09001F00;
        }
        break;
    case G5_EXTEND_FULL:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        s0->scale_x += 0x40;
        if (s0->scale_x >= 0x1001) {
            s0->scale_x = 0x1000;
            arg0->state.w = 0x01040000;
        }
        break;
    }
}

void g5_tentacle_retract_think_noop(void) {

}

void g5_tentacle_retract(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;
    u8 temp_v1;
    void *temp_s0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x234)));
    switch (temp_v1) {                              
    case G5_RETRACT_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x1F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        
    case G5_RETRACT_SHRINK:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        temp_v0 = (*(u16 *)((s8 *)(temp_s0) + (0x124))) - 0x40;
        (*(u16 *)((s8 *)(temp_s0) + (0x124))) = temp_v0;
        if ((s16)temp_v0 < 0) {
            (*(u16 *)((s8 *)(temp_s0) + (0x124))) = 0U;
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        }
        return;
    }
}

void g5_tentacle_swing_think_noop(void) {

}

void g5_tentacle_swing_track(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();
    extern s32 g5_tentacle_turn_pitch();
    extern G5SwingGameState g_game_state;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case G5_SWING_INIT:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x07001F00;
    case G5_SWING_TRACK:
        g5_tentacle_turn_pitch(arg0, (*(s32 *)((s8 *)(g_game_state.player_parts) + (0x50))) - 0x1F4, (*(s32 *)((s8 *)(g_game_state.player_parts) + (0x54))), 0x40);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01040000;
        }
        break;
    }
}

void g5_tentacle_anchor_think_noop(void) {

}
