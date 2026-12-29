/* enemies/g_embryo/em_g_embryo_main.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define GEMBRYO_SYS_FLAG_PAUSED       0x20000000
#define GEMBRYO_BG_CHECK_FLAG         0x400
#define GEMBRYO_INIT_SPD_A            0x96
#define GEMBRYO_SLITHER_BASE_SPD      0x50
#define GEMBRYO_COL_EXTENT            0xC8
#define GEMBRYO_ATTACK_POWER          0x12C
#define GEMBRYO_BE_FLAG_AI            0x400000
#define GEMBRYO_BE_FLAG_COL           0x04000000
#define GEMBRYO_BE_FLAG_COL_CLEAR     0xFBFFFFFF
#define GEMBRYO_BE_FLAG_HOST_ATTACH   0x800
#define GEMBRYO_SPAWN_FLAG_INIT       0x2000
#define GEMBRYO_FLAG_HIDDEN           0x4000
#define GEMBRYO_SPAWN_TYPE_MASK       0xFFF
#define GEMBRYO_SHADOW_SIZE_PACKED    0x012C0190
#define GEMBRYO_ANIM_SPEED_NORMAL     0x100
#define GEMBRYO_ANIM_SPEED_FAST       0x200
#define GEMBRYO_HOST_SPAWN_Y_OFS      0x32
#define GEMBRYO_HOST_BODY_RADIUS      0x800
#define GEMBRYO_INVULN_LOCK_BIT       0x80
#define GEMBRYO_PART_COUNT            10

#define GEMBRYO_LEAP_AIM_TOLERANCE    0x80
#define GEMBRYO_LEAP_TRIGGER_DIST_U   0xBB8U
#define GEMBRYO_STOMP_DIST_U          0x190U
#define GEMBRYO_STOMP_RUMBLE_POWER    0x50
#define GEMBRYO_ESP_ANGLE_SCALE       16
#define GEMBRYO_ESP_STOMP_A           0x81FA0
#define GEMBRYO_ESP_STOMP_B           0x817D0
#define GEMBRYO_ESP_WRITHE            0x107D0
#define GEMBRYO_ESP_EMERGE            0x20FA0
#define GEMBRYO_ESP_DROP_A            0x10FA0
#define GEMBRYO_ESP_DROP_B            0x1388

#define GEMBRYO_RTN_LATCH             0x01040000
#define GEMBRYO_RTN_IDLE_TURN         0x01050000
#define GEMBRYO_RTN_WAIT              0x01070000
#define GEMBRYO_RTN_STOMP_DIE         0x03010100

#define GEMBRYO_ANIM_CMD_SLITHER      0xF00
#define GEMBRYO_ANIM_CMD_STOMP_BASE   0x09000000
#define GEMBRYO_ANIM_CMD_LEAP_UP      0x02000300
#define GEMBRYO_ANIM_CMD_LEAP_FALL    0x03000700
#define GEMBRYO_ANIM_CMD_BURST_WAIT   0x04000700
#define GEMBRYO_ANIM_CMD_BURST_EMERGE 0x06000700
#define GEMBRYO_ANIM_CMD_BURST_DROP   0x0E000700

#define GEMBRYO_PHASE_TIMER_MIN       0x14
#define GEMBRYO_SLITHER_DECEL         0xA
#define GEMBRYO_SLITHER_MIN_SPD       0x1E
#define GEMBRYO_SLITHER_HIGH_SPD      0x79
#define GEMBRYO_SLITHER_PULSE_MIN     0xA
#define GEMBRYO_SLITHER_PULSE_DECEL   0x14
#define GEMBRYO_SLITHER_TURN_TOL      0x10
#define GEMBRYO_SLITHER_JITTER_TURN   0x20
#define GEMBRYO_TURN_VEL_LO           0x40
#define GEMBRYO_TURN_VEL_LO_NEG_LIM   0x3F
#define GEMBRYO_TURN_VEL_MID          0x80
#define GEMBRYO_TURN_VEL_MID_POS      0x81
#define GEMBRYO_TURN_VEL_HI           0x100
#define GEMBRYO_TURN_VEL_HI_POS       0x101
#define GEMBRYO_TURN_ACCEL_FAST       0x10

#define GEMBRYO_LEAP_INIT_VY_MAG      0xB4
#define GEMBRYO_LEAP_BOOST_VX         0xC8
#define GEMBRYO_LEAP_MAX_VX           0x12C
#define GEMBRYO_LEAP_TURN_STEP        0x28
#define GEMBRYO_LEAP_GRAVITY_FACTOR   15
#define GEMBRYO_LEAP_LAND_DECEL       0x96
#define GEMBRYO_LEAP_LATCH_DIST_U     0x2BCU

#define GEMBRYO_HOST_WRITHE_OFS_Y     0x190
#define GEMBRYO_HOST_WRITHE_OFS_Z     0xC8
#define GEMBRYO_HOST_EMERGE_OFS       0x64
#define GEMBRYO_DROP_INIT_VY          0x64
#define GEMBRYO_DROP_INIT_VX          0x12C
#define GEMBRYO_FLEE_MIN_SPD          0x3C
#define GEMBRYO_FLEE_HIGH_SPD         0x97
#define GEMBRYO_FLEE_PULSE_PERIOD     10
#define GEMBRYO_FLEE_PULSE_DECEL      0x28

typedef struct {
    u8 pad00[4];
    u8 routine_0;
    u8 pad05[0x23];
    u8 col_origin_buf[0x3E];
    u16 cdir_y;
    u8 pad68[0x13C];
    s32 anim_kan_ptr;
    u8 pad1A8[0x70];
    s32 anim_seq_ptr;
    u8 pad21C[0x53];
    u8 invuln_timer;
    u8 pad270[0x44];
    u16 yaw_hist_0;
    u16 yaw_hist_1;
    u16 yaw_hist_2;
    u16 yaw_hist_3;
    u16 yaw_hist_4;
    u16 yaw_hist_5;
    u16 yaw_hist_6;
    u16 yaw_hist_7;
} GEmbryoActor;
typedef struct { u8 pad[0x19A60]; u32 game_status_flg; } GEmbryoUpdateGameState;
typedef struct {
    s16 x, y, z;
} Vec3s;
typedef struct {
    u32 be_flg;
    u8 pad04[0x34];
    u8 rot_mtx_raw[0x14];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    u8 pad58[0x120];
} GEmbryoBodyPart;
typedef struct {
    u8 pad0[0xE];
    u8 flags;
} GEmbryoShadowSlot;
typedef struct {
    u32 be_flg;
    union {
        u32 word;
        struct {
            u8 r0;
            s8 r1;
            s8 r2;
            u8 r3;
        } b;
    } routine;
    u8 enemy_id;
    u8 pad09[0x1F];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0xF8];
    s16 col_w;
    s16 col_h;
    s16 col_ofs_x;
    s16 col_ofs_z;
    s16 sca_ofs_y;
    s16 sca_w;
    s16 sca_d;
    s16 sca_h;
    u8 pad13C[0x6E];
    u16 spawn_flg;
    u8 pad1AC[0x34];
    s16 spd_x;
    u8 pad1E2[6];
    u32 anim_cmd;
    u8 pad1EC[6];
    s16 ai_variant;
    u8 pad1F4[0x14];
    F5_PTR_CELL(GEmbryoShadowSlot) shadow;
    u8 pad20C[6];
    s16 body_radius;
    u8 pad214[0x10];
    u32 model_ptr;
    u32 tex_ptr;
    u8 pad22C[8];
    F5_PTR_CELL(GEmbryoBodyPart) parts;
    u8 pad238[0x24];
    s8 floor_no;
    s8 room_flg;
    u8 pad25E[6];
    s16 ofs_x;
    u8 pad266[2];
    s16 ofs_y;
    u8 pad26A[2];
    s16 ofs_z;
    u8 pad26E[1];
    u8 invuln_timer;
    u8 pad270[0x14];
    s32 active_flg;
    u8 pad288[2];
    s16 attack_power;
    u8 pad28C[0x3C];
    s16 burst_state;
} GEmbryoInitActor;
typedef struct {
    u8 pad0[0x18298];
    F5_PTR_CELL(void) em_pl_latch_tbl[0x40];
    F5_PTR_CELL(void) em_pl_death_tbl[0x40];
    u8 pad18498[0x18A8];
    F5_PTR_CELL(GEmbryoInitActor) host_actor;
} GEmbryoInitGameState;
typedef struct { u8 pad[5]; u8 routine_1; } GEmbryoDispatchActor;
typedef struct {
    u8 pad[0x19AA8];
    s32 player_pos_x;
    s32 pad2;
    s32 player_pos_z;
} GEmbryoSlitherCheckState;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A7A];
        u16 player_status_flg;
        u8 pad1A7C[0x2C];
        s32 player_pos_x;
        s32 player_pos_y;
        s32 player_pos_z;
    } player_block;
} GEmbryoSlitherGameState;
typedef struct {
    u8 pad00[4];
    union {
        s32 word;
        struct {
            u8 main;
            u8 sub;
            u8 step;
            u8 flag;
        } state;
    } routine;
    u8 pad08[0xC];
    u8 rot_mtx_raw[0x14];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 cdir_y;
    u8 pad68[0x178];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    u8 pad1E6[2];
    s32 anim_cmd;
    u8 pad1EC[8];
    s16 phase_timer;
    s16 turn_vel;
    u8 pad1F8[0xE];
    s8 pulse_cnt;
    s8 pulse_half;
    u8 pad208[0x58];
    s16 dest_x;
    s16 dest_z;
    u8 pad264[0xA];
    s8 attack_flg;
    u8 pad26F[0x1D];
    u32 dist_to_player;
    u8 pad290[0x24];
    s16 yaw_hist_0;
} GEmbryoSlitherActor;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
    u8 pad1[0x19CEF - 0x19AB4];
    u8 player_invuln_timer;
} GEmbryoLeapGameState;
typedef struct {
    u8 pad00[4];
    union {
        s32 word;
        struct {
            u8 main;
            u8 sub;
            u8 step;
            u8 flag;
        } state;
    } routine;
    u8 pad08[0x24];
    s32 pos_y;
    u8 pad30[0x1B0];
    s16 spd_x;
    s16 spd_y;
    u8 pad1E4[4];
    s32 anim_cmd;
    u8 pad1EC[8];
    s16 phase_timer;
    s16 leap_apex_flg;
    u8 pad1F8[0x66];
    s16 ground_y;
    u8 pad260[0x2C];
    u32 dist_to_player;
} GEmbryoLeapActor;
typedef struct {
    u8 raw[8];
} GEmbryoBurstAnimTable;
typedef struct {
    u32 be_flg;
    u8 pad04[0x34];
    MATRIX world_mtx;
    u8 pad58[0x120];
} GEmbryoBurstPart;
typedef struct {
    u8 pad00[4];
    s8 routine_0;
    s8 routine_1;
    u8 routine_2;
    u8 pad07[0x21];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 cdir_y;
    u8 pad68[0x178];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    u8 pad1E6[2];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } anim_cmd;
    u8 pad1EC[8];
    s16 phase_timer;
    s16 root_ofs_y;
    u8 pad1F8[0xE];
    s8 pulse_cnt;
    s8 pulse_half;
    u8 pad208[0x2C];
    F5_PTR_CELL(GEmbryoBurstPart) parts;
    u8 pad238[0x26];
    s16 ground_y;
    u8 pad260[0x10];
    u16 burst_flag_or_x;
    s16 target_z;
    u8 pad274[0x40];
    s16 yaw_hist_0;
} GEmbryoBurstActor;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        s32 player_pos_x;
        u8 pad1AAC[4];
        s32 player_pos_z;
        u8 pad1AB4[0x28C];
        F5_PTR_CELL(GEmbryoBurstActor) host_actor;
    } player_block;
} GEmbryoBurstGameState;

typedef void (*GEmbryoMainStateFn)(GEmbryoActor *, s32, s32);
typedef s32 (*GEmbryoAiThinkFn)(GEmbryoDispatchActor *);
typedef s32 (*GEmbryoAiActionFn)(GEmbryoDispatchActor *, s32, s32);

extern s32 g_player_pos;
typedef void (*k_g_embryo_main_state_tbl_PcFn)(GEmbryoActor *, s32, s32);
extern F5_FPTR_CELL(k_g_embryo_main_state_tbl_PcFn) k_g_embryo_main_state_tbl[];
extern F5_FPTR_CELL(GEmbryoAiThinkFn) k_g_embryo_ai_think_tbl[];
extern F5_FPTR_CELL(GEmbryoAiActionFn) k_g_embryo_ai_action_tbl[];
extern GEmbryoBurstAnimTable k_g_embryo_burst_out_tbl;
extern u8 g_game_state[];

extern void actor_trigger_anim_sfx(GEmbryoActor *);
extern void col_update_actor_cylinders(GEmbryoActor *, void *);
extern void col_check_actor_bg(GEmbryoActor *, s32);
extern s32 blk_path_update_enemy_route(GEmbryoActor *, void *, u8, u8);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void g_embryo_pl_latched_dispatch(void *);
extern void g_embryo_pl_death_dispatch(void *);
extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void actor_extract_anim_root_delta(GEmbryoBurstActor *, void *, void *, s32);
extern u32 actor_rand_u8(void);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void actor_apply_local_vel_yz(void *, s32, s32);
extern s32 esp_spawn_basic(u32, s16, void *, void *);
void g_embryo_ai_dispatch(GEmbryoDispatchActor *actor, s32 anim_hdr, s32 anim_data);

void g_embryo_update(GEmbryoActor *actor) {
    s32 pad[2];
    u16 t3, t0, t1, t2, t4, t5, t6;
    blk_path_update_enemy_route(actor, &g_player_pos, 0, 0);
    if (!(((GEmbryoUpdateGameState *)g_game_state)->game_status_flg & GEMBRYO_SYS_FLAG_PAUSED)) {
        if (actor->invuln_timer & BIT_MASK_7) {
            actor->invuln_timer--;
        }
        { u32 i = actor->routine_0; F5_FPTR_LOAD((u32)(i << 2) + (u8 *)k_g_embryo_main_state_tbl, GEmbryoMainStateFn)(actor, actor->anim_kan_ptr, actor->anim_seq_ptr); }
        t0 = actor->yaw_hist_1;
        actor->yaw_hist_0 = t0;
        t1 = actor->yaw_hist_2;
        actor->yaw_hist_1 = t1;
        t2 = actor->yaw_hist_3;
        actor->yaw_hist_2 = t2;
        t3 = actor->yaw_hist_4;
        actor->yaw_hist_3 = t3;
        t4 = actor->yaw_hist_6;
        actor->yaw_hist_3 = t4;
        t5 = actor->yaw_hist_7;
        actor->yaw_hist_6 = t5;
        t6 = actor->cdir_y;
        actor->yaw_hist_7 = t6;
        actor_trigger_anim_sfx(actor);
        col_update_actor_cylinders(actor, actor->col_origin_buf);
        col_check_actor_bg(actor, GEMBRYO_BG_CHECK_FLAG);
        if ((F5_PTR_ADDR(actor) << 1) & 1U) {
            t3 = actor->yaw_hist_4;
            t0 = actor->yaw_hist_1;
            t1 = actor->yaw_hist_2;
            t2 = actor->yaw_hist_3;
            t4 = actor->yaw_hist_6;
            t5 = actor->yaw_hist_7;
            t6 = actor->cdir_y;
            actor->yaw_hist_5 = t3;
            actor->yaw_hist_0 = t3 + t0;
            actor->yaw_hist_1 = t3 + t0 + t1;
            actor->yaw_hist_2 = t3 + t0 + t1 + t2;
            actor->yaw_hist_3 = t3 + t0 + t1 + t2 + t4;
            actor->yaw_hist_6 = t3 + t0 + t1 + t2 + t4 + t5;
            actor->yaw_hist_7 = t3 + t0 + t1 + t2 + t4 + t5 + t6;
        }
    }
}

void g_embryo_init(GEmbryoInitActor *actor, s32 anim_hdr, s32 anim_data) {
    Vec3s spawn_ofs;
    s32 pad[10];
    GEmbryoBodyPart *part;
    s32 i;
    s32 r;
    s16 c200;

    actor->routine.word = RE2_RTN_MOVE_0;
    actor->ofs_z = 0;
    actor->ofs_y = 0;
    actor->ofs_x = 0;
    actor->invuln_timer = 0;
    actor->spd_x = GEMBRYO_INIT_SPD_A;
    r = actor_rand_u8() & 1;
    actor->ai_variant = r + 1;
    actor->spd_x = GEMBRYO_SLITHER_BASE_SPD;
    actor->sca_ofs_y = -GEMBRYO_COL_EXTENT;
    c200 = GEMBRYO_COL_EXTENT | ((F5_PTR_ADDR(actor) << 1) & 1U);
    actor->sca_w = c200;
    actor->active_flg = 1;
    actor->sca_h = c200 | (((u32)c200 << 1) & 1U);
    actor->sca_d = c200;
    actor->col_w = c200;
    actor->col_h = c200;
    actor->attack_power = GEMBRYO_ATTACK_POWER;
    actor->be_flg |= GEMBRYO_BE_FLAG_AI;
    actor->floor_no = 0;
    actor->room_flg = 0;
    actor->burst_state = 0;
    actor->col_ofs_x = 0;
    actor->col_ofs_z = 0;
    actor->spawn_flg |= GEMBRYO_SPAWN_FLAG_INIT;
    actor->be_flg |= BE_FLAG_VISIBLE;
    actor->anim_cmd = 0;
    actor->be_flg |= GEMBRYO_BE_FLAG_COL;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), GEMBRYO_ANIM_SPEED_NORMAL);
    shadow_alloc_slot(&actor->shadow, 0, GEMBRYO_SHADOW_SIZE_PACKED, 0, &F5_PTR_GET(actor->parts, GEmbryoBodyPart)->world_x);
    if ((actor->spawn_flg & GEMBRYO_SPAWN_TYPE_MASK) == 0) {
        actor->active_flg = 0;
        actor->be_flg &= GEMBRYO_BE_FLAG_COL_CLEAR;
        actor->spawn_flg |= GEMBRYO_FLAG_HIDDEN;
        F5_PTR_GET(actor->shadow, GEmbryoShadowSlot)->flags |= 8;
        part = F5_PTR_GET(actor->parts, GEmbryoBodyPart);
        for (i = GEMBRYO_PART_COUNT; i != 0; i--, part++) {
            part->be_flg |= GEMBRYO_FLAG_HIDDEN;
        }
    }
    if ((actor->spawn_flg & GEMBRYO_SPAWN_TYPE_MASK) == 1) {
        actor->routine.b.r1 = 3;
        actor->routine.b.r2 = 0;
        F5_PTR_GET(((GEmbryoInitGameState *)g_game_state)->host_actor, GEmbryoInitActor)->model_ptr = actor->model_ptr;
        F5_PTR_GET(((GEmbryoInitGameState *)g_game_state)->host_actor, GEmbryoInitActor)->tex_ptr = actor->tex_ptr;
        actor->be_flg &= GEMBRYO_BE_FLAG_COL_CLEAR;
        actor->active_flg = 0;
        actor->spawn_flg |= GEMBRYO_FLAG_HIDDEN;
        F5_PTR_GET(actor->shadow, GEmbryoShadowSlot)->flags |= 8;
        part = F5_PTR_GET(actor->parts, GEmbryoBodyPart);
        for (i = GEMBRYO_PART_COUNT; i != 0; i--, part++) {
            part->be_flg |= GEMBRYO_FLAG_HIDDEN;
        }
    }
    if ((actor->spawn_flg & GEMBRYO_SPAWN_TYPE_MASK) == 2) {
        actor->routine.b.r1 = 6;
        actor->be_flg &= GEMBRYO_BE_FLAG_COL_CLEAR;
        F5_PTR_GET(actor->parts, GEmbryoBodyPart)[4].be_flg |= GEMBRYO_FLAG_HIDDEN;
        F5_PTR_GET(actor->parts, GEmbryoBodyPart)[5].be_flg |= GEMBRYO_FLAG_HIDDEN;
        F5_PTR_GET(actor->parts, GEmbryoBodyPart)[6].be_flg |= GEMBRYO_FLAG_HIDDEN;
        F5_PTR_GET(actor->parts, GEmbryoBodyPart)[7].be_flg |= GEMBRYO_FLAG_HIDDEN;
        F5_PTR_GET(actor->parts, GEmbryoBodyPart)[8].be_flg |= GEMBRYO_FLAG_HIDDEN;
        F5_PTR_GET(actor->parts, GEmbryoBodyPart)[9].be_flg |= GEMBRYO_FLAG_HIDDEN;
        F5_PTR_GET(actor->parts, GEmbryoBodyPart)[1].be_flg |= GEMBRYO_FLAG_HIDDEN;
        part = &F5_PTR_GET(F5_PTR_GET(((GEmbryoInitGameState *)g_game_state)->host_actor, GEmbryoInitActor)->parts, GEmbryoBodyPart)[4];
        spawn_ofs.x = 0;
        spawn_ofs.y = GEMBRYO_HOST_SPAWN_Y_OFS;
        spawn_ofs.z = 0;
        gte_apply_matrix_sv_asm(part->rot_mtx_raw, &spawn_ofs, &spawn_ofs);
        actor->pos_x = spawn_ofs.x + part->world_x;
        actor->pos_y = spawn_ofs.y + part->world_y;
        actor->pos_z = spawn_ofs.z + part->world_z;
        actor->be_flg |= GEMBRYO_BE_FLAG_HOST_ATTACH;
        actor->body_radius = GEMBRYO_HOST_BODY_RADIUS;
        actor->invuln_timer = GEMBRYO_INVULN_LOCK_BIT;
    }
    if ((actor->spawn_flg & GEMBRYO_SPAWN_TYPE_MASK) == 3) {
        actor->routine.b.r1 = 1;
        r = actor_rand_u8() & 1;
        actor->ai_variant = r + 2;
    }
    F5_PTR_SET(((GEmbryoInitGameState *)g_game_state)->em_pl_latch_tbl[actor->enemy_id - EM_ID_ZOMBIE_COP], void, &g_embryo_pl_latched_dispatch);
    F5_PTR_SET(((GEmbryoInitGameState *)g_game_state)->em_pl_death_tbl[actor->enemy_id - EM_ID_ZOMBIE_COP], void, &g_embryo_pl_death_dispatch);
}

void g_embryo_ai_entry(void *actor, s32 anim_hdr, s32 anim_data) {
    g_embryo_ai_dispatch(actor, anim_hdr, anim_data);
}

void g_embryo_ai_dispatch(GEmbryoDispatchActor *actor, s32 anim_hdr, s32 anim_data) {
    F5_FPTR_GET(k_g_embryo_ai_think_tbl[actor->routine_1], GEmbryoAiThinkFn)(actor);
    F5_FPTR_GET(k_g_embryo_ai_action_tbl[actor->routine_1], GEmbryoAiActionFn)(actor, anim_hdr, anim_data);
}

void g_embryo_idle_check(void) {

}

void g_embryo_idle_update(void) {

}

void g_embryo_slither_check(GEmbryoSlitherActor *actor) {
    u32 dist = actor->dist_to_player;
    s16 r = actor_calc_turn_step_xz(actor, ((GEmbryoSlitherCheckState *)g_game_state)->player_pos_x, ((GEmbryoSlitherCheckState *)g_game_state)->player_pos_z, GEMBRYO_LEAP_AIM_TOLERANCE);
    if ((dist < GEMBRYO_LEAP_TRIGGER_DIST_U) && (r == 0)) {
        actor->routine.word = RE2_RTN_MOVE_2;
    }
}

enum GEmbryoSlitherStep {
    GEMBRYO_SLITHER_INIT = 0,
    GEMBRYO_SLITHER_MOVE = 1
};

enum GEmbryoLeapStep {
    GEMBRYO_LEAP_LAUNCH   = 0,
    GEMBRYO_LEAP_AIRBORNE = 1
};

enum GEmbryoBurstStep {
    GEMBRYO_BURST_INIT         = 0,
    GEMBRYO_BURST_WAIT_TRIGGER = 1,
    GEMBRYO_BURST_WRITHE_HOST  = 2,
    GEMBRYO_BURST_HIDE_BODY    = 3,
    GEMBRYO_BURST_EMERGE_INIT  = 5,
    GEMBRYO_BURST_EMERGE_ANIM  = 6,
    GEMBRYO_BURST_HOLD_HOST    = 7,
    GEMBRYO_BURST_DROP_INIT    = 8,
    GEMBRYO_BURST_DROP_FALL    = 9,
    GEMBRYO_BURST_FLEE_INIT    = 10,
    GEMBRYO_BURST_FLEE_SLITHER = 11
};

void g_embryo_slither_update(GEmbryoSlitherActor *actor, s32 anim_hdr, s32 anim_data) {
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;
    s16 dir;

    if (actor->dist_to_player < GEMBRYO_STOMP_DIST_U && (((GEmbryoSlitherGameState *)g_game_state)->player_block.player_status_flg & 6)) {
        actor->routine.word = GEMBRYO_RTN_STOMP_DIE;
        actor->attack_flg = 0;
        actor->spd_x = 0;
        esp_spawn_basic(GEMBRYO_ESP_STOMP_A, (actor_rand_u8() & BYTE_MASK) * GEMBRYO_ESP_ANGLE_SCALE, actor->rot_mtx_raw, NULL);
        esp_spawn_basic(GEMBRYO_ESP_STOMP_B, (actor_rand_u8() & BYTE_MASK) * GEMBRYO_ESP_ANGLE_SCALE, actor->rot_mtx_raw, NULL);
        esp_spawn_basic(GEMBRYO_ESP_STOMP_B, (actor_rand_u8() & BYTE_MASK) * GEMBRYO_ESP_ANGLE_SCALE, actor->rot_mtx_raw, NULL);
        actor->anim_cmd = ((actor_rand_u8() & 7) << 16) + GEMBRYO_ANIM_CMD_STOMP_BASE;
        actor->phase_timer = 0;
        pad_rumble_add_small(1, 0);
        pad_rumble_add_large(5, GEMBRYO_STOMP_RUMBLE_POWER, 0);
        return;
    }

    switch (actor->routine.state.step) {
    case GEMBRYO_SLITHER_INIT:
        actor->anim_cmd = GEMBRYO_ANIM_CMD_SLITHER;
        actor->routine.state.step = GEMBRYO_SLITHER_MOVE;
        actor->spd_y = 0;
        actor->spd_z = 0;
        actor->turn_vel = 0;
        actor->pulse_cnt = 0;
        actor->phase_timer = (actor_rand_u8() & BIT_MASK_5) + GEMBRYO_PHASE_TIMER_MIN;
    case GEMBRYO_SLITHER_MOVE:
        actor->spd_x -= GEMBRYO_SLITHER_DECEL;
        if (actor->spd_x < GEMBRYO_SLITHER_MIN_SPD) {
            actor->spd_x = GEMBRYO_SLITHER_MIN_SPD;
        }
        if (actor->spd_x >= GEMBRYO_SLITHER_HIGH_SPD) {
            actor->spd_x -= GEMBRYO_SLITHER_MIN_SPD;
        }
        if (--actor->pulse_cnt == -1) {
            actor->pulse_cnt = (actor_rand_u8() & BIT_MASK_4) + GEMBRYO_SLITHER_PULSE_MIN;
            actor->pulse_half = (u8)actor->pulse_cnt >> 1;
        }
        if (actor->pulse_cnt > actor->pulse_half) {
            actor->spd_x += actor->pulse_cnt * 3;
        } else {
            actor->spd_x -= GEMBRYO_SLITHER_PULSE_DECEL;
        }
        dir = actor_calc_turn_step_xz(actor, actor->dest_x, actor->dest_z, GEMBRYO_SLITHER_TURN_TOL);
        if (!(actor_rand_u8() & 3)) {
            actor_turn_toward_xz(actor, ((GEmbryoSlitherGameState *)g_game_state)->player_block.player_pos_x, ((GEmbryoSlitherGameState *)g_game_state)->player_block.player_pos_z, (s16)((actor_rand_u8() & 1) * -GEMBRYO_SLITHER_JITTER_TURN));
        }
        if (dir > 0) {
            actor->turn_vel += 4;
            if (actor->turn_vel < -GEMBRYO_TURN_VEL_LO) {
                actor->turn_vel += 8;
            }
            if (actor->turn_vel < -GEMBRYO_TURN_VEL_MID) {
                actor->turn_vel += GEMBRYO_TURN_ACCEL_FAST;
            }
            if (actor->turn_vel < -GEMBRYO_TURN_VEL_HI) {
                actor->turn_vel += GEMBRYO_TURN_ACCEL_FAST;
            }
        }
        if (dir < 0) {
            actor->turn_vel -= 4;
            if (actor->turn_vel >= -GEMBRYO_TURN_VEL_LO_NEG_LIM) {
                actor->turn_vel -= 8;
            }
            if (actor->turn_vel >= GEMBRYO_TURN_VEL_MID_POS) {
                actor->turn_vel -= GEMBRYO_TURN_ACCEL_FAST;
            }
            if (actor->turn_vel >= GEMBRYO_TURN_VEL_HI_POS) {
                actor->turn_vel -= GEMBRYO_TURN_ACCEL_FAST;
            }
        }
        actor->cdir_y += actor->turn_vel;
        sv1.vx = 0;
        sv1.vy = actor->yaw_hist_0;
        sv1.vz = 0;
        gte_rot_matrix_yxz(&sv1, &mat);
        sv1.vx = actor->spd_x;
        sv1.vy = 0;
        sv1.vz = 0;
        gte_apply_matrix_sv_asm(&mat, &sv1, &sv2);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), GEMBRYO_ANIM_SPEED_NORMAL);
        actor->pos_x += sv2.vx;
        actor->pos_z += sv2.vz;
        if (actor->phase_timer == 0 || --actor->phase_timer == 0) {
            if (actor_rand_u8() & 1) {
                actor->routine.word = GEMBRYO_RTN_IDLE_TURN;
                if (actor_rand_u8() & 1) {
                    actor->routine.word = GEMBRYO_RTN_WAIT;
                }
            }
            actor->phase_timer = (actor_rand_u8() & BIT_MASK_5) + GEMBRYO_PHASE_TIMER_MIN;
        }
        break;
    }
}

void g_embryo_leap_check(void) {

}

void g_embryo_leap_update(GEmbryoLeapActor *actor, s32 anim_hdr, s32 anim_data) {
    switch (actor->routine.state.step) {
    case GEMBRYO_LEAP_LAUNCH:
        actor->anim_cmd = GEMBRYO_ANIM_CMD_LEAP_UP;
        actor->routine.state.step = GEMBRYO_LEAP_AIRBORNE;
        actor->spd_y = -GEMBRYO_LEAP_INIT_VY_MAG;
        actor->spd_x += GEMBRYO_LEAP_BOOST_VX;
        if (actor->spd_x > GEMBRYO_LEAP_MAX_VX) {
            actor->spd_x = GEMBRYO_LEAP_MAX_VX;
        }
        actor->phase_timer = 0;
        actor->leap_apex_flg = 0;
    case GEMBRYO_LEAP_AIRBORNE:
        actor_turn_toward_xz(actor, ((GEmbryoLeapGameState *)g_game_state)->player_pos_x, ((GEmbryoLeapGameState *)g_game_state)->player_pos_z, GEMBRYO_LEAP_TURN_STEP);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), GEMBRYO_ANIM_SPEED_FAST);
        actor_apply_local_vel_yz(actor, 0, 0);
        actor->spd_y += actor->phase_timer * GEMBRYO_LEAP_GRAVITY_FACTOR;
        if (actor->spd_y > 0 && actor->leap_apex_flg == 0) {
            actor->leap_apex_flg = 1;
            actor->anim_cmd = GEMBRYO_ANIM_CMD_LEAP_FALL;
        }
        actor->phase_timer += 1;
        if (actor->ground_y < actor->pos_y) {
            actor->pos_y = actor->ground_y;
            actor->routine.word = RE2_RTN_MOVE_1;
            actor->spd_x -= GEMBRYO_LEAP_LAND_DECEL;
            if (actor_rand_u8() & 1) {
                actor->routine.word = GEMBRYO_RTN_WAIT;
            }
        }
        if (actor->dist_to_player < GEMBRYO_LEAP_LATCH_DIST_U && ((GEmbryoLeapGameState *)g_game_state)->player_invuln_timer == 0) {
            actor->routine.word = GEMBRYO_RTN_LATCH;
        }
        break;
    }
}

void g_embryo_burst_out_check(void) {

}

void g_embryo_burst_out_update(GEmbryoBurstActor *actor, s32 anim_hdr, s32 anim_data) {
    SVECTOR sv0;
    SVECTOR sv1;
    SVECTOR sv2;
    GEmbryoBurstAnimTable tbl;
    MATRIX mat;
    s32 i;
    GEmbryoBurstPart *p;

    tbl = k_g_embryo_burst_out_tbl;
    switch (actor->routine_2) {
    case GEMBRYO_BURST_INIT:
        actor->anim_cmd.w = GEMBRYO_ANIM_CMD_BURST_WAIT;
        actor->routine_2 = GEMBRYO_BURST_WAIT_TRIGGER;
        actor->phase_timer = 5;
    case GEMBRYO_BURST_WAIT_TRIGGER:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), GEMBRYO_ANIM_SPEED_FAST);
        if (actor->burst_flag_or_x & 1) {
            F5_PTR_GET(((GEmbryoBurstGameState *)g_game_state)->player_block.host_actor, GEmbryoBurstActor)->routine_0 = 8;
            F5_PTR_GET(((GEmbryoBurstGameState *)g_game_state)->player_block.host_actor, GEmbryoBurstActor)->routine_1 = 0;
            F5_PTR_GET(((GEmbryoBurstGameState *)g_game_state)->player_block.host_actor, GEmbryoBurstActor)->routine_2 = 0;
            actor->routine_2 = GEMBRYO_BURST_WRITHE_HOST;
            F5_PTR_GET(actor->parts, GEmbryoBurstPart)[5].be_flg &= ~GEMBRYO_FLAG_HIDDEN;
            F5_PTR_GET(actor->parts, GEmbryoBurstPart)[6].be_flg &= ~GEMBRYO_FLAG_HIDDEN;
            F5_PTR_GET(actor->parts, GEmbryoBurstPart)[7].be_flg &= ~GEMBRYO_FLAG_HIDDEN;
            F5_PTR_GET(actor->parts, GEmbryoBurstPart)[8].be_flg &= ~GEMBRYO_FLAG_HIDDEN;
            F5_PTR_GET(actor->parts, GEmbryoBurstPart)[9].be_flg &= ~GEMBRYO_FLAG_HIDDEN;
        }
        break;
    case GEMBRYO_BURST_WRITHE_HOST:
        if (--actor->phase_timer == -1) {
            u8 b = tbl.raw[actor_rand_u8() & 7];
            actor->anim_cmd.b.b2 = 7;
            actor->anim_cmd.b.b0 = b;
            actor->phase_timer = (actor_rand_u8() & 7) | 8;
            esp_spawn_basic(GEMBRYO_ESP_WRITHE, actor->cdir_y, &F5_PTR_GET(actor->parts, GEmbryoBurstPart)[4].world_mtx, NULL);
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), GEMBRYO_ANIM_SPEED_FAST);
        sv0.vx = 0;
        sv0.vy = -GEMBRYO_HOST_WRITHE_OFS_Y;
        sv0.vz = -GEMBRYO_HOST_WRITHE_OFS_Z;
        gte_apply_matrix_sv_asm(&F5_PTR_GET(F5_PTR_GET(((GEmbryoBurstGameState *)g_game_state)->player_block.host_actor, GEmbryoBurstActor)->parts, GEmbryoBurstPart)[0].world_mtx, &sv0, &sv0);
        actor->pos_x = sv0.vx + F5_PTR_GET(F5_PTR_GET(((GEmbryoBurstGameState *)g_game_state)->player_block.host_actor, GEmbryoBurstActor)->parts, GEmbryoBurstPart)[0].world_mtx.t[0];
        actor->pos_y = sv0.vy + F5_PTR_GET(F5_PTR_GET(((GEmbryoBurstGameState *)g_game_state)->player_block.host_actor, GEmbryoBurstActor)->parts, GEmbryoBurstPart)[0].world_mtx.t[1];
        actor->pos_z = sv0.vz + F5_PTR_GET(F5_PTR_GET(((GEmbryoBurstGameState *)g_game_state)->player_block.host_actor, GEmbryoBurstActor)->parts, GEmbryoBurstPart)[0].world_mtx.t[2];
        actor->cdir_y = F5_PTR_GET(((GEmbryoBurstGameState *)g_game_state)->player_block.host_actor, GEmbryoBurstActor)->cdir_y;
        break;
    case GEMBRYO_BURST_HIDE_BODY:
        F5_PTR_GET(actor->parts, GEmbryoBurstPart)[5].be_flg |= GEMBRYO_FLAG_HIDDEN;
        F5_PTR_GET(actor->parts, GEmbryoBurstPart)[6].be_flg |= GEMBRYO_FLAG_HIDDEN;
        F5_PTR_GET(actor->parts, GEmbryoBurstPart)[7].be_flg |= GEMBRYO_FLAG_HIDDEN;
        F5_PTR_GET(actor->parts, GEmbryoBurstPart)[8].be_flg |= GEMBRYO_FLAG_HIDDEN;
        F5_PTR_GET(actor->parts, GEmbryoBurstPart)[9].be_flg |= GEMBRYO_FLAG_HIDDEN;
        actor->routine_2 = 4;
        actor->anim_cmd.w = 0;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), GEMBRYO_ANIM_SPEED_FAST);
        break;
    case GEMBRYO_BURST_EMERGE_INIT:
        p = F5_PTR_GET(actor->parts, GEmbryoBurstPart);
        actor->routine_2 = GEMBRYO_BURST_EMERGE_ANIM;
        actor->anim_cmd.w = GEMBRYO_ANIM_CMD_BURST_EMERGE;
        actor->phase_timer = 0;
        actor->root_ofs_y = 0;
        for (i = GEMBRYO_PART_COUNT; i != 0; i--) {
            p->be_flg &= ~GEMBRYO_FLAG_HIDDEN;
            p++;
        }
        p = F5_PTR_GET(actor->parts, GEmbryoBurstPart); esp_spawn_basic(GEMBRYO_ESP_EMERGE, actor->cdir_y, &p->world_mtx, NULL);
    case GEMBRYO_BURST_EMERGE_ANIM:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), GEMBRYO_ANIM_SPEED_FAST) != 0) {
            actor->anim_cmd.w = GEMBRYO_ANIM_CMD_BURST_DROP;
            actor->routine_2 = GEMBRYO_BURST_DROP_INIT;
        }
        actor->phase_timer += actor->spd_x;
        actor->root_ofs_y += actor->spd_y;
        sv0.vx = actor->phase_timer + GEMBRYO_HOST_EMERGE_OFS;
        sv0.vy = actor->root_ofs_y;
        sv0.vz = -GEMBRYO_HOST_EMERGE_OFS;
        gte_apply_matrix_sv_asm(&F5_PTR_GET(F5_PTR_GET(((GEmbryoBurstGameState *)g_game_state)->player_block.host_actor, GEmbryoBurstActor)->parts, GEmbryoBurstPart)[0].world_mtx, &sv0, &sv0);
        actor->pos_x = sv0.vx + F5_PTR_GET(F5_PTR_GET(((GEmbryoBurstGameState *)g_game_state)->player_block.host_actor, GEmbryoBurstActor)->parts, GEmbryoBurstPart)[0].world_mtx.t[0];
        actor->pos_y = sv0.vy + F5_PTR_GET(F5_PTR_GET(((GEmbryoBurstGameState *)g_game_state)->player_block.host_actor, GEmbryoBurstActor)->parts, GEmbryoBurstPart)[0].world_mtx.t[1];
        actor->pos_z = sv0.vz + F5_PTR_GET(F5_PTR_GET(((GEmbryoBurstGameState *)g_game_state)->player_block.host_actor, GEmbryoBurstActor)->parts, GEmbryoBurstPart)[0].world_mtx.t[2];
        actor->cdir_y = F5_PTR_GET(((GEmbryoBurstGameState *)g_game_state)->player_block.host_actor, GEmbryoBurstActor)->cdir_y;
        break;
    case GEMBRYO_BURST_HOLD_HOST:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), GEMBRYO_ANIM_SPEED_FAST);
        sv0.vx = actor->phase_timer + GEMBRYO_HOST_EMERGE_OFS;
        sv0.vy = actor->root_ofs_y;
        sv0.vz = -GEMBRYO_HOST_EMERGE_OFS;
        gte_apply_matrix_sv_asm(&F5_PTR_GET(F5_PTR_GET(((GEmbryoBurstGameState *)g_game_state)->player_block.host_actor, GEmbryoBurstActor)->parts, GEmbryoBurstPart)[0].world_mtx, &sv0, &sv0);
        actor->pos_x = sv0.vx + F5_PTR_GET(F5_PTR_GET(((GEmbryoBurstGameState *)g_game_state)->player_block.host_actor, GEmbryoBurstActor)->parts, GEmbryoBurstPart)[0].world_mtx.t[0];
        actor->pos_y = sv0.vy + F5_PTR_GET(F5_PTR_GET(((GEmbryoBurstGameState *)g_game_state)->player_block.host_actor, GEmbryoBurstActor)->parts, GEmbryoBurstPart)[0].world_mtx.t[1];
        actor->pos_z = sv0.vz + F5_PTR_GET(F5_PTR_GET(((GEmbryoBurstGameState *)g_game_state)->player_block.host_actor, GEmbryoBurstActor)->parts, GEmbryoBurstPart)[0].world_mtx.t[2];
        actor->cdir_y = F5_PTR_GET(((GEmbryoBurstGameState *)g_game_state)->player_block.host_actor, GEmbryoBurstActor)->cdir_y;
        break;
    case GEMBRYO_BURST_DROP_INIT:
        actor->spd_y = GEMBRYO_DROP_INIT_VY;
        actor->spd_x = GEMBRYO_DROP_INIT_VX;
        actor->spd_z = 0;
        actor->phase_timer = 0;
        actor->routine_2 = GEMBRYO_BURST_DROP_FALL;
        actor->anim_cmd.w = GEMBRYO_ANIM_CMD_LEAP_FALL;
        p = F5_PTR_GET(actor->parts, GEmbryoBurstPart);
        esp_spawn_basic(GEMBRYO_ESP_DROP_A, actor->cdir_y, &p->world_mtx, NULL);
        esp_spawn_basic(GEMBRYO_ESP_DROP_B, actor->cdir_y, &p->world_mtx, NULL);
    case GEMBRYO_BURST_DROP_FALL:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), GEMBRYO_ANIM_SPEED_FAST);
        actor_apply_local_vel_yz(actor, 0, 0);
        actor->spd_y += actor->phase_timer * GEMBRYO_LEAP_GRAVITY_FACTOR;
        actor->phase_timer++;
        if (actor->ground_y < actor->pos_y) {
            actor->pos_y = actor->ground_y;
            actor->routine_2 = GEMBRYO_BURST_FLEE_INIT;
        }
        break;
    case GEMBRYO_BURST_FLEE_INIT:
        actor->anim_cmd.w = GEMBRYO_ANIM_CMD_SLITHER;
        actor->routine_2 = GEMBRYO_BURST_FLEE_SLITHER;
        actor->spd_x = GEMBRYO_SLITHER_BASE_SPD;
        actor->spd_y = 0;
        actor->spd_z = 0;
        actor->root_ofs_y = 0;
        actor->pulse_cnt = 0;
        actor->phase_timer = (actor_rand_u8() & BIT_MASK_5) + GEMBRYO_PHASE_TIMER_MIN;
    case GEMBRYO_BURST_FLEE_SLITHER:
        actor_turn_toward_xz(actor, (s16)actor->burst_flag_or_x, actor->target_z, GEMBRYO_SLITHER_TURN_TOL);
        if (actor->spd_x < GEMBRYO_FLEE_MIN_SPD) {
            actor->spd_x = GEMBRYO_FLEE_MIN_SPD;
        }
        if (actor->spd_x >= GEMBRYO_FLEE_HIGH_SPD) {
            actor->spd_x -= GEMBRYO_SLITHER_MIN_SPD;
        }
        if (--actor->pulse_cnt == -1) {
            actor->pulse_cnt = GEMBRYO_FLEE_PULSE_PERIOD;
            actor->pulse_half = 5;
        }
        if (actor->pulse_cnt > actor->pulse_half) {
            actor->spd_x += actor->pulse_cnt * 4;
        } else {
            actor->spd_x -= GEMBRYO_FLEE_PULSE_DECEL;
        }
        actor_calc_turn_step_xz(actor, ((GEmbryoBurstGameState *)g_game_state)->player_block.player_pos_x, ((GEmbryoBurstGameState *)g_game_state)->player_block.player_pos_z, GEMBRYO_SLITHER_TURN_TOL);
        sv1.vx = 0;
        sv1.vy = actor->yaw_hist_0;
        sv1.vz = 0;
        gte_rot_matrix_yxz(&sv1, &mat);
        sv1.vx = actor->spd_x;
        sv1.vy = 0;
        sv1.vz = 0;
        gte_apply_matrix_sv_asm(&mat, &sv1, &sv2);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), GEMBRYO_ANIM_SPEED_NORMAL);
        actor->pos_x += sv2.vx;
        actor->pos_z += sv2.vz;
        break;
    }
}

void g_embryo_latch_check(void) {

}
