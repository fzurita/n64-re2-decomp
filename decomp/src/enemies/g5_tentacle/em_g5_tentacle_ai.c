/* enemies/g5_tentacle/em_g5_tentacle_ai.c (23 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define G5_SYS_FLG_PAUSED           0x20000000
#define G5_BE_FLG_TIP_MIRROR        0x100000
#define G5_BE_FLG_INIT_COLLIDE      0xC
#define G5_FORM_TIP_HITBOX          8
#define G5_FORM_TYPE_MASK           0xFFF
#define G5_MOUNT_LOWER_Y_OFS        0x514
#define G5_MOUNT_LOWER_INNER_Y_OFS  0xC8
#define G5_HIT_PARAM_DEFAULT        (-0x7E)
#define G5_HB_BASE_DIM              0x1F4
#define G5_HB_WIDE_DIM              0x4B0
#define G5_HB_MID_DIM               0x258
#define G5_HB_TIP_DIM               0x2BC
#define G5_HB_ALT_TIP_DIM           0x320
#define G5_REACH_DIST_DEFAULT       0x320
#define G5_TINT_DEFAULT_RGBA        0x808080FF
#define G5_PART_FLG_ROOT            0x4400
#define G5_PART_FLG_SEG             0x4800
#define G5_TIP_SPAWN_WORK_ID        0x34
#define G5_SUB_INIT_DEFAULT         8
#define G5_SUB_INIT_FIXED           0xF
#define G5_SHADOW_FLG_HIDE_CLR      0xFD

#define G5_ANIM_IDLE_BLEND          0x3F00
#define G5_ANIM_SHORT_BLEND         0xF00
#define G5_ANIM_MED_BLEND           0x1F00
#define G5_ANIM_PROBE_INIT          0x09000000
#define G5_ANIM_WHIP_STRIKE         0x01003F00
#define G5_ANIM_WHIP_MID            0x09003F00
#define G5_ANIM_EXTEND_FULL         0x09001F00
#define G5_ANIM_SWING_TRACK         0x07001F00
#define G5_ANIM_RATE_SLOW           0x40
#define G5_ANIM_RATE_RETRACT        0x7D
#define G5_ANIM_RATE_MED            0x80
#define G5_ANIM_RATE_FAST           0x100

#define G5_IDLE_TIMER_BASE          0x3C
#define G5_HOLD_TIMER_BASE          0xA
#define G5_RECOIL_TIMER_STRIKE      0x1E
#define G5_RECOIL_TIMER_SWEEP       0x14
#define G5_SCALE_STEP_SLOW          0x40
#define G5_SCALE_STEP_PROBE         0x100
#define G5_SCALE_STEP_RETRACT       0x200
#define G5_SCALE_WHIP_STRIKE        0xDDC
#define G5_SCALE_LASH_ROT_START     0x7E9
#define G5_SCALE_LASH_WINDUP        0xC00
#define G5_SCALE_HALF_EXCL          0x801
#define G5_SCALE_FULL_EXCL          0x1001

#define G5_WHIP_INIT_ROTZ           (-0x40)
#define G5_WHIP_INIT_VEL            0x28
#define G5_WHIP_RECOIL_VEL          0x40
#define G5_WHIP_TIP_REACH_X         0x5DC
#define G5_WHIP_FLOOR_HIT_Y         (-0x190)
#define G5_WHIP_WALL_Z_MIN          (-0x6978)
#define G5_WHIP_WALL_Z_MAX          (-0x4D58)
#define G5_WHIP_WALL_TURN_STEP      0x20
#define G5_PL_STATE_WHIP_HIT        0x02020000
#define G5_PL_STATE_GRAPPLE_BASE    0x05000000
#define G5_PL_STATE_GRAPPLE_FAR     0x05020000
#define G5_PL_GRAB_FLAG             0x80
#define G5_PL_GRAPPLE_YAW_RIGHT     0xD80
#define G5_PL_GRAPPLE_YAW_LEFT      0x280
#define G5_PL_GRAPPLE_FAR_DIST      6000
#define G5_RUMBLE_HIT_CH            0xA
#define G5_RUMBLE_HIT_AMP           0xFA
#define G5_LASH_INIT_ROTZ           (-0x240)
#define G5_LASH_ROTZ_STEP           0x20
#define G5_LASH_ROTZ_MAX            0x20
#define G5_LASH_DAMAGE              15
#define G5_EXTEND_INIT_ROTZ         (-0x20)
#define G5_RTN_WRIGGLE_IDLE         0x01040000
#define G5_SWING_TARGET_Y_OFS       0x1F4
#define G5_SWING_PITCH_STEP         0x40
#define G5_WRIGGLE_FRAME_MOD        90
#define G5_WRIGGLE_TIMER_BASE       60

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
    F5_PTR_CELL(G5MainPart) parts;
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
    F5_PTR_CELL(G5MainWork) enemy_slots[2];
    F5_PTR_CELL(G5MainWork) boss_work;
} G5MainGameState;
typedef struct {
    s16 m[3][3];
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
typedef void (*G5PlayerCbFn)(void *);
typedef struct {
    u8 pad00[0x18284];
    s32 morph_pool_ptr;
    u8 pad18288[0x10];
    F5_FPTR_CELL(G5PlayerCbFn) pl_hit_cb_tbl[0x40];
    F5_FPTR_CELL(G5PlayerCbFn) pl_dead_cb_tbl[0x40];
    u8 pad18498[0x18A0];
    F5_PTR_CELL(G5InitWork) enemy_slots[2];
    F5_PTR_CELL(G5BossParentWork) boss_work;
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
typedef void (*G5MorphCbFn)(void);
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
    F5_PTR_CELL(G5TentaclePart) parts;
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
    F5_FPTR_CELL(G5MorphCbFn) morph_cb;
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
} G5PlayerRootPart;
typedef struct {
    u8 pad0[0x19CB4];
    F5_PTR_CELL(G5PlayerRootPart) player_parts;
} G5ProbeGameState;
typedef struct {
    u32 flags;
    union {
        s32 w;
        struct {
            u8 main, ai, sub, step;
        } b;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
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
    u8 pad1F6[0x3E];
    F5_PTR_CELL(G5ProbePart) parts;
    u8 pad238[0x24];
    u8 shadow_flags;
} G5ProbeWork;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1CB4];
        F5_PTR_CELL(G5TentaclePart) player_parts;
        u8 pad1CB8[0x1CD0 - 0x1CB8];
        F5_PTR_CELL(void) grabber_work;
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
    F5_PTR_CELL(G5TentaclePart) parts;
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
    union {
        u32 w;
        struct {
            u8 b0;
            u8 anim_frame;
            u8 b2;
            u8 b3;
        } b;
    } anim_state;
    u8 pad1EC[6];
    s16 life;
    s16 timer;
    u8 pad1F6[0x11];
    s8 lash_variant;
    u8 pad208[0x1C];
    u32 grapple_anim_a;
    u32 grapple_anim_b;
    u8 pad22C[8];
    F5_PTR_CELL(G5LashPart) parts;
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
    F5_PTR_CELL(G5LashWork) grabber_work;
    u8 pad19CD4[0x1B];
    u8 player_grab_flags;
    u8 pad19CF0[0x50];
    F5_PTR_CELL(G5LashWork) boss_work;
} G5LashGameState;
typedef struct {
    u8 pad0[0x50];
    s32 world_y;
    s32 world_z;
} G5PlayerTargetPos;
typedef struct {
    u8 pad[0x19CB4];
    F5_PTR_CELL(G5PlayerTargetPos) player_parts;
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
    F5_PTR_CELL(G5TentaclePart) player_parts;
} G5ExtendGameState;
typedef struct {
    u8 pad[0x19CB4];
    F5_PTR_CELL(G5PlayerTargetPos) player_parts;
} G5SwingGameState;
typedef s32 (*G5TentacleAiModeFn)();
typedef void (*G5TentacleModeBThinkFn)(void *);
typedef void (*G5TentacleModeBExecFn)(void *, s32, s32);

extern SVECTOR k_g5_tentacle_mount_ofs_tbl[];
typedef void (*k_g5_tentacle_main_state_tbl_PcFn)(G5MainWork *, s32, s32);
extern F5_FPTR_CELL(k_g5_tentacle_main_state_tbl_PcFn) k_g5_tentacle_main_state_tbl[];
extern SVECTOR k_g5_tentacle_init_ofs_tbl[];
extern s32 k_g5_tentacle_ai_mode_tbl;
typedef void (*k_g5_tentacle_mode_a_think_tbl_PcFn)(void *);
extern F5_FPTR_CELL(k_g5_tentacle_mode_a_think_tbl_PcFn) k_g5_tentacle_mode_a_think_tbl[];
typedef void (*k_g5_tentacle_mode_a_exec_tbl_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_g5_tentacle_mode_a_exec_tbl_PcFn) k_g5_tentacle_mode_a_exec_tbl[];
extern F5_FPTR_CELL(G5TentacleModeBExecFn) k_g5_tentacle_mode_b_exec_tbl[];
extern u8 k_g5_tentacle_lash_frame_tbl[][4];
extern s32 g_player_actor;
extern u32 g_player_state_word;
extern s16 k_g5_tentacle_lash_pitch_tbl[];
extern u8 g_game_state[];

extern void actor_trigger_anim_sfx(G5MainWork *);
extern void g5_tentacle_update_base_hitbox(G5MainWork *);
extern void g5_tentacle_update_tip_hitbox(G5MainWork *);
extern void g5_tentacle_update_rumble(G5MainWork *);
extern void g5_tentacle_step_morph(void *);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void gte_rot_matrix_yxz(s16 *, MATRIX *);
extern void gte_apply_matrix_sv_asm(void *, SVECTOR *, SVECTOR *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern u32 actor_rand_u8(void);
extern s32 actor_atan2_xz(s32, s32, s32, s32);
extern void g5_tentacle_turn_pitch(void *, s32, s32, s32);
extern void g5_tentacle_player_hit_dispatch(void *);
extern void g5_tentacle_player_dead_dispatch(void *);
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

void g5_tentacle_main(G5MainWork *tentacle) {
    SVECTOR sv;
    G5MainPart *p;

    if (((G5MainGameState *)g_game_state)->sys_flags & G5_SYS_FLG_PAUSED) {
        return;
    }

    if (tentacle->form_flags == G5_FORM_TIP_HITBOX) {
        g5_tentacle_update_tip_hitbox(tentacle);
        tentacle->flags &= ~1;
        return;
    }

    if (tentacle->damage_cnt & BIT_MASK_7) {
        tentacle->damage_cnt--;
    }

    if (tentacle->routine != 0) {
        switch (tentacle->mount_mode) {
        case G5_TENTACLE_MOUNT_BOSS:
            p = &F5_PTR_GET(F5_PTR_GET(((G5MainGameState *)g_game_state)->boss_work, G5MainWork)->parts, G5MainPart)[2];
            sv = k_g5_tentacle_mount_ofs_tbl[tentacle->slot_idx];
            gte_apply_matrix_sv_asm(p->world_mtx, &sv, &sv);
            tentacle->pos_x = p->world_x + sv.vx;
            tentacle->pos_y = p->world_y + sv.vy;
            tentacle->pos_z = p->world_z + sv.vz;
            break;
        case G5_TENTACLE_MOUNT_FIXED:
            break;
        case G5_TENTACLE_MOUNT_BOSS_LOWER:
            p = &F5_PTR_GET(F5_PTR_GET(((G5MainGameState *)g_game_state)->boss_work, G5MainWork)->parts, G5MainPart)[2];
            sv = k_g5_tentacle_mount_ofs_tbl[tentacle->slot_idx];
            sv.vz /= 2;
            sv.vy = sv.vy / 2 - G5_MOUNT_LOWER_Y_OFS;
            if (tentacle->slot_idx == 1 || tentacle->slot_idx == 2) {
                sv.vy -= G5_MOUNT_LOWER_INNER_Y_OFS;
            }
            gte_apply_matrix_sv_asm(p->world_mtx, &sv, &sv);
            tentacle->pos_x = p->world_x + sv.vx;
            tentacle->pos_y = p->world_y + sv.vy;
            tentacle->pos_z = p->world_z + sv.vz;
            break;
        }
    }

    F5_FPTR_GET(k_g5_tentacle_main_state_tbl[tentacle->routine], k_g5_tentacle_main_state_tbl_PcFn)(tentacle, tentacle->anim_bank_a, tentacle->anim_bank_b);
    g5_tentacle_update_rumble(tentacle);

    if (!(tentacle->ai_flags & 1)) {
        G5MainPart *p0 = F5_PTR_GET(tentacle->parts, G5MainPart);
        p0[1].scale_x = p0[0].scale_x;
        p0[2].scale_x = p0[0].scale_x;
        p0[3].scale_x = p0[0].scale_x;
    }

    actor_trigger_anim_sfx(tentacle);
    g5_tentacle_update_base_hitbox(tentacle);

    F5_PTR_GET(((G5MainGameState *)g_game_state)->enemy_slots[tentacle->slot_idx + 7], G5MainWork)->flags |= 1;
    F5_PTR_GET(((G5MainGameState *)g_game_state)->enemy_slots[tentacle->slot_idx + 7], G5MainWork)->flags &= ~G5_BE_FLG_TIP_MIRROR;
    if (tentacle->flags & G5_BE_FLG_TIP_MIRROR) {
        F5_PTR_GET(((G5MainGameState *)g_game_state)->enemy_slots[tentacle->slot_idx + 7], G5MainWork)->flags |= G5_BE_FLG_TIP_MIRROR;
    }
}

void g5_tentacle_morph_callback(G5TentacleActionWork *tentacle) {
    if (F5_PTR_GET(tentacle->parts, G5TentaclePart)->flags & 1) {
        g5_tentacle_step_morph(tentacle);
    }
}

void g5_tentacle_init(G5InitWork *tentacle, s32 anim_tbl, s32 anim_data) {
    SVECTOR sv;
    MATRIX mat;
    s32 i;
    G5TentaclePart *parts;
    G5InitWork *child;
    G5InitGameState *gs = (G5InitGameState *)g_game_state;

    tentacle->state.w = RE2_RTN_MOVE_0;
    tentacle->life = -1;
    tentacle->hit_param_a = G5_HIT_PARAM_DEFAULT;
    tentacle->hit_param_b = G5_HIT_PARAM_DEFAULT;
    tentacle->hit_param_c = G5_HIT_PARAM_DEFAULT;
    tentacle->col_param_c = 0;
    tentacle->col_param_b = 0;
    tentacle->col_param_a = 0;
    tentacle->damage_cnt = 0;
    tentacle->shadow_flags = 0;
    tentacle->floor_no = 3;
    tentacle->mount_mode = 0;
    tentacle->ai_flags = 0;
    tentacle->ai_param_a = 0;
    tentacle->ai_param_c = 0;
    tentacle->ai_param_b = 0;
    tentacle->hitbox_mode = 0;

    tentacle->hitbox0_ofs_x = 0;
    tentacle->hitbox0_ofs_y = -G5_HB_BASE_DIM;
    tentacle->hitbox0_ofs_z = 0;
    tentacle->hitbox0_size_x = G5_HB_BASE_DIM;
    tentacle->hitbox0_size_y = G5_HB_BASE_DIM;
    tentacle->hitbox0_size_z = G5_HB_BASE_DIM;
    tentacle->hitbox0_half_x = G5_HB_BASE_DIM;
    tentacle->hitbox0_half_z = G5_HB_BASE_DIM;

    tentacle->hitbox1_ofs_x = 0;
    tentacle->hitbox1_ofs_y = -G5_HB_BASE_DIM;
    tentacle->hitbox1_ofs_z = 0;
    tentacle->hitbox1_size_x = G5_HB_WIDE_DIM;
    tentacle->hitbox1_size_y = G5_HB_BASE_DIM;
    tentacle->hitbox1_size_z = G5_HB_WIDE_DIM;
    tentacle->flags |= 8;
    tentacle->hitbox1_half_x = G5_HB_WIDE_DIM;
    tentacle->hitbox1_half_z = G5_HB_WIDE_DIM;

    tentacle->hitbox2_size_x = G5_HB_MID_DIM;
    tentacle->hitbox2_size_z = G5_HB_MID_DIM;
    tentacle->hitbox2_half_x = G5_HB_MID_DIM;
    tentacle->hitbox2_half_z = G5_HB_MID_DIM;
    tentacle->hitbox3_size_x = G5_HB_TIP_DIM;
    tentacle->hitbox3_size_z = G5_HB_TIP_DIM;
    tentacle->hitbox3_half_x = G5_HB_TIP_DIM;
    tentacle->hitbox3_half_z = G5_HB_TIP_DIM;

    tentacle->hitbox2_ofs_x = 0;
    tentacle->hitbox2_ofs_y = -G5_HB_BASE_DIM;
    tentacle->hitbox2_ofs_z = 0;
    tentacle->hitbox2_size_y = G5_HB_BASE_DIM;
    tentacle->hitbox3_ofs_x = 0;
    tentacle->hitbox3_ofs_y = -G5_HB_BASE_DIM;
    tentacle->hitbox3_ofs_z = 0;
    tentacle->hitbox3_size_y = G5_HB_BASE_DIM;

    shadow_alloc_slot(tentacle->shadow_work, 0, 0, 0, &F5_PTR_GET(tentacle->parts, G5TentaclePart)->world_x);

    for (i = 3; tentacle != F5_PTR_GET(gs->enemy_slots[i], G5InitWork); i++) {
    }
    tentacle->slot_idx = i - 3;

    if (tentacle->form_flags == G5_FORM_TIP_HITBOX) {
        tentacle->hitbox_mode = 4;
        tentacle->hitbox0_size_x = G5_HB_ALT_TIP_DIM;
        tentacle->hitbox0_size_z = G5_HB_ALT_TIP_DIM;
        tentacle->hitbox0_half_x = G5_HB_ALT_TIP_DIM;
        tentacle->hitbox0_half_z = G5_HB_ALT_TIP_DIM;
        tentacle->hitbox1_size_x = G5_HB_MID_DIM;
        tentacle->hitbox1_size_z = G5_HB_MID_DIM;
        tentacle->hitbox1_half_x = G5_HB_MID_DIM;
        tentacle->hitbox1_half_z = G5_HB_MID_DIM;
        tentacle->hitbox2_size_x = G5_HB_MID_DIM;
        tentacle->hitbox2_size_z = G5_HB_MID_DIM;
        tentacle->hitbox2_half_x = G5_HB_MID_DIM;
        tentacle->hitbox2_half_z = G5_HB_MID_DIM;
        tentacle->hitbox3_size_x = G5_HB_MID_DIM;
        tentacle->hitbox3_size_z = G5_HB_MID_DIM;
        tentacle->hitbox3_half_x = G5_HB_MID_DIM;
        tentacle->hitbox3_half_z = G5_HB_MID_DIM;
        return;
    }

    tentacle->reach_dist = G5_REACH_DIST_DEFAULT;
    tentacle->anim_state = 0;
    skelanim_step_euler_keyframe(tentacle, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), G5_ANIM_RATE_FAST);

    F5_FPTR_SET(((G5InitGameState *)g_game_state)->pl_hit_cb_tbl[tentacle->enemy_id - EM_ID_ZOMBIE_COP], G5PlayerCbFn, g5_tentacle_player_hit_dispatch);
    F5_FPTR_SET(((G5InitGameState *)g_game_state)->pl_dead_cb_tbl[tentacle->enemy_id - EM_ID_ZOMBIE_COP], G5PlayerCbFn, g5_tentacle_player_dead_dispatch);
    tentacle->flags |= G5_BE_FLG_INIT_COLLIDE;
    parts = F5_PTR_GET(tentacle->parts, G5TentaclePart);
    parts[0].tint_rgba = G5_TINT_DEFAULT_RGBA;
    parts[0].flags |= G5_PART_FLG_ROOT;
    parts[0].scale_x = 0;
    parts[0].scale_y = FX_ONE;
    parts[0].scale_z = FX_ONE;
    parts[1].flags |= G5_PART_FLG_SEG;
    parts[1].scale_x = 0;
    parts[1].scale_y = FX_ONE;
    parts[1].scale_z = FX_ONE;
    parts[2].flags |= G5_PART_FLG_SEG;
    parts[2].scale_x = 0;
    parts[2].scale_y = FX_ONE;
    parts[2].scale_z = FX_ONE;
    parts[3].flags |= G5_PART_FLG_SEG;
    parts[3].scale_x = 0;
    parts[3].scale_y = FX_ONE;
    parts[3].scale_z = FX_ONE;
    if (tentacle->pos_y == 0) {
        ((G5InitGameState *)g_game_state)->morph_pool_ptr = g5_tentacle_init_morph(tentacle, ((G5InitGameState *)g_game_state)->morph_pool_ptr);
    }

    F5_FPTR_SET(tentacle->morph_cb, G5MorphCbFn, (G5MorphCbFn)g5_tentacle_morph_callback);
    if ((tentacle->form_flags & G5_FORM_TYPE_MASK) == 0) {
        sv = k_g5_tentacle_init_ofs_tbl[i];
        gte_rot_matrix_yxz(&F5_PTR_GET(gs->boss_work, G5BossParentWork)->rot_x, &mat);
        gte_apply_matrix_sv_asm(&mat, &sv, &sv);
        tentacle->pos_x = F5_PTR_GET(gs->boss_work, G5BossParentWork)->pos_x + sv.vx;
        tentacle->pos_y = F5_PTR_GET(gs->boss_work, G5BossParentWork)->pos_y + sv.vy;
        tentacle->pos_z = F5_PTR_GET(gs->boss_work, G5BossParentWork)->pos_z + sv.vz;
    }

    tentacle->state.b.sub = G5_SUB_INIT_DEFAULT;
    child = g5_tentacle_spawn_tip_hitbox(G5_TIP_SPAWN_WORK_ID, tentacle);
    child->flags = 0;
    child->form_flags = G5_FORM_TIP_HITBOX;
    g5_tentacle_init(child, anim_tbl, anim_data);
    if ((tentacle->form_flags & G5_FORM_TYPE_MASK) == 1) {
        tentacle->state.b.sub = G5_SUB_INIT_FIXED;
        tentacle->mount_mode = 1;
    }
}

void g5_tentacle_ai_dispatch(G5InitWork *tentacle) {
    F5_FPTR_LOAD(&(&k_g5_tentacle_ai_mode_tbl)[tentacle->form_flags & BIT_MASK_6], G5TentacleAiModeFn)();
}

void g5_tentacle_mode_a_dispatch(G5InitWork *tentacle, s32 anim_tbl, s32 anim_data) {
    F5_FPTR_GET(k_g5_tentacle_mode_a_think_tbl[tentacle->state.b.sub], k_g5_tentacle_mode_a_think_tbl_PcFn)(tentacle);
    F5_FPTR_GET(k_g5_tentacle_mode_a_exec_tbl[tentacle->state.b.sub], k_g5_tentacle_mode_a_exec_tbl_PcFn)(tentacle, anim_tbl, anim_data);
}

void g5_tentacle_mode_b_dispatch(G5InitWork *tentacle, s32 anim_tbl, s32 anim_data) {
    ((G5TentacleModeBThinkFn *)k_g5_tentacle_lash_frame_tbl)[tentacle->state.b.sub](tentacle);
    F5_FPTR_GET(k_g5_tentacle_mode_b_exec_tbl[tentacle->state.b.sub], G5TentacleModeBExecFn)(tentacle, anim_tbl, anim_data);
}

void g5_tentacle_idle_think_noop(void) {

}

void g5_tentacle_idle(G5TentacleActionWork *tentacle) {
    if (tentacle->state.b.sub == 0) {
        tentacle->anim_state = G5_ANIM_IDLE_BLEND;
        tentacle->state.b.sub = 1U;
        tentacle->shadow_flags &= G5_SHADOW_FLG_HIDE_CLR;
        tentacle->timer = (s16) ((actor_rand_u8() & BIT_MASK_6) + G5_IDLE_TIMER_BASE);
        F5_PTR_GET(tentacle->parts, G5TentaclePart)->flags &= ~1;
    }
}

void g5_tentacle_probe_think_noop(void) {

}

void g5_tentacle_probe_thrust(G5ProbeWork *tentacle, s32 anim_tbl, s32 anim_data) {
    G5ProbePart *p = F5_PTR_GET(tentacle->parts, G5ProbePart);
    G5PlayerRootPart *sub;
    s32 dy, dz;

    switch (tentacle->state.b.sub) {
    case G5_PROBE_INIT:
        p = F5_PTR_GET(tentacle->parts, G5ProbePart);
        tentacle->anim_state = G5_ANIM_PROBE_INIT;
        tentacle->state.b.sub = 1;
        tentacle->shadow_flags &= ~2;
        p->flags |= 1;
        sub = F5_PTR_GET(((G5ProbeGameState *)g_game_state)->player_parts, G5PlayerRootPart);
        dy = sub->world_y.l - tentacle->pos_y.l;
        dz = sub->world_z.l - tentacle->pos_z.l;
        tentacle->rot_z = gte_ratan((gte_sqrt_u32((dy * dy) + (dz * dz)) << FX_SHIFT) / (sub->world_x - tentacle->pos_x));
        sub = F5_PTR_GET(((G5ProbeGameState *)g_game_state)->player_parts, G5PlayerRootPart);
        tentacle->rot_x = actor_atan2_xz(
            tentacle->pos_y.s.lo,
            (s16)(-tentacle->pos_z.s.lo),
            sub->world_y.s.lo,
            (s16)(-sub->world_z.s.lo)
        );
    case G5_PROBE_EXTEND_START:
        skelanim_step_euler_keyframe(tentacle, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), G5_ANIM_RATE_SLOW);
        p->scale_x += G5_SCALE_STEP_PROBE;
        if (p->scale_x > FX_HALF) {
            tentacle->state.b.sub = 2;
            tentacle->anim_state = G5_ANIM_SHORT_BLEND;
        }
        break;
    case G5_PROBE_EXTEND_FULL:
        skelanim_step_euler_keyframe(tentacle, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), G5_ANIM_RATE_FAST);
        p->scale_x += G5_SCALE_STEP_PROBE;
        if (p->scale_x > FX_ONE) {
            p->scale_x = FX_ONE;
            tentacle->state.b.sub = 3;
            tentacle->timer = (actor_rand_u8() & BIT_MASK_4) + G5_HOLD_TIMER_BASE;
        }
        break;
    case G5_PROBE_HOLD:
        if (--tentacle->timer == -1) {
            tentacle->state.b.sub = 4;
            tentacle->anim_state = G5_ANIM_SHORT_BLEND;
        }
        break;
    case G5_PROBE_RETRACT:
        skelanim_step_euler_keyframe(tentacle, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), G5_ANIM_RATE_RETRACT);
        p->scale_x -= G5_SCALE_STEP_RETRACT;
        if (p->scale_x < 0) {
            p->scale_x = 0;
            tentacle->state.w = RE2_RTN_MOVE_0;
        }
        break;
    }
}

void g5_tentacle_whip_think_noop(void) {

}

void g5_tentacle_whip_strike(G5TentacleActionWork *tentacle, s32 anim_tbl, s32 anim_data) {
    SVECTOR sv;
    G5TentaclePart *p;
    G5TentaclePart *p2;

    p = F5_PTR_GET(tentacle->parts, G5TentaclePart);
    switch (tentacle->state.b.sub) {
    case G5_WHIP_INIT:
        tentacle->anim_state = 0;
        tentacle->state.b.sub = 1;
        tentacle->shadow_flags &= G5_SHADOW_FLG_HIDE_CLR;
        p = F5_PTR_GET(tentacle->parts, G5TentaclePart);
        p->flags |= 1;
        actor_turn_toward_xz(tentacle, F5_PTR_GET(((G5WhipGameState *)g_game_state)->s18000.player_parts, G5TentaclePart)->world_x, F5_PTR_GET(((G5WhipGameState *)g_game_state)->s18000.player_parts, G5TentaclePart)->world_z.l, ANGLE_180);
        tentacle->rot_z = G5_WHIP_INIT_ROTZ;
        tentacle->whip_vel = G5_WHIP_INIT_VEL;
        tentacle->bend_flag = 0;
        tentacle->timer = 0;
        tentacle->rot_x = 0;
        tentacle->phase_flag = 0;
        /* fallthrough */
    case G5_WHIP_EXTEND:
        skelanim_step_euler_keyframe(tentacle, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), G5_ANIM_RATE_SLOW);
        p->scale_x += tentacle->timer;
        tentacle->timer += 2;
        if (p->scale_x > G5_SCALE_WHIP_STRIKE) {
            tentacle->state.b.sub = 2;
            tentacle->anim_state = G5_ANIM_WHIP_STRIKE;
        }
        if (p->scale_x > FX_HALF && tentacle->phase_flag == 0) {
            tentacle->anim_state = G5_ANIM_WHIP_MID;
            tentacle->phase_flag = 1;
        }
        if (tentacle->bend_flag == 0) {
            tentacle->rot_z -= tentacle->whip_vel;
            tentacle->whip_vel--;
        }
        break;
    case G5_WHIP_STRIKE:
        skelanim_step_euler_keyframe(tentacle, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), G5_ANIM_RATE_SLOW);
        p->scale_x += tentacle->timer;
        if (p->scale_x > FX_ONE) {
            p->scale_x = FX_ONE;
            tentacle->state.b.sub = 3;
            tentacle->timer = (actor_rand_u8() & BIT_MASK_4) + G5_HOLD_TIMER_BASE;
        }
        if (tentacle->bend_flag == 0) {
            tentacle->rot_z -= tentacle->whip_vel;
            tentacle->whip_vel -= 8;
        }
        g5_tentacle_update_chain_mtx(tentacle, F5_PTR_GET(tentacle->parts, G5TentaclePart));
        p2 = F5_PTR_GET(tentacle->parts, G5TentaclePart);
        sv.vx = G5_WHIP_TIP_REACH_X;
        sv.vy = 0;
        sv.vz = 0;
        p = &p2[3];
        gte_apply_matrix_sv_asm(p2[3].world_mtx, &sv, &sv);
        sv.vy += p->world_y.s.lo;
        sv.vz += p->world_z.s.lo;
        if (sv.vy > G5_WHIP_FLOOR_HIT_Y && tentacle->bend_flag == 0) {
            tentacle->state.b.sub = 4;
            tentacle->timer = (actor_rand_u8() & BIT_MASK_4) + G5_RECOIL_TIMER_STRIKE;
            tentacle->bend_flag = 1;
            tentacle->whip_vel = G5_WHIP_RECOIL_VEL;
        }
        if ((tentacle->ai_flags & 2) && ((G5WhipGameState *)g_game_state)->s18000.player_grab_flags == 0) {
            g_player_state_word = G5_PL_STATE_WHIP_HIT;
            ((G5WhipGameState *)g_game_state)->s18000.player_grab_flags |= G5_PL_GRAB_FLAG;
            F5_PTR_SET(((G5WhipGameState *)g_game_state)->s18000.grabber_work, void, tentacle);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(G5_RUMBLE_HIT_CH, G5_RUMBLE_HIT_AMP, 0);
        }
        if (sv.vz < G5_WHIP_WALL_Z_MIN) {
            tentacle->rot_y -= G5_WHIP_WALL_TURN_STEP;
        }
        if (sv.vz > G5_WHIP_WALL_Z_MAX) {
            tentacle->rot_y += G5_WHIP_WALL_TURN_STEP;
        }
        break;
    case G5_WHIP_SWEEP:
        if (tentacle->bend_flag == 0) {
            tentacle->rot_z -= tentacle->whip_vel;
            tentacle->whip_vel -= 8;
        }
        g5_tentacle_update_chain_mtx(tentacle, F5_PTR_GET(tentacle->parts, G5TentaclePart));
        p2 = F5_PTR_GET(tentacle->parts, G5TentaclePart);
        sv.vx = G5_WHIP_TIP_REACH_X;
        sv.vy = 0;
        sv.vz = 0;
        p = &p2[3];
        gte_apply_matrix_sv_asm(p2[3].world_mtx, &sv, &sv);
        sv.vy += p->world_y.s.lo;
        sv.vz += p->world_z.s.lo;
        if (sv.vz < G5_WHIP_WALL_Z_MIN) {
            tentacle->rot_y -= G5_WHIP_WALL_TURN_STEP;
        }
        if (sv.vz > G5_WHIP_WALL_Z_MAX) {
            tentacle->rot_y += G5_WHIP_WALL_TURN_STEP;
        }
        if (sv.vy > G5_WHIP_FLOOR_HIT_Y && tentacle->bend_flag == 0) {
            tentacle->bend_flag = 1;
            tentacle->whip_vel = G5_WHIP_RECOIL_VEL;
            tentacle->timer = (actor_rand_u8() & BIT_MASK_4) + G5_RECOIL_TIMER_SWEEP;
            tentacle->state.b.sub = 4;
        }
        if ((tentacle->ai_flags & 2) && ((G5WhipGameState *)g_game_state)->s18000.player_grab_flags == 0) {
            g_player_state_word = G5_PL_STATE_WHIP_HIT;
            ((G5WhipGameState *)g_game_state)->s18000.player_grab_flags |= G5_PL_GRAB_FLAG;
            F5_PTR_SET(((G5WhipGameState *)g_game_state)->s18000.grabber_work, void, tentacle);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(G5_RUMBLE_HIT_CH, G5_RUMBLE_HIT_AMP, 0);
        }
        break;
    case G5_WHIP_RECOIL:
        if (--tentacle->timer == -1) {
            tentacle->state.b.sub = 5;
            tentacle->anim_state = G5_ANIM_IDLE_BLEND;
            tentacle->timer = 8;
        }
        p = F5_PTR_GET(tentacle->parts, G5TentaclePart);
        p[0].rot_z += tentacle->whip_vel;
        p[1].rot_z -= tentacle->whip_vel;
        p[2].rot_z -= tentacle->whip_vel;
        p[3].rot_z -= tentacle->whip_vel >> 1;
        tentacle->whip_vel -= tentacle->bend_flag * 2;
        g5_tentacle_update_part_rot(tentacle, F5_PTR_GET(tentacle->parts, G5TentaclePart));
        p = F5_PTR_GET(tentacle->parts, G5TentaclePart);
        if ((((tentacle->rot_z + p[0].rot_z + p[1].rot_z + p[2].rot_z + p[3].rot_z) & ANGLE_MASK) > ANGLE_180) &&
            (((tentacle->rot_z + p[0].rot_z + p[1].rot_z + p[2].rot_z + p[3].rot_z) & ANGLE_MASK) < ANGLE_360)) {
            p[0].rot_z -= tentacle->whip_vel;
            p[1].rot_z += tentacle->whip_vel;
            p[2].rot_z += tentacle->whip_vel;
            p[3].rot_z += tentacle->whip_vel >> 1;
            g5_tentacle_update_part_rot(tentacle, F5_PTR_GET(tentacle->parts, G5TentaclePart));
            tentacle->whip_vel = 0;
            tentacle->bend_flag = 0;
            tentacle->timer = 5;
        }
        break;
    case G5_WHIP_RETRACT:
        skelanim_step_euler_keyframe(tentacle, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), G5_ANIM_RATE_SLOW);
        p->scale_x -= tentacle->timer;
        tentacle->timer += 8;
        tentacle->rot_z += 4;
        if (p->scale_x < 0) {
            p->scale_x = 0;
            tentacle->state.w = RE2_RTN_MOVE_0;
        }
        break;
    }
}

void g5_tentacle_lash_think_noop(void) {

}

void g5_tentacle_lash_attack(G5LashWork *tentacle, s32 anim_tbl, s32 anim_data) {
    G5LashPart *p = F5_PTR_GET(tentacle->parts, G5LashPart);

    switch (tentacle->state.b.phase) {
    case G5_LASH_INIT:
        p = F5_PTR_GET(tentacle->parts, G5LashPart);
        tentacle->anim_state.w = 0;
        tentacle->shadow_flags &= ~2;
        tentacle->state.b.phase = 1;
        p->flags |= 1;
        tentacle->rot_z = G5_LASH_INIT_ROTZ;
        tentacle->rot_y = 0;
        tentacle->rot_x = k_g5_tentacle_lash_pitch_tbl[tentacle->slot_idx];
        F5_PTR_GET(((G5LashGameState *)g_game_state)->boss_work, G5LashWork)->active_tentacle_mask |= 1 << (tentacle->slot_idx + 4);
        sndmgr_queue_actor_sfx(0, tentacle);
    case G5_LASH_WINDUP:
        skelanim_step_euler_keyframe(tentacle, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), G5_ANIM_RATE_SLOW);
        p->scale_x += G5_SCALE_STEP_SLOW;
        if (p->scale_x > G5_SCALE_LASH_WINDUP) {
            tentacle->state.b.phase = 2;
            tentacle->lash_variant = actor_rand_u8() & 1;
            tentacle->anim_state.w = ((tentacle->lash_variant + 7) << 24) + G5_ANIM_MED_BLEND;
        }
        if (p->scale_x >= G5_SCALE_LASH_ROT_START) {
            tentacle->rot_z += G5_LASH_ROTZ_STEP;
            if (tentacle->rot_z > G5_LASH_ROTZ_MAX) {
                tentacle->rot_z = G5_LASH_ROTZ_MAX;
            }
        }
        break;
    case G5_LASH_EXTEND:
        skelanim_step_euler_keyframe(tentacle, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), G5_ANIM_RATE_MED);
        p->scale_x += G5_SCALE_STEP_SLOW;
        if (p->scale_x > FX_ONE) {
            p->scale_x = FX_ONE;
            tentacle->state.b.phase = 3;
            tentacle->timer = (actor_rand_u8() & BIT_MASK_4) + G5_HOLD_TIMER_BASE;
        }
        if (k_g5_tentacle_lash_frame_tbl[tentacle->lash_variant][0] < tentacle->anim_state.b.anim_frame &&
            tentacle->anim_state.b.anim_frame < k_g5_tentacle_lash_frame_tbl[tentacle->lash_variant][1]) {
            tentacle->rot_z += 8;
        }
        break;
    case G5_LASH_ACTIVE:
        if (skelanim_step_euler_keyframe(tentacle, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), G5_ANIM_RATE_MED) != 0) {
            tentacle->state.b.phase = 4;
            tentacle->anim_state.w = G5_ANIM_MED_BLEND;
        }
        if (k_g5_tentacle_lash_frame_tbl[tentacle->lash_variant][0] < tentacle->anim_state.b.anim_frame &&
            tentacle->anim_state.b.anim_frame < k_g5_tentacle_lash_frame_tbl[tentacle->lash_variant][1]) {
            tentacle->rot_z += 8;
        }
        if (k_g5_tentacle_lash_frame_tbl[tentacle->lash_variant][2] < tentacle->anim_state.b.anim_frame &&
            tentacle->anim_state.b.anim_frame < k_g5_tentacle_lash_frame_tbl[tentacle->lash_variant][3]) {
            tentacle->rot_z += 4;
            if ((tentacle->ai_flags & 4) && ((G5LashGameState *)g_game_state)->player_grab_flags == 0 && F5_PTR_GET(((G5LashGameState *)g_game_state)->boss_work, G5LashWork)->life >= 0) {
                if (pl_apply_damage(G5_LASH_DAMAGE, 0) == 2) {
                    g_player_state_word = RE2_RTN_DEAD_0;
                } else {
                    s32 t = actor_same_facing_hemi(tentacle, &g_player_actor);
                    g_player_state_word = ((~t & 1) << 16) + G5_PL_STATE_GRAPPLE_BASE;
                    if (tentacle->dist_to_player > G5_PL_GRAPPLE_FAR_DIST) {
                        g_player_state_word = G5_PL_STATE_GRAPPLE_FAR;
                        ((G5LashGameState *)g_game_state)->player_yaw = G5_PL_GRAPPLE_YAW_RIGHT;
                        if (tentacle->slot_idx < 2) {
                            ((G5LashGameState *)g_game_state)->player_yaw = G5_PL_GRAPPLE_YAW_LEFT;
                        }
                    }
                }
                F5_PTR_SET(((G5LashGameState *)g_game_state)->grabber_work, G5LashWork, tentacle);
                ((G5LashGameState *)g_game_state)->player_grab_flags |= G5_PL_GRAB_FLAG;
                ((G5LashGameState *)g_game_state)->player_grapple_anim_a = tentacle->grapple_anim_a;
                ((G5LashGameState *)g_game_state)->player_grapple_anim_b = tentacle->grapple_anim_b;
                sndmgr_queue_actor_sfx(3, tentacle);
                pad_rumble_add_small(3, 0);
                pad_rumble_add_large(G5_RUMBLE_HIT_CH, G5_RUMBLE_HIT_AMP, 0);
            }
        }
        break;
    case G5_LASH_RETRACT:
        skelanim_step_euler_keyframe(tentacle, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), G5_ANIM_RATE_MED);
        p->scale_x -= G5_SCALE_STEP_SLOW;
        if (p->scale_x < 0) {
            p->scale_x = 0;
            tentacle->state.w = RE2_RTN_MOVE_0;
            F5_PTR_GET(((G5LashGameState *)g_game_state)->boss_work, G5LashWork)->active_tentacle_mask &= ~(1 << (tentacle->slot_idx + 4));
        }
        break;
    }
}

void g5_tentacle_wriggle_think_noop(void) {

}

void g5_tentacle_wriggle_track(G5WriggleWork *tentacle, s32 anim_tbl, s32 anim_data) {
    u32 r0, r1;

    switch (tentacle->phase) {
    case G5_WRIGGLE_INIT:
        tentacle->anim_state = (((actor_rand_u8() & 3) + 9) << 24) + ((((actor_rand_u8() & BYTE_MASK) % G5_WRIGGLE_FRAME_MOD) & BYTE_MASK) << 16) + G5_ANIM_IDLE_BLEND;
        tentacle->phase = 1;
        tentacle->wriggle_timer = (actor_rand_u8() & BIT_MASK_4) + G5_WRIGGLE_TIMER_BASE;
        tentacle->wriggle_mode = 3;
    case G5_WRIGGLE_TRACK:
        g5_tentacle_turn_pitch(tentacle, F5_PTR_GET(((G5WriggleGameState *)g_game_state)->player_parts, G5PlayerTargetPos)->world_y, F5_PTR_GET(((G5WriggleGameState *)g_game_state)->player_parts, G5PlayerTargetPos)->world_z, 8);
        skelanim_step_euler_keyframe(tentacle, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), G5_ANIM_RATE_SLOW);
        if (--tentacle->wriggle_timer == -1) {
            tentacle->anim_state = (((((actor_rand_u8() & BYTE_MASK) % 3) & BYTE_MASK) + 9) << 24) + ((((actor_rand_u8() & BYTE_MASK) % G5_WRIGGLE_FRAME_MOD) & BYTE_MASK) << 16) + G5_ANIM_IDLE_BLEND;
            tentacle->timer = (actor_rand_u8() & BIT_MASK_4) + G5_WRIGGLE_TIMER_BASE;
        }
        break;
    }
}

void g5_tentacle_extend_think_noop(void) {

}

void g5_tentacle_extend(G5TentacleActionWork *tentacle, s32 anim_tbl, s32 anim_data) {
    G5TentaclePart *s0;

    s0 = F5_PTR_GET(tentacle->parts, G5TentaclePart);
    switch (tentacle->state.b.sub) {
    case G5_EXTEND_INIT:
        tentacle->anim_state = 0;
        tentacle->state.b.sub = 1;
        s0->flags |= 1;
        tentacle->rot_z = G5_EXTEND_INIT_ROTZ;
        tentacle->rot_y = 0;
        tentacle->rot_x = actor_atan2_xz(
            tentacle->pos_y.s.lo,
            (s16)-tentacle->pos_z.s.lo,
            F5_PTR_GET(((G5ExtendGameState *)g_game_state)->player_parts, G5TentaclePart)->world_y.s.lo,
            (s16)-F5_PTR_GET(((G5ExtendGameState *)g_game_state)->player_parts, G5TentaclePart)->world_z.s.lo);
    case G5_EXTEND_HALF:
        skelanim_step_euler_keyframe(tentacle, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), G5_ANIM_RATE_SLOW);
        s0->scale_x += G5_SCALE_STEP_SLOW;
        if (s0->scale_x >= G5_SCALE_HALF_EXCL) {
            tentacle->state.b.sub = 2;
            tentacle->anim_state = G5_ANIM_EXTEND_FULL;
        }
        break;
    case G5_EXTEND_FULL:
        skelanim_step_euler_keyframe(tentacle, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), G5_ANIM_RATE_MED);
        s0->scale_x += G5_SCALE_STEP_SLOW;
        if (s0->scale_x >= G5_SCALE_FULL_EXCL) {
            s0->scale_x = FX_ONE;
            tentacle->state.w = G5_RTN_WRIGGLE_IDLE;
        }
        break;
    }
}

void g5_tentacle_retract_think_noop(void) {

}

void g5_tentacle_retract(G5TentacleActionWork *tentacle, s32 anim_tbl, s32 anim_data) {
    u16 next_scale;
    u8 step;
    G5TentaclePart *part;

    step = tentacle->state.b.sub;
    part = F5_PTR_GET(tentacle->parts, G5TentaclePart);
    switch (step) {
    case G5_RETRACT_INIT:
        tentacle->anim_state = G5_ANIM_MED_BLEND;
        tentacle->state.b.sub = 1U;
    case G5_RETRACT_SHRINK:
        skelanim_step_euler_keyframe(tentacle, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), G5_ANIM_RATE_MED);
        next_scale = part->scale_x - G5_SCALE_STEP_SLOW;
        part->scale_x = next_scale;
        if ((s16)next_scale < 0) {
            part->scale_x = 0U;
            tentacle->state.w = RE2_RTN_MOVE_0;
        }
        return;
    }
}

void g5_tentacle_swing_think_noop(void) {

}

void g5_tentacle_swing_track(G5TentacleActionWork *tentacle, s32 anim_tbl, s32 anim_data) {
    u8 step;

    step = tentacle->state.b.sub;
    switch (step) {
    case G5_SWING_INIT:
        tentacle->state.b.sub = 1U;
        tentacle->anim_state = G5_ANIM_SWING_TRACK;
    case G5_SWING_TRACK:
        g5_tentacle_turn_pitch(tentacle, F5_PTR_GET(((G5SwingGameState *)g_game_state)->player_parts, G5PlayerTargetPos)->world_y - G5_SWING_TARGET_Y_OFS, F5_PTR_GET(((G5SwingGameState *)g_game_state)->player_parts, G5PlayerTargetPos)->world_z, G5_SWING_PITCH_STEP);
        if (skelanim_step_euler_keyframe(tentacle, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), G5_ANIM_RATE_MED) != 0) {
            tentacle->state.w = G5_RTN_WRIGGLE_IDLE;
        }
        break;
    }
}

void g5_tentacle_anchor_think_noop(void) {

}
