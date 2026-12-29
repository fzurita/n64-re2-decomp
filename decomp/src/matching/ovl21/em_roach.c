/* Merged Pure-C TU: ovl21/ovl21_mod_01 (27 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_enums.h"
#include "common.h"

typedef struct {
    s16 part_idx;
    s16 ofs_x;
    s16 ofs_y;
    s16 ofs_z;
    u8 pad08[6];
} RoachLatchPosEntry;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x288];
        u8 *player_ptr;
        u8 pad28C[0x2AC];
        u8 frame_toggle;
        u8 pad539[0x1503];
        u32 game_flags;
        u8 pad1A40[0x20];
        u32 scenario_flags;
        u8 pad1A64[0x21];
        u8 pl_routine_1;
        u8 pad1A86[0x26];
        s32 pl_pos_y;
        u8 pad1AB0[0x1C2];
        s16 pl_hp;
        u8 pad1C74[0xCC];
        void *lead_roach_ptr;
    } s18000;
} GameState;
typedef struct {
    u32 mask;
} RoachLatchMask;
typedef struct {
    u32 be_flg;
    u32 routine;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x170];
    s32 anim_data_ptr;
    u8 pad1A8[0x4A];
    s16 hp;
    u8 pad1F4[0x24];
    s32 bone_data_ptr;
    u8 pad21C[0x53];
    u8 hit_cooldown;
    u8 pad270[0x1C];
    u32 player_dist;
    u8 pad290[0x2A];
    u16 ai_flags;
    u8 pad2BC[6];
    u8 latch_slot;
    u8 stomp_flag;
    u8 burn_fx_timer;
} RoachUpdateWork;
typedef struct {
    u8 pad0[4];
    u8 routine_0;
    u8 routine_1;
    u8 routine_2;
    u8 routine_3;
} RoachRoutineBytes;
typedef struct {
    s32 w[8];
} Chunk32;
typedef struct {
    u8 pad00[0x182FC];
    void (*pl_grab_cb)(void);
} RoachInitGameState;
typedef struct {
    s16 pipe_angle;
    s16 pipe_ang_step;
    s16 target_yaw;
    s16 ai_flags;
    s16 latch_pos_x;
    s16 latch_pos_y;
    s16 latch_pos_z;
    u8 latch_slot;
    u8 stomp_flag;
    u8 burn_fx_timer;
} RoachPipeState;
typedef struct {
    u8 pad00[0x2F0];
    s32 wing_l_visible;
    u8 pad2F4[0x174];
    s32 wing_r_visible;
} Parts;
typedef struct {
    u32 be_flg;
    s32 routine;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x3A];
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0xC2];
    s16 col_ofs_x;
    s16 col_ofs_y;
    s16 col_ofs_z;
    s16 col_rad_x;
    s16 col_rad_y;
    s16 col_rad_z;
    s16 col_floor;
    s16 col_ceil;
    u8 pad13C[0x6E];
    u16 status_flags;
    u8 pad1AC[0xC];
    Chunk32 local_mtx;
    s16 local_rot_x;
    s16 local_rot_y;
    s16 local_rot_z;
    u8 pad1DE[0xA];
    s32 anim_state;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0x14];
    u8 shadow_work[0x2C];
    Parts *parts;
    u8 pad238[0x25];
    s8 floor_id;
    u8 pad25E[6];
    s16 ai_var_0;
    u8 pad266[2];
    s16 ai_var_1;
    u8 pad26A[2];
    s16 ai_var_2;
    u8 pad26E[0x16];
    s32 scale_param;
    u8 pad288[2];
    s16 sight_range;
    u8 pad28C[0x28];
    RoachPipeState pipe_state;
} RoachInitWork;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    s32 pos_x;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } y;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x8];
    void *rot_mtx_ptr;
    u8 pad74[0x164];
    s16 local_rot_x;
    s16 local_rot_y;
    s16 local_rot_z;
    u8 pad1DE[0x2];
    s16 vel_x;
    u8 pad1E2[0xD2];
    s16 pipe_angle;
    s16 pipe_ang_step;
    s16 target_yaw;
    u16 ai_flags;
} RoachCrawlWork;
typedef struct {
    s16 vx, vy, vz;
} SVECTOR3;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u16 idx;
    s16 x, y, z;
    SVECTOR3 rot;
} TargetInfo;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A3C];
        u32 game_flags;
        u8 pad1A40[0x44];
        s8 pl_routine_0;
        s8 pl_routine_1;
        u8 pad1A86[0x22];
        s32 pl_pos_x;
        s32 pl_pos_y;
        s32 pl_pos_z;
        u8 pad1AB4[0x1BE];
        s16 pl_hp;
        u8 pad1C74[0x30];
        s32 pl_grab_ofs_x;
        s32 pl_grab_ofs_z;
        u8 pad1CAC[8];
        u8 *pl_parts_ptr;
        u8 pad1CB8[0x18];
        void *pl_grabber_ptr;
        u8 pad1CD4[0x1B];
        u8 pl_grab_state;
    } s18000;
} RoachFlyGameState;
typedef struct {
    u32 be_flg;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1AC];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[0xE];
    s16 state_timer;
    u16 accel_step;
    u8 pad1F8[0xE];
    s8 sfx_timer;
    u8 pad207[0x1D];
    s32 grab_ofs_x;
    s32 grab_ofs_z;
    u8 pad22C[8];
    Parts *parts;
    u8 pad238[0x82];
    u16 ai_flags;
    s16 latch_pos_x;
    s16 latch_pos_y;
    s16 latch_pos_z;
    u8 latch_slot;
} RoachFlyWork;
typedef struct {
    u32 flags;
    union {
        s32 w;
        struct {
            u8 b0, b1, sub, b3;
        } b;
    } state;
    u8 pad08[0x20];
    union {
        s32 l;
        struct {
            s16 hi, lo;
        } s;
    } pos_x;
    s32 pos_y;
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
    u8 pad6A[6];
    void *rot_mtx_ptr;
    u8 pad74[0x144];
    u8 local_mtx[0x20];
    s16 local_rot_x;
    s16 local_rot_y;
    s16 local_rot_z;
    u8 pad1DE[2];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[0xE];
    u16 fall_accel;
    u8 pad1F6[0x3E];
    Parts *parts;
    u8 pad238[0x82];
    u16 ai_flags;
    u8 pad2BC[6];
    u8 latch_slot;
} RoachDetachWork;
typedef struct {
    u16 part_idx;
    s16 ofs_x;
    s16 ofs_y;
    s16 ofs_z;
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
} RoachLatchEntry;
typedef struct {
    u8 pad00[0x38];
    u8 world_mtx[0x140];
} RoachPlayerPart;
typedef struct {
    u32 be_flg;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
    u8 pad6A[6];
    void *rot_mtx_ptr;
    u8 pad74[0x180];
    s16 state_timer;
    u8 pad1F6[0xCC];
    u8 latch_slot;
} RoachLatchWork;
typedef struct {
    u8 pad00[0x1825E];
    u16 pad_pressed_mask;
    u8 pad18260[0x19A84 - 0x18260];
    s8 pl_routine_0;
    s8 pl_routine_1;
    u8 pad19A86[0x19CB4 - 0x19A86];
    RoachPlayerPart *pl_parts_ptr;
} RoachLatchGameState;
typedef struct {
    u16 part_idx;
    s16 ofs_x;
    s16 ofs_y;
    s16 ofs_z;
    s16 rot[3];
} RoachDetachLatchEntry;
typedef struct {
    u8 pad0[0x19AAA];
    s16 pl_pos_x_lo;
    u8 pad19AAC[6];
    s16 pl_pos_z_lo;
    u8 pad19AB4[0x200];
    u8 *pl_parts_ptr;
} RoachDetachGameState;
typedef struct {
    s16 x, y, z, pad;
} RoachFallVelVec;
typedef struct {
    u8 pad00[0x2F0];
    s32 wing_l_visible;
    u8 pad2F4[0x468 - 0x2F4];
    s32 wing_r_visible;
} RoachDieParts;
typedef struct {
    u8 pad00[6];
    u8 routine_2;
    u8 pad07[0x21];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[4];
    s16 pipe_limit_z;
    u8 pad3A[0x36];
    void *rot_mtx_ptr;
    u8 pad74[0x164];
    s16 local_rot_x;
    s16 local_rot_y;
    s16 local_rot_z;
    s16 local_rot_pad;
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[0x10];
    s16 state_timer;
    u8 pad1F6[0x3E];
    RoachDieParts *parts;
} RoachDieFallWork;
typedef union {
    s32 w;
    struct {
        s16 hi;
        s16 lo;
    } h;
} U32_16;
typedef struct {
    u8 pad[0x19A88];
    u8 player_char_id;
} RoachGrabGameState;
typedef struct {
    u8 pad[0x2C4];
    s8 burn_fx_timer;
} RoachHitFxWork;
typedef struct {
    u8 pad0[0x21962];
    u8 fx_env_flags;
} RoachPartFlagGameState;

extern s32 g_roach_rumble_power_tbl[];
extern void (*k_roach_main_state_tbl[])(void *, s32, s32);
extern s32 g_roach_swarm_kill_flag;
extern u32 g_roach_rumble_decay_timer;
extern void (*k_roach_move_think_tbl[])(void *);
extern void (*k_roach_move_exec_tbl[])(void *, s32, s32);
extern s32 g_player_state_word;
extern u16 g_player_routine_sub;
extern s32 g_pad_stick_dir_pressed;
extern const RoachFallVelVec k_roach_detach_fall_vel;
extern s32 k_roach_death_tbl;
extern void (*k_roach_pl_grab_tbl[])(void *, s32, s32, s32);

extern void actor_trigger_anim_sfx(void *);
extern void col_update_actor_cylinders(void *, void *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s16 actor_calc_turn_step_yaw(RoachCrawlWork *, s16, s32);
extern void actor_turn_toward_xz(RoachFlyWork *, s32, s32, s32);
extern s32 gte_sqrt_u32(s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern s32 sndmgr_queue_sfx_3d();
extern void re2_memset();
void roach_player_grab_update(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void roach_snap_to_pipe(void *arg0);
u32 roach_alloc_latch_slot(void);
void roach_spawn_hit_effect(RoachHitFxWork *arg0, s32 arg1);
void roach_spawn_esp(void *arg0, s32 arg1, s32 arg2, s32 arg3);

void roach_update(RoachUpdateWork *arg0) {
    extern GameState g_game_state;
    extern RoachLatchPosEntry k_roach_latch_point_tbl[];
    extern u32 g_roach_latched_count;
    extern s32 g_roach_swarm_drain_timer;

    RoachLatchPosEntry *ent = &k_roach_latch_point_tbl[arg0->latch_slot];

    if (arg0 == g_game_state.s18000.lead_roach_ptr) {
        if (g_roach_latched_count != 0) {
            if (g_game_state.s18000.pl_hp > 0 && !(g_game_state.s18000.game_flags & 0x04000000)) {
                pad_rumble_add_large(1, g_roach_rumble_power_tbl[g_roach_latched_count], 0);
                g_roach_rumble_power_tbl[32] = 0xBE;
            } else {
                pad_rumble_add_large(1, g_roach_rumble_power_tbl[32], 0);
                if (g_game_state.s18000.frame_toggle != 0 && g_roach_rumble_power_tbl[31] != 0) {
                    g_roach_rumble_power_tbl[32]--;
                }
                g_roach_rumble_decay_timer++;
            }
        }
    }
    if ((arg0->routine & ~0xFF) == 0x01030100) {
        arg0->pos_x = ent->ofs_x;
        arg0->pos_y = ent->ofs_y;
        arg0->pos_z = ent->ofs_z;
    }
    if (!(g_game_state.s18000.scenario_flags & 0x20000000)) {
        if (arg0->hit_cooldown & 0x7F) {
            arg0->hit_cooldown--;
        }
        k_roach_main_state_tbl[((RoachRoutineBytes *)arg0)->routine_0](arg0, arg0->anim_data_ptr, arg0->bone_data_ptr);
        actor_trigger_anim_sfx(arg0);
        if (arg0->ai_flags & 8) {
            if (arg0->pos_x >= -0x1C83) {
                arg0->pos_x = -0x1C84;
            }
            if (arg0->pos_x < -0x6978) {
                arg0->pos_x = -0x6978;
            }
            if (arg0->player_dist < 0x226U && (g_game_state.s18000.pl_pos_y - 0x20) < arg0->pos_y && arg0->stomp_flag == 0) {
                if ((u32)(g_game_state.s18000.pl_routine_1 - 1) < 4U) {
                    arg0->stomp_flag = 1;
                    arg0->hp = -1;
                    arg0->ai_flags |= 4;
                    arg0->be_flg |= 0xA;
                    if (g_roach_rumble_decay_timer < 0xA0U) {
                        pad_rumble_add_small(2, 0);
                    }
                    arg0->routine = 0x03000000;
                }
            }
        }
        if (g_roach_latched_count < 3U) {
            g_roach_swarm_drain_timer = 0;
        }
        if (g_roach_swarm_kill_flag != 0 && !(arg0->ai_flags & 1)) {
            arg0->routine = 0x01020000;
        }
        if (arg0->burn_fx_timer != 0) {
            if (arg0->burn_fx_timer == 1) {
                roach_spawn_esp(arg0, 6, 0, 0xC00);
            }
            arg0->burn_fx_timer--;
        }
        col_update_actor_cylinders(arg0, g_game_state.s18000.player_ptr + 0x28);
    }
}

void roach_init(RoachInitWork *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void em_util_reset_local_rot_mtx(RoachInitWork *);
    extern void skelanim_step_euler_keyframe(RoachInitWork *, s32, s32, s32);
    extern RoachInitGameState g_game_state;
    extern Chunk32 k_gte_identity_mtx;
    extern s32 g_roach_latch_slot_mask;
    extern s32 g_roach_latched_count;
    extern s32 g_roach_swarm_drain_timer;

    Parts *parts = arg0->parts;
    RoachPipeState *sub;

    g_game_state.pl_grab_cb = roach_player_grab_update;
    *(s32 *)((u8 *)arg0 + 4) = 0x01000000;
    arg0->hp = 0xA;
    arg0->floor_id = 0;
    g_roach_latch_slot_mask = 0;
    g_roach_latched_count = 0;
    g_roach_swarm_drain_timer = 0;
    g_roach_swarm_kill_flag = 0;
    arg0->ai_var_2 = 0;
    arg0->ai_var_1 = 0;
    arg0->ai_var_0 = 0;
    arg0->pipe_state.pipe_angle = 0;
    arg0->pipe_state.pipe_ang_step = 0;
    arg0->pipe_state.target_yaw = 0;
    arg0->pipe_state.ai_flags = 0;
    arg0->pipe_state.latch_slot = 0;
    arg0->status_flags |= 0x2000;
    arg0->be_flg |= 0x800000;
    sub = &arg0->pipe_state;
    sub->latch_pos_z = 0;
    sub->latch_pos_y = 0;
    arg0->pipe_state.latch_pos_x = 0;
    arg0->pipe_state.stomp_flag = 0;
    arg0->pipe_state.burn_fx_timer = 0;
    arg0->anim_state = 0x01000000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    parts->wing_l_visible = 0;
    parts->wing_r_visible = 0;
    arg0->local_rot_y = 0xC00;
    arg0->local_rot_x = 0;
    arg0->local_rot_z = 0;
    arg0->be_flg |= 0x02000000;
    arg0->local_mtx = k_gte_identity_mtx;
    arg0->scale_param = 1;
    arg0->col_ceil = 0x64;
    arg0->col_ofs_z = 0;
    arg0->col_rad_y = 0;
    arg0->col_rad_x = 0;
    arg0->col_ofs_x = 1;
    arg0->col_rad_z = 1;
    arg0->col_ofs_y = 1;
    arg0->col_floor = 1;
    arg0->sight_range = 0x320;
    em_util_reset_local_rot_mtx(arg0);
    arg0->rot_y = (actor_rand_u8() & 0xFF) * 0x10;
    arg0->rot_z = 0;
    roach_snap_to_pipe(arg0);
    arg0->be_flg |= 0x1C000002;
    shadow_alloc_slot(arg0->shadow_work, 0, 0, 0, &arg0->pos_x);
}

void roach_move(void *arg0, s32 arg1, s32 arg2) {
    k_roach_move_think_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0);
    k_roach_move_exec_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void roach_idle_think(void) {

}

enum RoachIdleStep {
    ROACH_IDLE_ANIM_A = 0,
    ROACH_IDLE_ANIM_B = 1
};

void roach_idle_exec(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 em_util_step_anim_primary();

    *(u16 *)((u8 *)arg0 + 0x2BA) |= 8;
    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case ROACH_IDLE_ANIM_A:
        if (em_util_step_anim_primary(arg0, 1, 0, 0) != 0) {
            if (!(actor_rand_u8() & 2)) {
                *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
            } else {
                *(u8 *)((u8 *)arg0 + 6) += 1;
            }
        }
        break;
    case ROACH_IDLE_ANIM_B:
        *(u8 *)((u8 *)arg0 + 6) -= em_util_step_anim_primary(arg0, 0, 0, 0);
        if (*(u8 *)((u8 *)arg0 + 6) != 0) {
            if (!(actor_rand_u8() & 2)) {
                *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
            } else {
                *(u8 *)((u8 *)arg0 + 6) -= 1;
            }
        }
        break;
    }
}

void roach_crawl_think(void) {

}

enum RoachCrawlStep {
    ROACH_CRAWL_INIT_PIPE_ANGLE = 0,
    ROACH_CRAWL_PICK_HEADING    = 1,
    ROACH_CRAWL_ADVANCE         = 2
};

void roach_crawl_exec(RoachCrawlWork *arg0) {
    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern s32 actor_rand_u8(void);
    extern s32 gte_rcos(s16);
    extern s32 gte_rsin(s16);
    extern void gte_rot_matrix_yxz(s16 *, void *);
    extern void sndmgr_queue_actor_sfx(s32, RoachCrawlWork *);
    extern void camutil_rotate_vec_y(s16, SVECTOR *, SVECTOR *);

    SVECTOR sp10;
    s16 d;

    arg0->ai_flags |= 8;
    switch (arg0->state.b.b2) {
    case ROACH_CRAWL_INIT_PIPE_ANGLE:
        arg0->pipe_angle = actor_atan2_xz(-0x6270, -0x708, arg0->z.s.lo, arg0->y.s.lo);
        arg0->vel_x = 0;
        arg0->state.b.b2++;
    case ROACH_CRAWL_PICK_HEADING:
        if (!(actor_rand_u8() & 3)) {
            if (arg0->y.l < -0x708 && !(actor_rand_u8() & 3)) {
                arg0->state.w = 0x01020000;
            } else {
                arg0->state.w = 0x01000000;
            }
            return;
        }
        if ((actor_rand_u8() & 3) == 2) {
            sndmgr_queue_actor_sfx(0, arg0);
        }
        arg0->target_yaw = (s16)(arg0->rot_y - 0x400) + (actor_rand_u8() & 0xFF) * 8;
        arg0->state.b.b2++;
    case ROACH_CRAWL_ADVANCE:
        if (arg0->vel_x < 0x8C) {
            arg0->vel_x += 0x14;
        }
        sp10.vz = arg0->vel_x;
        sp10.vx = 0;
        sp10.vy = 0;
        d = actor_calc_turn_step_yaw(arg0, arg0->target_yaw, 0x20);
        if (d == 0) {
            arg0->state.b.b2 = 1;
        }
        arg0->rot_y += d;
        camutil_rotate_vec_y(arg0->rot_y, &sp10, &sp10);
        arg0->pipe_ang_step = (sp10.vz * 0x64000) / 1130400;
        arg0->pipe_angle = (arg0->pipe_angle + arg0->pipe_ang_step) & 0xFFF;
        arg0->pos_x += sp10.vx;
        arg0->z.l = (gte_rcos(arg0->pipe_angle) * 0x708) / 4096 - 0x6270;
        arg0->y.l = (-(gte_rsin(arg0->pipe_angle) * 0x708)) / 4096 - 0x708;
        arg0->local_rot_y = 0xC00;
        arg0->local_rot_z = 0xC00 - arg0->pipe_angle;
        gte_rot_matrix_yxz(&arg0->local_rot_x, arg0->rot_mtx_ptr);
        break;
    }
}

void roach_fly_attack_think(void) {

}

enum RoachFlyStep {
    ROACH_FLY_TAKEOFF_INIT = 0,
    ROACH_FLY_TAKEOFF_ANIM = 1,
    ROACH_FLY_HOMING       = 2
};

void roach_fly_attack_exec(RoachFlyWork *arg0) {
    extern void actor_apply_local_vel_xz(RoachFlyWork *, s32);
    extern s32 em_util_step_anim_primary(RoachFlyWork *, s32, s32, s32);
    extern void em_util_reset_local_rot_mtx(RoachFlyWork *);
    extern void gte_rot_matrix_yxz(SVECTOR3 *, MATRIX *);
    extern void gte_comp_matrix_asm(void *, MATRIX *, MATRIX *);
    extern void sndmgr_queue_actor_sfx(s32, RoachFlyWork *);
    extern RoachFlyGameState g_game_state;
    extern TargetInfo k_roach_latch_point_tbl[];
    extern u32 g_roach_latch_slot_mask;
    extern s32 g_roach_latched_count;
    extern u32 g_roach_swarm_drain_timer;

    MATRIX mat2;
    MATRIX mat1;
    s32 pad[4];
    Parts *parts;

    parts = arg0->parts;
    arg0->ai_flags |= 8;
    switch (arg0->state.b.b2) {
    case ROACH_FLY_TAKEOFF_INIT:
        sndmgr_queue_actor_sfx(3, arg0);
        parts->wing_l_visible = 1;
        parts->wing_r_visible = 1;
        arg0->state_timer = 0;
        arg0->accel_step = 0;
        arg0->sfx_timer = 0;
        arg0->vel_x = 0;
        arg0->vel_y = 0;
        arg0->vel_z = 0;
        arg0->latch_slot = roach_alloc_latch_slot();
        arg0->ai_flags |= 1;
        arg0->state.b.b2++;
    case ROACH_FLY_TAKEOFF_ANIM:
        if (em_util_step_anim_primary(arg0, 2, 0, 0) != 0) {
            em_util_reset_local_rot_mtx(arg0);
            actor_turn_toward_xz(arg0, g_game_state.s18000.pl_pos_x, g_game_state.s18000.pl_pos_z, 0x800);
            arg0->state_timer = 0;
            arg0->be_flg |= 0x2000;
            arg0->state.b.b2++;
        }
        break;
    case ROACH_FLY_HOMING:
        {
            s32 dy, dist, dz;
            TargetInfo *ti;
            u8 *p;
            s32 dx, dz2;
            s32 hit;

            em_util_step_anim_primary(arg0, 3, 0, 0);
            dz = -0x6270 - arg0->pos_z;
            dy = -0x708 - arg0->pos_y;
            dist = gte_sqrt_u32(dz * dz + dy * dy);
            if (++arg0->sfx_timer == 0x10) {
                arg0->sfx_timer = 0;
                sndmgr_queue_actor_sfx(3, arg0);
            }
            if (dist >= 0x709) {
                if ((arg0->ai_flags & 2) || arg0->state_timer >= 0x5A) {
                    arg0->ai_flags &= ~2;
                    roach_snap_to_pipe(arg0);
                    parts->wing_l_visible = 0;
                    parts->wing_r_visible = 0;
                    arg0->ai_flags &= ~1;
                    g_roach_latch_slot_mask &= ~(1 << arg0->latch_slot);
                    arg0->be_flg &= ~0x2000;
                    {
                        s32 *st = &arg0->state.w;
                        *st = 0x01000000;
                    }
                    return;
                }
                arg0->vel_y = 0;
                arg0->pos_z = -0x6270 - (dz * 0x708) / dist;
                arg0->pos_y = -0x708 - (dy * 0x708) / dist;
            }
            if (arg0->state_timer < 0x5A) {
                arg0->state_timer++;
            }
            ti = &k_roach_latch_point_tbl[arg0->latch_slot];
            p = g_game_state.s18000.pl_parts_ptr;
            gte_rot_matrix_yxz(&ti->rot, &mat1);
            mat1.t[0] = ti->x;
            mat1.t[1] = ti->y;
            mat1.t[2] = ti->z;
            gte_comp_matrix_asm(p + ti->idx * 0x178 + 0x38, &mat1, &mat2);
            arg0->latch_pos_x = mat2.t[0];
            arg0->latch_pos_y = mat2.t[1];
            arg0->latch_pos_z = mat2.t[2];
            dx = arg0->pos_x - mat2.t[0];
            dz2 = arg0->pos_z - mat2.t[2];
            hit = 0;
            if (gte_sqrt_u32(dx * dx + dz2 * dz2) < 0xC8) {
                s32 ady = arg0->pos_y - arg0->latch_pos_y;
                if (ady < 0) {
                    ady = -ady;
                }
                if (ady < 0xC8) {
                    hit = 1;
                }
            }
            if (hit != 0) {
                arg0->ai_flags = (arg0->ai_flags | 2) & ~8;
                g_roach_latched_count++;
                if (g_game_state.s18000.pl_grab_state == 0) {
                    g_game_state.s18000.pl_routine_0 = 5;
                    g_game_state.s18000.pl_routine_1 = 0;
                    g_game_state.s18000.pl_grabber_ptr = arg0;
                    g_game_state.s18000.pl_grab_ofs_x = arg0->grab_ofs_x;
                    g_player_routine_sub = 0;
                    g_game_state.s18000.pl_grab_ofs_z = arg0->grab_ofs_z;
                    if (g_roach_swarm_drain_timer >= 0xE2U) {
                        g_player_state_word = 0x03000000;
                        g_game_state.s18000.pl_hp = -1;
                        g_game_state.s18000.pl_grab_state = 0x80;
                        g_roach_swarm_kill_flag = 1;
                        g_game_state.s18000.game_flags |= 0x04000000;
                    }
                }
                arg0->state.w = 0x01030000;
                arg0->be_flg &= ~0x2000;
                if (g_roach_rumble_decay_timer < 0xA0U) {
                    pad_rumble_add_small(4, 0);
                    pad_rumble_add_ramp(0xC, 0x8C, 0x32, 1);
                }
            } else {
                if (!(arg0->ai_flags & 2) && arg0->state_timer < 0x5A) {
                    actor_turn_toward_xz(arg0, arg0->latch_pos_x, arg0->latch_pos_z, 0x40);
                    dy = arg0->latch_pos_y - (arg0->pos_y + arg0->vel_y);
                    if (dy >= 0x65) {
                        dy = 0x64;
                    }
                    if (dy < -0x64) {
                        dy = -0x64;
                    }
                    arg0->vel_y = dy;
                } else {
                    arg0->vel_y++;
                }
                arg0->pos_y += arg0->vel_y;
                if (arg0->vel_x < 0xC8) {
                    arg0->vel_x += arg0->accel_step++;
                }
                actor_apply_local_vel_xz(arg0, 0);
            }
        }
        break;
    }
}

void roach_latch_think(void) {

}

enum RoachLatchStep {
    ROACH_LATCH_ATTACH_INIT = 0,
    ROACH_LATCH_CLING_DRAIN = 1
};

void roach_latch_exec(RoachLatchWork *arg0) {
    extern u32 actor_rand_u8(void);
    extern void em_util_step_anim_primary(RoachLatchWork *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, RoachLatchWork *);
    extern RoachLatchGameState g_game_state;
    extern RoachLatchEntry k_roach_latch_point_tbl[];
    extern u32 g_roach_latched_count[1];
    extern s32 g_roach_swarm_drain_timer;

    RoachPlayerPart *base = g_game_state.pl_parts_ptr;
    RoachLatchEntry *p = &k_roach_latch_point_tbl[arg0->latch_slot];

    switch (arg0->routine.b.b2) {
    case ROACH_LATCH_ATTACH_INIT:
        sndmgr_queue_actor_sfx(3, arg0);
        arg0->be_flg |= 0x03000000;
        arg0->rot_x = p->rot_x;
        arg0->rot_y = p->rot_y;
        arg0->rot_z = p->rot_z;
        arg0->rot_mtx_ptr = base[p->part_idx].world_mtx;
        arg0->state_timer = ((u8)actor_rand_u8() >> 4) + 0x5A;
        arg0->routine.b.b2++;
    case ROACH_LATCH_CLING_DRAIN:
        arg0->pos_x = p->ofs_x;
        arg0->pos_y = p->ofs_y;
        arg0->pos_z = p->ofs_z;
        em_util_step_anim_primary(arg0, 2, 0, 0);
        if (g_game_state.pad_pressed_mask != 0 || g_pad_stick_dir_pressed != 0) {
            arg0->state_timer -= 8;
        } else {
            arg0->state_timer--;
        }
        if (arg0->state_timer < 0 && g_roach_swarm_kill_flag == 0) {
            arg0->routine.w = 0x01040000;
            if (--g_roach_latched_count[0] == 0) {
                g_game_state.pl_routine_0 = 1;
                g_game_state.pl_routine_1 = 0;
                g_player_routine_sub = 0;
            }
        }
        break;
    }
    if (g_roach_latched_count[0] >= 3U) {
        g_roach_swarm_drain_timer++;
    }
}

void roach_detach_fall_think(void) {

}

enum RoachDetachStep {
    ROACH_DETACH_LAUNCH  = 0,
    ROACH_DETACH_FALLING = 1
};

void roach_detach_fall_exec(RoachDetachWork *arg0) {
    extern s32 actor_apply_local_vel_xz();
    extern s16 actor_atan2_xz();
    extern void em_util_reset_local_rot_mtx();
    extern s32 gte_rot_matrix_yxz();
    extern s32 gte_comp_matrix_asm();
    extern s32 sca_query_floor_ceil_y();
    extern s32 sndmgr_queue_actor_sfx();
    extern void camutil_rotate_vec_y();
    extern RoachDetachGameState g_game_state;
    extern s32 g_sca_query_ceil_y;
    extern RoachDetachLatchEntry k_roach_latch_point_tbl[];
    extern RoachLatchMask g_roach_latch_slot_mask;

    RoachFallVelVec sv;
    MATRIX m0;
    MATRIX m1;
    s32 pad[4];
    Parts *parts;

    parts = arg0->parts;
    sv = k_roach_detach_fall_vel;
    switch (arg0->state.b.sub) {
    case ROACH_DETACH_LAUNCH: {
        RoachDetachLatchEntry *tbl = &k_roach_latch_point_tbl[arg0->latch_slot];
        u8 *p;
        s16 ang;
        arg0->flags &= 0xFEFFFFFF;
        p = g_game_state.pl_parts_ptr;
        gte_rot_matrix_yxz(tbl->rot, &m0);
        m0.t[0] = tbl->ofs_x;
        m0.t[1] = tbl->ofs_y;
        m0.t[2] = tbl->ofs_z;
        gte_comp_matrix_asm(p + tbl->part_idx * 0x178 + 0x38, &m0, &m1);
        arg0->pos_x.l = m1.t[0];
        arg0->pos_y = m1.t[1];
        arg0->pos_z.l = m1.t[2];
        ang = actor_atan2_xz(g_game_state.pl_pos_x_lo, g_game_state.pl_pos_z_lo, arg0->pos_x.s.lo, arg0->pos_z.s.lo);
        arg0->vel_x = 0x32;
        arg0->vel_z = 0;
        camutil_rotate_vec_y(ang, &arg0->vel_x, &arg0->vel_x);
        arg0->rot_x = 0;
        arg0->rot_y = 0;
        arg0->rot_z = 0;
        arg0->rot_mtx_ptr = arg0->local_mtx;
        em_util_reset_local_rot_mtx(arg0);
        arg0->fall_accel = 0;
        arg0->vel_y = 0x14;
        arg0->state.b.sub += 1;
    }
    case ROACH_DETACH_FALLING: {
        s32 diff;
        s16 flr;
        actor_apply_local_vel_xz(arg0, 0);
        arg0->fall_accel += 2;
        arg0->vel_y += arg0->fall_accel;
        arg0->pos_y += arg0->vel_y;
        diff = arg0->local_rot_z - 0xC00;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff > 0x10) {
            if (arg0->local_rot_z >= 0xC00) {
                arg0->local_rot_z += 0x10;
            } else {
                arg0->local_rot_z -= 0x10;
            }
            gte_rot_matrix_yxz(&arg0->local_rot_x, arg0->rot_mtx_ptr);
        }
        flr = sca_query_floor_ceil_y(&arg0->pos_x, 1, 0x400, 0);
        if (g_sca_query_ceil_y < flr) {
            flr = g_sca_query_ceil_y;
        }
        if (arg0->pos_y >= flr) {
            sndmgr_queue_actor_sfx(1, arg0);
            arg0->pos_y = flr;
            roach_snap_to_pipe(arg0);
            parts->wing_l_visible = 0;
            parts->wing_r_visible = 0;
            arg0->ai_flags &= 0xFFFE;
            g_roach_latch_slot_mask.mask &= ~(1 << arg0->latch_slot);
            arg0->state.w = 0x01000000;
        }
        break;
    }
    }
}

void roach_select_death_type(void *arg0) {
    if ((*(u16 *)((s8 *)(arg0) + (0x2BA))) & 4) {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 1;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
}

s32 roach_die(s32 arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (5))) != 0xFF) {
        roach_spawn_hit_effect(arg0, (*(u8 *)((s8 *)(arg0) + (5))));
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        roach_select_death_type(arg0);
    }
    return ((s32 (*)(s32, s32, s32)) (&k_roach_death_tbl)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])(arg0, arg1, arg2);
}

void roach_event_noop(void) {

}

void roach_dead_noop(void) {

}

enum RoachDieFallStep {
    ROACH_DIE_FALL_INIT  = 0,
    ROACH_DIE_FALL_DROP  = 1,
    ROACH_DIE_FALL_FLAP  = 2,
    ROACH_DIE_FALL_SLIDE = 3,
    ROACH_DIE_FALL_REST  = 4
};

void roach_die_fall(RoachDieFallWork *arg0) {
    extern s32 em_util_step_anim_primary(RoachDieFallWork *, s32, s32, s32);
    extern void gte_rot_matrix_yxz(s16 *, void *);
    extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
    extern U32_16 g_sca_query_ceil_y;

    RoachDieParts *parts = arg0->parts;
    s32 diff;
    s16 y;

    switch (arg0->routine_2) {
    case ROACH_DIE_FALL_INIT:
        arg0->state_timer = 0;
        arg0->vel_y = 0x32;
        arg0->routine_2++;
    case ROACH_DIE_FALL_DROP:
        arg0->state_timer += 2;
        arg0->vel_y += arg0->state_timer;
        arg0->pos_y += arg0->vel_y;
        diff = arg0->local_rot_z - 0xC00;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff >= 0x11) {
            if (arg0->local_rot_z < 0xC00) {
                arg0->local_rot_z -= 0x10;
            } else {
                arg0->local_rot_z += 0x10;
            }
            gte_rot_matrix_yxz(&arg0->local_rot_x, arg0->rot_mtx_ptr);
        }
        y = sca_query_floor_ceil_y(&arg0->pos_x, 1, 0x400, 0);
        if (g_sca_query_ceil_y.w < y) {
            y = g_sca_query_ceil_y.w;
        }
        if (y >= -0x1C1F && arg0->pos_y >= y) {
            arg0->pos_y = y;
            parts->wing_l_visible = 1;
            parts->wing_r_visible = 1;
            arg0->vel_y = 0x14;
            arg0->routine_2++;
        }
        break;
    case ROACH_DIE_FALL_FLAP:
        arg0->routine_2 += em_util_step_anim_primary(arg0, 4, 0, 0);
    case ROACH_DIE_FALL_SLIDE:
        arg0->pos_y += arg0->vel_y;
        roach_snap_to_pipe(arg0);
        if (arg0->pos_z == arg0->pipe_limit_z) {
            arg0->routine_2++;
        }
        break;
    case ROACH_DIE_FALL_REST:
        break;
    }
}

enum RoachStompStep {
    ROACH_STOMP_INIT_FX     = 0,
    ROACH_STOMP_SQUASH_HOLD = 1
};

void roach_die_stomp(void *arg0) {
    extern s32 em_util_step_anim_primary();
    extern s32 esp_spawn_basic();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 k_gte_identity_mtx;

    u16 sp10[3];
    u8 temp_v1;
    void *temp_s1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
    switch (temp_v1) {
    case ROACH_STOMP_INIT_FX:
        sndmgr_queue_actor_sfx(2, arg0);
        sp10[0] = (*(u16 *)((s8 *)(arg0) + (0x2A)));
        sp10[1] = (*(u16 *)((s8 *)(arg0) + (0x2E)));
        sp10[2] = (*(u16 *)((s8 *)(arg0) + (0x32)));
        (*(s32 *)((s8 *)(temp_s1) + (0x2F0))) = 1;
        (*(s32 *)((s8 *)(temp_s1) + (0x468))) = 1;
        esp_spawn_basic(0x100C00, 0, &k_gte_identity_mtx, sp10);
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;
    case ROACH_STOMP_SQUASH_HOLD:
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
        em_util_step_anim_primary(arg0, 4, 0, 0);
        return;
    }
}

void roach_player_grab_update(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern RoachGrabGameState g_game_state;

    s32 idx = (g_game_state.player_char_id == 0xF);
    k_roach_pl_grab_tbl[idx](arg0, arg1, arg2, arg3);
}

enum RoachPlayerShakeStep {
    ROACH_PL_SHAKE_INIT  = 0,
    ROACH_PL_SHAKE_ENTER = 1,
    ROACH_PL_SHAKE_LOOP  = 2
};

void roach_player_shake_default(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case ROACH_PL_SHAKE_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0;
        sndmgr_queue_sfx_3d(0x04000001, (unsigned char *)(arg0) + 0x28);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);

    case ROACH_PL_SHAKE_ENTER:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000000;
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
            return;
        }
        return;
    case ROACH_PL_SHAKE_LOOP:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        break;
    }
}

enum RoachSherryShakeStep {
    ROACH_SHERRY_SHAKE_INIT = 0,
    ROACH_SHERRY_SHAKE_LOOP = 1
};

void roach_player_shake_sherry(void *arg0) {
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case ROACH_SHERRY_SHAKE_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0F000000;
        sndmgr_queue_sfx_3d(0x04000001, (unsigned char *)(arg0) + 0x28);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);

    case ROACH_SHERRY_SHAKE_LOOP:
        skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x400);
        return;
    }
}

void roach_snap_to_pipe(void *arg0) {
    extern s32 actor_atan2_xz();
    extern s32 gte_rcos();
    extern s32 gte_rsin();
    extern s32 gte_rot_matrix_yxz();

    s16 temp_v0;
    s32 var_v0;

    temp_v0 = actor_atan2_xz(-0x6270, -0x708, (*(s16 *)((s8 *)(arg0) + (0x32))), (*(s16 *)((s8 *)(arg0) + (0x2E))));
    (*(s16 *)((s8 *)(arg0) + (0x2B4))) = temp_v0;
    (*(s32 *)((s8 *)(arg0) + (0x30))) = (s32) (((s32) (gte_rcos(temp_v0) * 0x708) / 4096) - 0x6270);
    var_v0 = -(gte_rsin((*(s16 *)((s8 *)(arg0) + (0x2B4)))) * 0x708);
    if (var_v0 < 0) {
        var_v0 += 0xFFF;
    }
    (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) ((var_v0 >> 0xC) - 0x708);
    (*(s16 *)((s8 *)(arg0) + (0x1DA))) = 0xC00;
    (*(s16 *)((s8 *)(arg0) + (0x1DC))) = (s16) (0xC00 - (u16) (*(s16 *)((s8 *)(arg0) + (0x2B4))));
    gte_rot_matrix_yxz((unsigned char *)(arg0) + 0x1D8, (*(s32 *)((s8 *)(arg0) + (0x70))));
}

u32 roach_alloc_latch_slot(void) {
    extern s32 actor_rand_u8();
    extern u32 g_roach_latch_slot_mask;

    u32 i;
    u32 r;
    u32 mask;

    for (i = 0; i < 0x20U; i++) {
        r = (u32)(actor_rand_u8() & 0xFF) >> 3;
        mask = 1U << r;
        if (!(g_roach_latch_slot_mask & mask)) {
            g_roach_latch_slot_mask |= mask;
            return r;
        }
    }
    mask = 1;
    for (r = 0; r < 0x20U; r++) {
        if (!(g_roach_latch_slot_mask & mask)) {
            g_roach_latch_slot_mask |= r;
            return r;
        }
        mask <<= 1;
    }
}

void roach_spawn_hit_effect(RoachHitFxWork *arg0, s32 arg1) {
    switch (arg1) {
    case WPN_KNIFE:
        break;
    case WPN_HANDGUN_LEON:
    case WPN_HANDGUN_CLAIRE:
    case WPN_HANDGUN_CUSTOM:
    case WPN_MAGNUM:
    case WPN_MAGNUM_CUSTOM:
    case WPN_SHOTGUN:
    case WPN_SHOTGUN_CUSTOM:
        roach_spawn_esp(arg0, 0, 0x10, 0x1000);
        break;
    case WPN_GRENADE_ACID:
        roach_spawn_esp(arg0, 4, 9, 0x800);
        break;
    case WPN_COLT_SAA:
        roach_spawn_esp(arg0, 0, 0x10, 0x1000);
        break;
    case WPN_SPARK_SHOT:
        arg0->burn_fx_timer = 7;
        break;
    case WPN_SMG:
        roach_spawn_esp(arg0, 0, 0x10, 0x1000);
        break;
    case WPN_GATLING_GUN:
        roach_spawn_esp(arg0, 0, 0x10, 0x1000);
        break;
    case WPN_GRENADE_EXPL:
    case WPN_GRENADE_FLAME:
    case WPN_FLAMETHROWER:
    case WPN_ROCKET_LAUNCHER:
    case WPN_BERETTA:
        roach_spawn_esp(arg0, 5, 4, 0x1300);
        break;
    }
}

void roach_spawn_esp(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 actor_rand_u8();
    extern void esp_spawn_basic();

    s16 sp10[4];
    s32 temp_s3;

    temp_s3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    re2_memset(sp10, 0, 8);
    esp_spawn_basic((arg1 << 0x18) | (arg2 << 0x10) | arg3, (s32) (actor_rand_u8() << 0x18) >> 0x14, temp_s3 + 0x38, sp10);
}

void roach_update_part_flags(void *arg0, void *arg1) {
    extern RoachPartFlagGameState g_game_state;

    u16 rot;

    if (g_game_state.fx_env_flags & 8) {
        (*(s32 *)(arg1)) |= 0x4A;
    } else {
        (*(s32 *)(arg1)) = 0;
    }
    rot = (*(u16 *)((s8 *)(arg0) + (0x66)));
    (*(s16 *)((s8 *)(arg1) + (0x138))) = 0;
    (*(s16 *)((s8 *)(arg1) + (0x134))) = 0;
    (*(s16 *)((s8 *)(arg1) + (0x132))) = -0xA;
    (*(s16 *)((s8 *)(arg1) + (0x136))) = 0;
    (*(s16 *)((s8 *)(arg1) + (0x13C))) = 0;
    (*(s16 *)((s8 *)(arg1) + (0x130))) = (s16) (rot + 0x800);
}
