/* enemies/g_embryo/em_g_embryo_attack.c (17 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef enum EmbryoLatchStep {
    EMBRYO_LATCH_INIT         = 0,
    EMBRYO_LATCH_CLIMB_TORSO  = 1,
    EMBRYO_LATCH_CLING_INIT   = 2,
    EMBRYO_LATCH_CLING        = 3,
    EMBRYO_LATCH_GRAPPLE_INIT = 4,
    EMBRYO_LATCH_GRAPPLE_LOCK = 5,
    EMBRYO_LATCH_CLIMB_HEAD   = 6,
    EMBRYO_LATCH_BITE_INIT    = 7,
    EMBRYO_LATCH_BITE         = 8,
    EMBRYO_LATCH_DETACH       = 9,
    EMBRYO_LATCH_FALL         = 10,
    EMBRYO_LATCH_KILL_INIT    = 11,
    EMBRYO_LATCH_KILL_BURROW  = 12,
    EMBRYO_LATCH_KILL_TRIGGER = 13,
    EMBRYO_LATCH_KILL_DONE    = 14
} EmbryoLatchStep;

typedef enum EmbryoWritheStep {
    EMBRYO_WRITHE_INIT         = 0,
    EMBRYO_WRITHE_DECEL        = 1,
    EMBRYO_WRITHE_WAIT         = 2,
    EMBRYO_WRITHE_SLITHER_INIT = 3,
    EMBRYO_WRITHE_ACCEL        = 4
} EmbryoWritheStep;

typedef enum EmbryoEmergeStep {
    EMBRYO_EMERGE_INIT      = 0,
    EMBRYO_EMERGE_PUSH      = 1,
    EMBRYO_EMERGE_DROP_INIT = 2,
    EMBRYO_EMERGE_FALL      = 3,
    EMBRYO_EMERGE_GROW_INIT = 4,
    EMBRYO_EMERGE_GROW      = 5
} EmbryoEmergeStep;

typedef enum EmbryoStalkStep {
    EMBRYO_STALK_INIT  = 0,
    EMBRYO_STALK_DECEL = 1,
    EMBRYO_STALK_WAIT  = 2,
    EMBRYO_STALK_LUNGE = 3
} EmbryoStalkStep;

typedef enum EmbryoSplatStep {
    EMBRYO_SPLAT_INIT    = 0,
    EMBRYO_SPLAT_SLIDE   = 1,
    EMBRYO_SPLAT_FLATTEN = 2,
    EMBRYO_SPLAT_DONE    = 3
} EmbryoSplatStep;

typedef enum EmbryoDissolveStep {
    EMBRYO_DISSOLVE_INIT = 0,
    EMBRYO_DISSOLVE_FADE = 1,
    EMBRYO_DISSOLVE_FREE = 2
} EmbryoDissolveStep;

typedef enum EmbryoPlLatchedStep {
    EMBRYO_PL_LATCH_STRUGGLE_INIT = 0,
    EMBRYO_PL_LATCH_STRUGGLE      = 1,
    EMBRYO_PL_LATCH_SHAKEOFF_INIT = 2,
    EMBRYO_PL_LATCH_SHAKEOFF      = 3,
    EMBRYO_PL_LATCH_AGONY_INIT    = 4,
    EMBRYO_PL_LATCH_AGONY         = 5,
    EMBRYO_PL_LATCH_HEAD_INIT     = 6,
    EMBRYO_PL_LATCH_HEAD          = 7,
    EMBRYO_PL_LATCH_BURST_INIT    = 8,
    EMBRYO_PL_LATCH_BURST         = 9,
    EMBRYO_PL_LATCH_DEAD          = 10
} EmbryoPlLatchedStep;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 raw[4];
} EmbryoSfxTable;
typedef struct {
    u32 flags;
    u8 pad04[0x34];
    u8 world_mtx[0x20];
    u8 pad58[0x120];
} EmbryoLatchPart;
typedef struct {
    u8 pad00[0x50];
    s32 world_y;
    u8 pad54[0xBB8];
    s32 head_world_x;
    s32 head_world_y;
    s32 head_world_z;
} EmbryoPlayerParts;
typedef struct {
    u32 flags;
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad08[0x20];
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } pos_x;
    s32 pos_y;
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } pos_z;
    u8 pad34[0x32];
    s16 yaw;
    u8 pad68[0x178];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } anim_state;
    u8 pad1EC[6];
    s16 life;
    s16 timer_a;
    u16 timer_b;
    u8 pad1F8[0xE];
    s8 phase_a;
    s8 phase_b;
    u8 pad208[0xA];
    s16 scale_factor;
    u8 pad214[0x10];
    s32 grapple_anim_a;
    s32 grapple_anim_b;
    u8 pad22C[8];
    EmbryoLatchPart *parts;
    u8 pad238[0x26];
    s16 floor_y;
    u8 pad260[0xE];
    s8 hit_zone;
    u8 damage_cnt;
    u8 pad270[0x54];
    u16 orbit_angle;
    s16 struggle_hp;
    u16 latch_flags;
} EmbryoLatchWork;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A3C];
        u32 player_flags;
        u8 pad1A40[0x38];
        u16 player_status;
        u8 pad1A7A[0xA];
        union {
            s32 w;
            struct { u8 b0; s8 b1; s8 b2; u8 b3; } b;
        } player_state;
        u8 pad1A88[0x20];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } player_pos_x;
        u8 pad1AAC[4];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } player_pos_z;
        u8 pad1AB4[0x32];
        s16 player_yaw;
        u8 pad1AE8[0x18A];
        s16 player_life;
        u8 pad1C74[0x30];
        s32 player_grapple_anim_a;
        s32 player_grapple_anim_b;
        u8 pad1CAC[8];
        EmbryoPlayerParts *player_parts;
        u8 pad1CB8[0x18];
        EmbryoLatchWork *grabber_work;
        u8 pad1CD4[0x1B];
        u8 player_grab_flags;
    } s18000;
} EmbryoLatchGameState;
typedef struct {
    u8 pad0[0x18268];
    s32 pad_buttons_trg;
    u8 pad1[0x180E];
    u16 player_action_flags;
} EmbryoInputGameState;
typedef struct {
    u8 pad0[4];
    union {
        u32 word;
        struct {
            u8 main;
            s8 sub;
            u8 phase;
            u8 step;
        } b;
    } state;
    u8 pad08[0xC];
    u8 world_mtx[0x1CC];
    s16 vel_x;
    u8 pad1E2[6];
    u32 anim_state;
    u8 pad1EC[8];
    s16 timer_a;
    s16 timer_b;
    u8 pad1F8[0xE];
    s8 phase_a;
    u8 pad207[0x67];
    s8 hit_zone;
    u8 pad26F[0x1D];
    u32 dist_to_player;
} EmbryoWritheWork;
typedef struct {
    u8 pad0[0x19A7A];
    u16 player_action_flags;
    u8 pad19A7C[0x2C];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} EmbryoWritheGameState;
typedef struct {
    u32 flags;
    u8 pad04[0x34];
    u8 world_mtx[0x14];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    u8 pad58[8];
    u32 tint_color;
    u8 pad64[0x114];
} EmbryoEmergePart;
typedef struct EmbryoEmergeWork EmbryoEmergeWork;
struct EmbryoEmergeWork {
    u32 flags;
    union {
        u32 word;
        struct {
            u8 main;
            u8 sub;
            u8 phase;
            u8 step;
        } bytes;
    } state;
    u8 pad08[0xC];
    u8 world_mtx[0x14];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 yaw;
    u8 pad68[0x13A];
    s8 floor_no;
    u8 pad1A3[0x3D];
    s16 vel_x;
    u8 pad1E2[2];
    s16 vel_z;
    u8 pad1E6[2];
    u32 anim_state;
    u8 pad1EC[8];
    s16 timer_a;
    s16 timer_b;
    u8 pad1F8[0xE];
    s8 phase_a;
    u8 pad207[0xB];
    s16 scale_factor;
    u8 pad214[0x20];
    EmbryoEmergePart *parts;
    u8 pad238[0x26];
    s16 floor_y;
    u8 pad260[0xE];
    u8 hit_zone;
    u8 damage_cnt;
    u8 pad270[0x1C];
    u32 dist_to_player;
};
typedef struct {
    u8 pad0[0x19A7A];
    u16 player_action_flags;
    u8 pad19A7C[0x2C4];
    EmbryoEmergeWork *boss_work;
} EmbryoEmergeGameState;
typedef struct {
    u8 pad00[0x19A7A];
    u16 player_action_flags;
    u8 pad19A7C[0x2C];
    s32 player_pos_x;
    u8 pad19AAC[4];
    s32 player_pos_z;
} EmbryoStalkGameState;
typedef struct {
    u8 pad00[4];
    union {
        s32 word;
        struct {
            u8 main;
            u8 sub;
            u8 phase;
            u8 step;
        } bytes;
    } state;
    u8 pad08[0xC];
    u8 world_mtx[0x1CC];
    s16 vel_x;
    u8 pad1E2[2];
    s16 vel_z;
    u8 pad1E6[2];
    s32 anim_state;
    u8 pad1EC[8];
    s16 timer_a;
    u8 pad1F6[0x10];
    s8 phase_a;
    u8 pad207[0x67];
    s8 hit_zone;
    u8 pad26F[0x1D];
    u32 dist_to_player;
} EmbryoStalkWork;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
} EmbryoOrbitWork;
typedef struct {
    u8 pad0[4];
    u8 main_state;
    u8 sub_state;
} EmbryoStateHdr;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} EmbryoOrbitGameState;
typedef struct {
    u32 flags;
    u8 pad04[0x34];
    u8 world_mtx[0x28];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } tint_color;
    u8 pad64[0xC0];
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad12A[0x4E];
} EmbryoSplatPart;
typedef struct {
    u8 pad0[4];
    u16 radius_x;
    u16 radius_z;
    u8 pad08[0x10];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } color;
} EmbryoSplatShadow;
typedef struct {
    u8 pad0[4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } state;
    u8 pad08[0xC];
    u8 world_mtx[0x18];
    s32 pos_y;
    u8 pad30[0x36];
    s16 yaw;
    u8 pad68[0x178];
    s16 vel_x;
    u8 pad1E2[2];
    s16 vel_z;
    u8 pad1E6[2];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_state;
    u8 pad1EC[6];
    s16 life;
    s16 timer_a;
    u8 pad1F6[0x11];
    s8 phase_b;
    EmbryoSplatShadow *shadow_slot;
    u8 pad20C[0x28];
    EmbryoSplatPart *parts;
    u8 pad238[0x26];
    s16 floor_y;
} EmbryoSplatWork;
typedef struct {
    u8 pad00[4];
    u32 render_flags;
    u8 pad08[0x58];
    u32 tint_color;
    u8 pad64[0x114];
} EmbryoDissolvePart;
typedef struct {
    u8 pad00[0xE];
    u8 active;
    u8 pad0F[9];
    u32 color;
} EmbryoDissolveShadow;
typedef struct {
    u8 pad00[5];
    u8 sub_state;
    u8 pad06[0x1E2];
    s32 anim_state;
    u8 pad1EC[6];
    s16 life;
    s16 timer_a;
    u8 pad1F6[0x12];
    EmbryoDissolveShadow *shadow_slot;
    u8 pad20C[0x28];
    EmbryoDissolvePart *parts;
} EmbryoDissolveWork;
typedef struct {
    u32 flags;
    u8 pad04[0x34];
    u8 world_mtx[0xF8];
    s32 gib_param;
    s32 gib_tint;
    u8 pad138[0x40];
} EmbryoPlayerLatchedPart;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x3A];
    s16 yaw;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_state;
    u8 pad1EC[0x48];
    EmbryoPlayerLatchedPart *parts;
    u8 pad238[0x24];
    s8 shadow_flags;
    u8 pad25D[0x12];
    u8 damage_cnt;
} EmbryoPlayerLatchedWork;

typedef s32 (*EmbryoStateFn)();

extern s32 g_player_state_word;
extern u8 g_game_state[];
extern EmbryoSfxTable k_g_embryo_latch_angle_tbl;
extern void (*k_g_embryo_die_weapon_tbl[])(void *);
extern s32 k_g_embryo_pl_latched_tbl;
extern s32 k_g_embryo_pl_death_tbl;

extern void actor_apply_local_vel_yz(EmbryoLatchWork *, s32, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
extern s32 actor_atan2_xz(s16, s16, s16, s16);
extern u32 actor_rand_u8(void);
extern void esp_spawn_basic(s32, s32, void *, void *);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void gte_apply_matrix_sv_asm(void *, SVECTOR *, SVECTOR *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern s32 gte_rot_matrix_yxz();
extern void em_mgr_free_enemy(EmbryoDissolveWork *);
extern void mirror_post_pass_noop(u32 *, s32);
extern void sndmgr_queue_sfx_3d(s32, s32 *);
s32 g_embryo_read_struggle_input(void);
void g_embryo_set_orbit_pos(void *actor, s16 radius, s16 angle);

void g_embryo_latch_update(EmbryoLatchWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    s32 ox, oz;
    SVECTOR sv;
    s32 pad[8];
    EmbryoSfxTable tbl;

    tbl = k_g_embryo_latch_angle_tbl;
    if (work->state.b.b2 < 9) {
        if (((EmbryoLatchGameState *)g_game_state)->s18000.player_status & 1) {
            work->state.b.b2 = 9;
        }
        if (work->state.b.b2 < 9 && (((EmbryoLatchGameState *)g_game_state)->s18000.player_grab_flags & 0x80)) {
            work->state.b.b2 = 9;
        }
    }

    switch (work->state.b.b2) {
    case EMBRYO_LATCH_INIT:
        work->anim_state.w = 0x07000300;
        work->state.b.b2 = 1;
        work->orbit_angle = actor_atan2_xz(((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_x.h.lo, ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_z.h.lo, work->pos_x.h.lo, work->pos_z.h.lo);
        work->orbit_angle = (work->orbit_angle - ((EmbryoLatchGameState *)g_game_state)->s18000.player_yaw) & 0xFFF;
        work->timer_a = 0x40 - ((actor_rand_u8() & 1) << 7);
        work->struggle_hp = (actor_rand_u8() & 0x3F) + 0x186;
        work->latch_flags &= 0xFFFE;
        work->damage_cnt |= 0x80;
        pad_rumble_add_large(8, 0x50, 0);
    case EMBRYO_LATCH_CLIMB_TORSO:
        {
            s32 diff;
            skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x200);
            g_embryo_set_orbit_pos(work, 0x12C, work->orbit_angle + ((EmbryoLatchGameState *)g_game_state)->s18000.player_yaw);
            work->orbit_angle += work->timer_a;
            actor_turn_toward_xz(work, ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_x.w, ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_z.w, 0x400);
            {
                s32 y = work->pos_y;
                work->pos_y = y - 0x96;
                y -= 0x1C2;
                diff = ((EmbryoLatchGameState *)g_game_state)->s18000.player_parts->world_y - y;
            }
            if (diff < 0) {
                diff = -diff;
            }
            if ((u16)diff < 0x12CU) {
                work->state.b.b2 = 2;
            }
        }
        break;
    case EMBRYO_LATCH_CLING_INIT:
        work->state.b.b2 = 3;
        work->timer_a = (actor_rand_u8() & 0x1F) + 0x3C;
        work->timer_b = 4;
        work->phase_a = 7;
        work->phase_b = 8;
    case EMBRYO_LATCH_CLING:
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x200);
        g_embryo_set_orbit_pos(work, 0x12C, work->orbit_angle + ((EmbryoLatchGameState *)g_game_state)->s18000.player_yaw);
        actor_turn_toward_xz(work, ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_x.w, ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_z.w, 0x400);
        if (--work->timer_a == -1) {
            work->state.b.b2 = 4;
        }
        work->pos_y -= 3;
        work->orbit_angle += work->timer_b;
        work->timer_b += work->phase_b;
        if (--work->phase_a == -1) {
            work->phase_a = 0xF;
            work->phase_b *= -1;
        }
        work->struggle_hp -= g_embryo_read_struggle_input() * 0x10;
        if (work->struggle_hp < 0) {
            work->state.b.b2 = 9;
            work->yaw += 0x800;
        }
        break;
    case EMBRYO_LATCH_GRAPPLE_INIT:
        work->timer_a = (actor_rand_u8() & 0xF) + 0xF;
        work->state.b.b2 = 5;
        if (actor_rand_u8() & 1) {
            sndmgr_queue_actor_sfx(1, work);
        }
        work->phase_b = 0;
        pad_rumble_add_large(8, 0x64, 0);
    case EMBRYO_LATCH_GRAPPLE_LOCK:
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x200);
        if (--work->timer_a == -1) {
            if (((EmbryoLatchGameState *)g_game_state)->s18000.player_state.b.b0 != 5) {
                ((EmbryoLatchGameState *)g_game_state)->s18000.player_state.b.b0 = 5;
                ((EmbryoLatchGameState *)g_game_state)->s18000.player_state.b.b1 = 0;
                ((EmbryoLatchGameState *)g_game_state)->s18000.player_state.b.b2 = 0;
            }
            ((EmbryoLatchGameState *)g_game_state)->s18000.grabber_work = work;
            ((EmbryoLatchGameState *)g_game_state)->s18000.player_grapple_anim_a = work->grapple_anim_a;
            ((EmbryoLatchGameState *)g_game_state)->s18000.player_grapple_anim_b = work->grapple_anim_b;
            work->phase_b = -0x7C;
        }
        if (work->phase_b & 0x80) {
            work->phase_b--;
            if (!(work->phase_b & 0x7F)) {
                work->state.b.b2 = 6;
            }
        }
        g_embryo_set_orbit_pos(work, 0x12C, work->orbit_angle + ((EmbryoLatchGameState *)g_game_state)->s18000.player_yaw);
        actor_turn_toward_xz(work, ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_x.w, ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_z.w, 0x400);
        work->struggle_hp -= g_embryo_read_struggle_input() * 0x10;
        if (work->struggle_hp < 0) {
            work->state.b.b2 = 9;
            work->yaw += 0x800;
        }
        break;
    case EMBRYO_LATCH_CLIMB_HEAD:
        {
            u32 ang;
            s32 diff;
            work->timer_b = 0x140;
            ang = (0x340 - work->orbit_angle) & 0xFFF;
            if (ang < 0x280U) {
                work->timer_b = 0;
                work->orbit_angle = 0x200;
            }
            work->orbit_angle -= work->timer_b;
            if (ang < 0x801U) {
                work->orbit_angle += work->timer_b * 2;
            }
            work->pos_y -= 0xC8;
            diff = ((EmbryoLatchGameState *)g_game_state)->s18000.player_parts->head_world_y - work->pos_y;
            if (diff < 0) {
                diff = -diff;
            }
            if ((u16)diff < 0xC8U) {
                work->state.b.b2 = 7;
            }
            g_embryo_set_orbit_pos(work, 0x12C, work->orbit_angle + ((EmbryoLatchGameState *)g_game_state)->s18000.player_yaw);
            actor_turn_toward_xz(work, ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_x.w, ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_z.w, 0x400);
            work->struggle_hp -= g_embryo_read_struggle_input() * 0x10;
            if (work->struggle_hp < 0) {
                work->state.b.b2 = 9;
                work->yaw += 0x800;
            }
        }
        break;
    case EMBRYO_LATCH_BITE_INIT:
        work->anim_state.w = 0x08000700;
        work->state.b.b2 = 8;
        work->timer_a = (actor_rand_u8() & 0xF) + 0x2D;
        if (--work->life < 0) {
            work->latch_flags |= 1;
        }
        if (pl_apply_damage(0xA, 0) == 2) {
            work->state.b.b2 = 0xB;
            ((EmbryoLatchGameState *)g_game_state)->s18000.player_flags |= 0x100;
            ((EmbryoLatchGameState *)g_game_state)->s18000.player_grab_flags |= 0x80;
            break;
        }
    case EMBRYO_LATCH_BITE:
        {
            skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x200);
            ox = ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_x.w;
            ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_x.w = ((EmbryoLatchGameState *)g_game_state)->s18000.player_parts->head_world_x;
            oz = ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_z.w;
            ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_z.w = ((EmbryoLatchGameState *)g_game_state)->s18000.player_parts->head_world_z;
            g_embryo_set_orbit_pos(work, 0x15E, work->orbit_angle + ((EmbryoLatchGameState *)g_game_state)->s18000.player_yaw);
            ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_x.w = ox;
            ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_z.w = oz;
            actor_turn_toward_xz(work, ox, oz, 0x400);
            if (--work->timer_a == -1) {
                work->state.b.b2 = 9;
                work->yaw += 0x800;
            }
            if (!(work->timer_a & 3) && work->timer_a >= 0xB) {
                EmbryoLatchPart *p = work->parts;
                sv.vx = 0x64;
                sv.vy = 0xC8;
                sv.vz = 0;
                esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x5F4) | 0x10000, (s16)(work->yaw - (((actor_rand_u8() & 0xFF) * 4) - 0xA00)), p[3].world_mtx, &sv);
            }
            if (!(work->timer_a & 7)) {
                sndmgr_queue_actor_sfx(tbl.raw[actor_rand_u8() & 3], work);
                pad_rumble_add_small((actor_rand_u8() & 1) + 1, actor_rand_u8() & 3);
                pad_rumble_add_large((actor_rand_u8() & 3) + 2, 0x96, actor_rand_u8() & 3);
            }
        }
        break;
    case EMBRYO_LATCH_DETACH:
        work->vel_y = 0x64;
        work->vel_x = 0x78;
        work->state.b.b2 = 0xA;
        work->vel_z = 0;
        work->timer_a = 0;
        work->anim_state.w = 0x03000000;
        work->yaw = (work->yaw + 0x900) - ((actor_rand_u8() & 0xFF) * 2);
        if (work->latch_flags & 1) {
            u32 r = actor_rand_u8();
            u16 vy = ((EmbryoLatchGameState *)g_game_state)->s18000.player_yaw;
            work->vel_y = 0x12C;
            work->vel_x = 0xC8;
            work->yaw = vy - (((r & 0xFF) * 2) + 0x100);
        }
        if (!(((EmbryoLatchGameState *)g_game_state)->s18000.player_grab_flags & 0x80)) {
            u8 st = ((EmbryoLatchGameState *)g_game_state)->s18000.player_state.b.b0;
            if ((st | (((u32)work << 1) & 1U)) == 5) {
                ((EmbryoLatchGameState *)g_game_state)->s18000.player_state.b.b2 = 2;
                if (st == 5) {
                    goto c9_done;
                }
            }
            ((EmbryoLatchGameState *)g_game_state)->s18000.player_state.b.b0 = 5;
            ((EmbryoLatchGameState *)g_game_state)->s18000.player_state.b.b1 = 0;
            ((EmbryoLatchGameState *)g_game_state)->s18000.player_state.b.b2 = 2;
            ((EmbryoLatchGameState *)g_game_state)->s18000.grabber_work = work;
            ((EmbryoLatchGameState *)g_game_state)->s18000.player_grapple_anim_a = work->grapple_anim_a;
            ((EmbryoLatchGameState *)g_game_state)->s18000.player_grapple_anim_b = work->grapple_anim_b;
        c9_done:;
        }
        ((EmbryoLatchGameState *)g_game_state)->s18000.player_status |= 1;
        work->damage_cnt &= 0x7F;
    case EMBRYO_LATCH_FALL:
        if (work->anim_state.b.b1 == 1) {
            ((EmbryoLatchGameState *)g_game_state)->s18000.player_status &= 0xFFFE;
        }
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x200);
        actor_apply_local_vel_yz(work, 0, 0);
        work->vel_y += work->timer_a * 0xF;
        work->timer_a++;
        if (work->floor_y < work->pos_y) {
            work->pos_y = work->floor_y;
            work->state.w = 0x01010000;
            if (work->latch_flags & 1) {
                work->state.w = 0x03010000;
                work->hit_zone = 0;
            }
        }
        break;
    case EMBRYO_LATCH_KILL_INIT:
        work->anim_state.w = 0x0F000F00;
        work->state.b.b2 = 0xC;
        work->timer_a = 0x78;
        work->timer_b = 0xFA;
        ((EmbryoLatchGameState *)g_game_state)->s18000.player_life = -1;
        ((EmbryoLatchGameState *)g_game_state)->s18000.player_state.b.b2 = 4;
        ((EmbryoLatchGameState *)g_game_state)->s18000.player_grab_flags |= 0x80;
        work->pos_y -= 0x64;
        work->parts[2].flags |= 0x4000;
        work->parts[3].flags |= 0x4000;
        work->scale_factor = 0x1000;
        work->flags |= 0x800;
        pad_rumble_add_small(2, 0);
        pad_rumble_add_large(3, 0x96, 0);
        pad_rumble_add_small(1, 3);
        pad_rumble_add_large(2, 0x96, 5);
        pad_rumble_add_small(2, 7);
        pad_rumble_add_large(4, 0x96, 9);
        pad_rumble_add_small(3, 0xC);
        pad_rumble_add_large(2, 0x96, 0x10);
        pad_rumble_add_small(2, 0x12);
        pad_rumble_add_large(4, 0x96, 0x14);
        pad_rumble_add_small(1, 0x16);
        pad_rumble_add_large(3, 0x96, 0x1A);
        pad_rumble_add_small(3, 0x16);
        pad_rumble_add_large(3, 0x96, 0x1F);
        pad_rumble_add_small(3, 0x1D);
        pad_rumble_add_ramp(0x14, 0xC8, 0x64, 0x25);
        pad_rumble_add_small(2, 0x25);
        pad_rumble_add_small(3, 0x29);
        pad_rumble_add_small(3, 0x30);
        pad_rumble_add_small(2, 0x37);
        pad_rumble_add_large(0x50, 0x8C, 0x37);
        pad_rumble_add_small(5, 0x46);
        pad_rumble_add_large(0xF, 0xFA, 0x4B);
        pad_rumble_add_small(3, 0x5A);
        pad_rumble_add_large(0xA, 0xFA, 0x5F);
        pad_rumble_add_ramp(0x5A, 0xC8, 0, 0x87);
    case EMBRYO_LATCH_KILL_BURROW:
        {
            work->scale_factor -= 0xF;
            skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
            ox = ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_x.w;
            ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_x.w = ((EmbryoLatchGameState *)g_game_state)->s18000.player_parts->head_world_x;
            oz = ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_z.w;
            ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_z.w = ((EmbryoLatchGameState *)g_game_state)->s18000.player_parts->head_world_z;
            g_embryo_set_orbit_pos(work, work->timer_b, work->orbit_angle + ((EmbryoLatchGameState *)g_game_state)->s18000.player_yaw);
            ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_x.w = ox;
            ((EmbryoLatchGameState *)g_game_state)->s18000.player_pos_z.w = oz;
            actor_turn_toward_xz(work, ox, oz, 0x400);
            if (--work->timer_a == -1) {
                work->state.b.b2 = 0xD;
            }
            if (!(work->timer_a & 3)) {
                EmbryoLatchPart *p = work->parts;
                sv.vx = 0x64;
                sv.vy = 0xC8;
                sv.vz = 0;
                esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0xDC4) | 0x10000, (s16)(work->yaw - (((actor_rand_u8() & 0xFF) * 4) - 0xA00)), p[3].world_mtx, &sv);
                esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x5F4) | 0x10000, (s16)(work->yaw - (((actor_rand_u8() & 0xFF) * 4) - 0xA00)), p[3].world_mtx, &sv);
                esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x5F4) | 0x10000, (s16)(work->yaw - (((actor_rand_u8() & 0xFF) * 4) - 0xA00)), p[3].world_mtx, &sv);
                if (work->timer_a < 0x1E) {
                    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x9DC) | 0x30000, (s16)(work->yaw - (((actor_rand_u8() & 0xFF) * 4) - 0xA00)), p[3].world_mtx, &sv);
                }
            }
            if (!(work->timer_a & 7)) {
                sndmgr_queue_actor_sfx(tbl.raw[actor_rand_u8() & 3], work);
            }
            if (work->timer_a == 0x3C) {
                ((EmbryoLatchGameState *)g_game_state)->s18000.player_state.b.b2 = 6;
                work->parts[1].flags |= 0x4000;
                sndmgr_queue_actor_sfx(4, work);
            }
            if (work->timer_a < 0x3C) {
                work->timer_b -= 2;
                work->pos_y += 5;
            }
            if (work->timer_a == 5) {
                s32 i;
                EmbryoLatchPart *p = work->parts;
                EmbryoLatchPart *p2;
                sv.vx = 0x64;
                sv.vy = 0xC8;
                sv.vz = 0;
                esp_spawn_basic(0x11F40, (s16)(work->yaw + 0x800), p[3].world_mtx, &sv);
                p2 = work->parts;
                for (i = 10; i != 0; i--) {
                    p2->flags |= 0x4000;
                    p2++;
                }
                sndmgr_queue_actor_sfx(4, work);
            }
        }
        break;
    case EMBRYO_LATCH_KILL_TRIGGER:
        work->state.b.b2 = 0xE;
        g_player_state_word = 0x05000800;
        break;
    case EMBRYO_LATCH_KILL_DONE:
        break;
    }
}

s32 g_embryo_read_struggle_input(void) {
    s32 score = (((EmbryoInputGameState *)g_game_state)->pad_buttons_trg & 0x34F) != 0;
    if (((EmbryoInputGameState *)g_game_state)->player_action_flags & 2) {
        score += 3;
    }
    return score;
}

void g_embryo_writhe_check(void) {

}

void g_embryo_writhe_update(EmbryoWritheWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    if (work->dist_to_player < 0x190U && (((EmbryoWritheGameState *)g_game_state)->player_action_flags & 6)) {
        work->state.word = 0x03010100;
        work->hit_zone = 0;
        work->vel_x = 0;
        esp_spawn_basic(0x81FA0, (actor_rand_u8() & 0xFF) << 4, work->world_mtx, 0);
        esp_spawn_basic(0x817D0, (actor_rand_u8() & 0xFF) << 4, work->world_mtx, 0);
        esp_spawn_basic(0x817D0, (actor_rand_u8() & 0xFF) << 4, work->world_mtx, 0);
        work->anim_state = ((actor_rand_u8() & 7) << 16) + 0x09000000;
        work->timer_a = 0;
        pad_rumble_add_small(1, 0);
        pad_rumble_add_large(5, 0x50, 0);
        return;
    }

    switch (work->state.b.phase) {
    case EMBRYO_WRITHE_INIT:
        work->anim_state = 0x01000F00;
        work->state.b.phase = 1;
        work->timer_a = 0;
    case EMBRYO_WRITHE_DECEL:
        actor_turn_toward_xz(work, ((EmbryoWritheGameState *)g_game_state)->player_pos_x, ((EmbryoWritheGameState *)g_game_state)->player_pos_z, 0x100);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        actor_apply_local_vel_xz(work, 0);
        work->vel_x -= work->timer_a * 2;
        work->timer_a++;
        if (work->vel_x < 0) {
            work->state.b.phase = 2;
            work->timer_a = (actor_rand_u8() & 0x1F) + 0x1E;
            work->phase_a = 0;
        }
        break;
    case EMBRYO_WRITHE_WAIT:
        work->phase_a = 0;
        if (actor_calc_turn_step_xz(work, ((EmbryoWritheGameState *)g_game_state)->player_pos_x, ((EmbryoWritheGameState *)g_game_state)->player_pos_z, 0x200) != 0) {
            work->phase_a = 1;
        }
        if (actor_calc_turn_step_xz(work, ((EmbryoWritheGameState *)g_game_state)->player_pos_x, ((EmbryoWritheGameState *)g_game_state)->player_pos_z, 0x20) == 0) {
            work->phase_a = 0;
        }
        if (work->phase_a != 0) {
            actor_turn_toward_xz(work, ((EmbryoWritheGameState *)g_game_state)->player_pos_x, ((EmbryoWritheGameState *)g_game_state)->player_pos_z, 0x80);
        }
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        if (--work->timer_a == -1) {
            work->state.b.phase = 3;
            if (actor_rand_u8() & 1) {
                work->state.b.sub = 1;
                work->state.b.phase = 0;
            }
        }
        break;
    case EMBRYO_WRITHE_SLITHER_INIT:
        work->anim_state = 0xF00;
        work->state.b.phase = 4;
        work->timer_b = (actor_rand_u8() & 0xFF) + 0x1E;
    case EMBRYO_WRITHE_ACCEL:
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        actor_apply_local_vel_xz(work, 0);
        actor_turn_toward_xz(work, ((EmbryoWritheGameState *)g_game_state)->player_pos_x, ((EmbryoWritheGameState *)g_game_state)->player_pos_z, -8);
        work->vel_x += 0xA;
        if (work->vel_x >= 0x65) {
            work->vel_x = 0x64;
            work->state.word = 0x01010000;
        }
        break;
    }
}

void g_embryo_emerge_check(void) {

}

void g_embryo_emerge_update(EmbryoEmergeWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    SVECTOR vec;
    EmbryoEmergePart *p;
    EmbryoEmergePart *base;
    s32 i;

    switch (work->state.bytes.phase) {
    case EMBRYO_EMERGE_INIT:
        work->anim_state = 0x0C000000;
        work->state.bytes.phase = 1;
        work->timer_a = 30;
        work->phase_a = 90;
        p = work->parts;
        i = 10;
        do {
            p->tint_color = 0xC0C0C0;
            p++;
        } while (--i);
        sndmgr_queue_actor_sfx(7, work);
    case EMBRYO_EMERGE_PUSH:
        if (work->phase_a == 60) {
            work->parts[1].flags &= ~0x4000;
        }
        base = ((EmbryoEmergeGameState *)g_game_state)->boss_work->parts;
        p = &base[4];
        vec.vx = work->timer_a;
        vec.vy = work->timer_a / 5 + 60;
        vec.vz = 0x40 - (actor_rand_u8() & 0x7F);
        gte_apply_matrix_sv_asm(&base[4].world_mtx, &vec, &vec);
        work->pos_x = vec.vx + p->world_x;
        work->pos_y = vec.vy + p->world_y;
        work->pos_z = vec.vz + p->world_z;
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        work->timer_a += 5;
        if (--work->phase_a == -1) {
            work->state.bytes.phase = 2;
        }
        break;
    case EMBRYO_EMERGE_DROP_INIT:
        work->timer_a = 0;
        work->state.bytes.phase = 3;
        work->parts[4].flags &= ~0x4000;
        work->parts[5].flags &= ~0x4000;
        work->parts[6].flags &= ~0x4000;
        work->parts[7].flags &= ~0x4000;
        work->parts[8].flags &= ~0x4000;
        work->parts[9].flags &= ~0x4000;
        sndmgr_queue_actor_sfx(7, work);
    case EMBRYO_EMERGE_FALL:
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        work->pos_y += work->timer_a;
        work->timer_a += 30;
        if (work->floor_y < work->pos_y) {
            work->state.bytes.phase = 4;
            work->floor_no = 3;
            work->pos_y = work->floor_y;
            work->damage_cnt &= 0x7F;
        }
        break;
    case EMBRYO_EMERGE_GROW_INIT:
        work->anim_state = 0x0B000300;
        work->timer_a = (actor_rand_u8() & 0x1F) + 120;
        work->state.bytes.phase = 5;
        work->timer_b = 1;
        work->flags |= 0x04000000;
        sndmgr_queue_actor_sfx(5, work);
    case EMBRYO_EMERGE_GROW:
        work->scale_factor += 18 + work->timer_b * 30;
        work->timer_b *= -1;
        if (work->scale_factor > 0x1000) {
            work->scale_factor = 0x1000;
        }
        if (work->timer_a == 60) {
            work->anim_state = 0x09000300;
        }
        if ((work->timer_a & 0x3F) && !(actor_rand_u8() & 0x1F)) {
            sndmgr_queue_actor_sfx(5, work);
        }
        work->vel_x = 16 - (actor_rand_u8() & 0x1F);
        work->vel_z = 16 - (actor_rand_u8() & 0x1F);
        work->pos_x += work->vel_x;
        work->pos_z += work->vel_z;
        work->yaw -= (actor_rand_u8() & 0xFF) - 0x80;
        if (work->timer_a < 90) {
            i = 10;
            p = work->parts;
            do {
                p->tint_color += 0xFFFEFEFF;
                p++;
            } while (--i);
        }
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x400);
        if (--work->timer_a == -1) {
            work->state.word = 0x01010000;
            work->vel_x = 80;
            work->flags &= ~0x800;
        }
        if (work->dist_to_player < 400U && (((EmbryoEmergeGameState *)g_game_state)->player_action_flags & 6)) {
            work->state.word = 0x03010100;
            work->hit_zone = 0;
            work->vel_x = 0;
            esp_spawn_basic(0x00081FA0, (actor_rand_u8() & 0xFF) << 4, &work->world_mtx, NULL);
            esp_spawn_basic(0x000817D0, (actor_rand_u8() & 0xFF) << 4, &work->world_mtx, NULL);
            esp_spawn_basic(0x000817D0, (actor_rand_u8() & 0xFF) << 4, &work->world_mtx, NULL);
            work->anim_state = ((actor_rand_u8() & 7) << 16) + 0x09000000;
            work->timer_a = 0;
            pad_rumble_add_small(1, 0);
            pad_rumble_add_large(5, 80, 0);
        }
        break;
    }
}

void g_embryo_stalk_check(void) {

}

void g_embryo_stalk_update(EmbryoStalkWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    if (work->dist_to_player < 0x190U && (((EmbryoStalkGameState *)g_game_state)->player_action_flags & 6)) {
        work->state.word = 0x03010100;
        work->hit_zone = 0;
        work->vel_x = 0;
        esp_spawn_basic(0x81FA0, (actor_rand_u8() & 0xFF) * 0x10, work->world_mtx, 0);
        esp_spawn_basic(0x817D0, (actor_rand_u8() & 0xFF) * 0x10, work->world_mtx, 0);
        esp_spawn_basic(0x817D0, (actor_rand_u8() & 0xFF) * 0x10, work->world_mtx, 0);
        work->anim_state = ((actor_rand_u8() & 7) << 16) + 0x09000000;
        work->timer_a = 0;
        pad_rumble_add_small(1, 0);
        pad_rumble_add_large(5, 0x50, 0);
        return;
    }
    switch (work->state.bytes.phase) {
    case EMBRYO_STALK_INIT:
        work->anim_state = 0xF00;
        work->state.bytes.phase = 1;
        work->timer_a = 0;
    case EMBRYO_STALK_DECEL:
        actor_turn_toward_xz(work, ((EmbryoStalkGameState *)g_game_state)->player_pos_x, ((EmbryoStalkGameState *)g_game_state)->player_pos_z, 0x40);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        actor_apply_local_vel_xz(work, 0);
        work->vel_x -= work->timer_a * 5;
        work->timer_a++;
        if (work->vel_x < 0) {
            work->state.bytes.phase = 2;
            work->timer_a = (actor_rand_u8() & 0x1F) + 0x3C;
            work->phase_a = 0;
        }
        break;
    case EMBRYO_STALK_WAIT:
        if (work->dist_to_player < 0x9C4U) {
            work->state.bytes.phase = 3;
            work->anim_state = 0x0D000700;
            actor_turn_toward_xz(work, ((EmbryoStalkGameState *)g_game_state)->player_pos_x, ((EmbryoStalkGameState *)g_game_state)->player_pos_z, 0x100);
            break;
        }
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        if (--work->timer_a == -1) {
            work->state.word = 0x01010000;
            work->vel_x = 0x50;
        }
        break;
    case EMBRYO_STALK_LUNGE:
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x200) != 0) {
            work->state.word = 0x01010000;
            work->vel_x = 0x64;
            work->vel_z = 0;
        } else {
            actor_apply_local_vel_xz(work, 0);
        }
        break;
    }
}

void g_embryo_set_orbit_pos(void *actor, s16 radius, s16 angle) {
    EmbryoOrbitWork *work = (EmbryoOrbitWork *)actor;
    SVECTOR sv;
    MATRIX mat;

    sv.vx = 0;
    sv.vy = angle;
    sv.vz = 0;
    gte_rot_matrix_yxz(&sv, &mat);
    sv.vx = radius;
    sv.vy = 0;
    sv.vz = 0;
    gte_apply_matrix_sv_asm(&mat, &sv, &sv);
    work->pos_x = sv.vx + ((EmbryoOrbitGameState *)g_game_state)->player_pos_x;
    work->pos_z = sv.vz + ((EmbryoOrbitGameState *)g_game_state)->player_pos_z;
}

void g_embryo_damage_noop(void) {

}

void g_embryo_die_dispatch(void *actor) {
    k_g_embryo_die_weapon_tbl[(s32)((EmbryoStateHdr *)actor)->sub_state - 1](actor);
}

void g_embryo_die_splat(EmbryoSplatWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    SVECTOR vec;
    EmbryoSplatShadow *s2 = work->shadow_slot;
    EmbryoSplatPart *p;
    s32 i;

    switch (work->state.b.b2) {
    case EMBRYO_SPLAT_INIT:
        work->anim_state.w = ((actor_rand_u8() & 7) << 16) + 0x09000F00;
        work->state.b.b2 = 1;
        work->timer_a = 0;
        p = work->parts;
        esp_spawn_basic(0x000817D0, 0, &p->world_mtx, NULL);
        work->life = -1;
        work->phase_b = 0;
        if (work->state.b.b1 == 9 || work->state.b.b1 == 10 || work->state.b.b1 == 16 || work->state.b.b1 == 17) {
            esp_spawn_basic((((actor_rand_u8() & 0xFF) << 2) + 0xC18) | 0x05040000, work->yaw, &work->world_mtx, NULL);
            work->phase_b = 1;
        }
        if (work->state.b.b1 == 11 || work->state.b.b1 == 14) {
            esp_spawn_basic((((actor_rand_u8() & 0xFF) << 2) + 0xC18) | 0x040F0000, work->yaw, &work->world_mtx, NULL);
            work->phase_b = 1;
        }
        if (work->state.b.b1 == 12) {
            work->vel_x = 0;
            work->vel_z = 0;
        }
        sndmgr_queue_actor_sfx(3, work);
    case EMBRYO_SPLAT_SLIDE:
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        actor_apply_local_vel_xz(work, 0);
        work->vel_x -= work->timer_a * 20;
        work->timer_a++;
        if (work->vel_x < 0) {
            work->state.b.b2 = 2;
            work->timer_a = actor_rand_u8() & 7;
            p = work->parts;
            i = 10;
            do {
                p->flags |= 0x2000;
                p->scale_x = 0x1000;
                p->scale_y = 0x1000;
                p->scale_z = 0x1000;
                p++;
            } while (--i);
        }
        break;
    case EMBRYO_SPLAT_FLATTEN:
        if (work->timer_a == 30 || work->timer_a == 60) {
            work->anim_state.b.b2 = 7;
            work->anim_state.b.b0++;
        }
        if (!(++work->timer_a & 0x1F) && work->phase_b == 0) {
            p = work->parts;
            vec.vx = ((actor_rand_u8() & 0xFF) >> 1) + 0x40;
            vec.vy = 200;
            vec.vz = 0x40 - ((actor_rand_u8() & 0xFF) >> 1);
            esp_spawn_basic(0x000805F4, (actor_rand_u8() & 0xFF) << 4, &p->world_mtx, &vec);
        }
        p = work->parts;
        i = 10;
        do {
            p->scale_x += 10;
            p->scale_y -= 40;
            p->scale_z += 10;
            p++;
        } while (--i);
        p = work->parts;
        if (p->tint_color.b.b3 != 0x20) {
            i = 10;
            do {
                p->tint_color.w += 0xFFFEFFFF;
                p++;
            } while (--i);
            p--;
        }
        if ((s2->color.w & 0x00FF0000) != 0x00200000) {
            s2->color.w -= 0x00040000;
            s2->color.w += 0x03000300;
            s2->color.b.b3 = 1;
            s2->radius_x += 10;
            s2->radius_z += 10;
        }
        if (p->scale_y < 0) {
            work->state.b.b2 = 3;
        }
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        break;
    case EMBRYO_SPLAT_DONE:
        work->state.w = 0x07000000;
        break;
    }

    if (work->pos_y < work->floor_y) {
        work->pos_y += 100;
        if (work->pos_y >= work->floor_y) {
            work->pos_y = work->floor_y;
        }
    }
}

void g_embryo_state4_noop(void) {

}

void g_embryo_dead_dissolve(EmbryoDissolveWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    s32 pad[2];
    EmbryoDissolveShadow *sub = work->shadow_slot;
    EmbryoDissolvePart *p;
    s32 i;

    switch (work->sub_state) {
    case EMBRYO_DISSOLVE_INIT:
        work->life = -1;
        work->sub_state = 1;
        work->anim_state = 0x09000000;
        work->timer_a = 0;
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
    case EMBRYO_DISSOLVE_FADE:
        if (++work->timer_a == 0x1F) {
            i = 10;
            p = work->parts;
            do {
                mirror_post_pass_noop(&p->render_flags, 1);
                p->render_flags |= 2;
                p->tint_color -= 0x103010;
                p++;
                i--;
            } while (i != 0);
        }
        if (work->timer_a >= 0x1F) {
            p = work->parts;
            i = 10;
            if ((u8)p->tint_color != 0) {
                do {
                    p->tint_color -= 0x10001;
                    p++;
                    i--;
                } while (i != 0);
            }
            p = work->parts;
            i = 10;
            if (p->tint_color & 0xFF00) {
                do {
                    p->tint_color -= 0x100;
                    p++;
                    i--;
                } while (i != 0);
            }
        }
        p = work->parts;
        if ((p->tint_color & 0xFFFFFF) == 0) {
            work->sub_state = 2;
        }
        if (sub->color & 0xFF0000) {
            sub->color -= 0x10000;
        }
        if (sub->color & 0xFF000000) {
            sub->color -= 0x02000200;
        }
        ((u8 *)&sub->color)[3] = 1;
        break;
    case EMBRYO_DISSOLVE_FREE:
        em_mgr_free_enemy(work);
        sub->active = 0;
        break;
    }
}

void g_embryo_pl_latched_dispatch(void *actor) {
    ((EmbryoStateFn)(&k_g_embryo_pl_latched_tbl)[((EmbryoStateHdr *)actor)->sub_state])();
}

void g_embryo_pl_latched_update(EmbryoPlayerLatchedWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    s32 pad[2];
    EmbryoPlayerLatchedPart *p;

    switch (work->state.b.b2) {
    case EMBRYO_PL_LATCH_STRUGGLE_INIT:
        work->anim_state.w = 0x700;
        work->state.b.b2 = 1;
        sndmgr_queue_sfx_3d(0x04000001, &work->pos_x);
    case EMBRYO_PL_LATCH_STRUGGLE:
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x200);
        break;
    case EMBRYO_PL_LATCH_SHAKEOFF_INIT:
        work->anim_state.w = 0x04000700;
        work->state.b.b2 = 3;
        work->damage_cnt &= 0x7F;
    case EMBRYO_PL_LATCH_SHAKEOFF:
        if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0) {
            work->state.w = 0x01000000;
        }
        break;
    case EMBRYO_PL_LATCH_AGONY_INIT:
        p = work->parts;
        work->anim_state.w = 0x01000F00;
        work->state.b.b2 = 5;
        work->shadow_flags = 1;
        p->gib_param = 0x40;
        p->gib_tint = 0x101010;
        p->flags |= 0x80;
        goto lbl_150;
    case EMBRYO_PL_LATCH_HEAD_INIT:
        p = &work->parts[8];
        work->anim_state.w = 0x02000F00;
        work->state.b.b2 = 7;
        p->flags |= 0x80;
        p->gib_param = 0x40;
        p->gib_tint = 0x101010;
    case EMBRYO_PL_LATCH_AGONY:
    case EMBRYO_PL_LATCH_HEAD:
    lbl_150:
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        break;
    case EMBRYO_PL_LATCH_BURST_INIT:
        work->anim_state.w = 0x03000F00;
        work->state.b.b2 = 9;
        p = &work->parts[8];
        esp_spawn_basic(0x213E8, work->yaw, p->world_mtx, 0);
        esp_spawn_basic(0x21000, (s16)(work->yaw + 0x800), p->world_mtx, 0);
    case EMBRYO_PL_LATCH_BURST:
        {
            EmbryoPlayerLatchedPart *base = work->parts;
            p = &base[8];
            if (work->anim_state.b.b1 < 0xF && !(work->anim_state.b.b1 & 1)) {
                esp_spawn_basic(((actor_rand_u8() & 0xFF) << 3) + 0x400, work->yaw, base[8].world_mtx, 0);
            }
            if (work->anim_state.b.b1 == 0x2D || work->anim_state.b.b1 == 0x30 || work->anim_state.b.b1 == 5) {
                esp_spawn_basic(0x21000, work->yaw, p->world_mtx, 0);
            }
        }
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        work->state.b.b2 += skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        actor_apply_local_vel_xz(work, 0);
        break;
    case EMBRYO_PL_LATCH_DEAD:
        work->state.w = 0x07000000;
        break;
    }
}

void g_embryo_pl_death_dispatch(void *actor) {
    ((EmbryoStateFn)(&k_g_embryo_pl_death_tbl)[((EmbryoStateHdr *)actor)->sub_state])();
}
