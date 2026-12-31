/* enemies/em_roach.c (27 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"
#include "re2_enums.h"
#include "common.h"

#define ROACH_GAME_FLAG_SWARM_KILL     0x04000000
#define ROACH_SCENARIO_FLAG_PAUSED     0x20000000
#define ROACH_RUMBLE_POWER_INIT        0xBE
#define ROACH_RUMBLE_DECAY_LIMIT_U     160U
#define ROACH_RTN_LATCH_CLING          RE2_BE4(0x01030100)
#define ROACH_RTN_MOVE_LATCH           RE2_BE4(0x01030000)
#define ROACH_RTN_MOVE_DETACH          RE2_BE4(0x01040000)
#define ROACH_PIPE_X_MAX_EXCL          (-0x1C83)
#define ROACH_PIPE_X_MAX               (-0x1C84)
#define ROACH_PIPE_X_MIN               (-0x6978)
#define ROACH_PIPE_CENTER_Z            (-0x6270)
#define ROACH_PIPE_RADIUS              1800
#define ROACH_PIPE_FLOOR_MIN_Y         (-0x1C1F)
#define ROACH_PIPE_ARC_NUM             0x64000
#define ROACH_PIPE_ARC_DENOM           1130400
#define ROACH_STOMP_DIST_MAX_U         550U
#define ROACH_STOMP_Y_MARGIN           32
#define ROACH_BE_FLAG_STOMPED          0x0A
#define ROACH_BE_FLAG_FLYING           0x2000
#define ROACH_BE_FLAG_INIT_A           0x00800000
#define ROACH_BE_FLAG_USE_LOCAL_MTX    0x02000000
#define ROACH_BE_FLAG_LATCHED          0x03000000
#define ROACH_BE_FLAG_ACTIVE_MASK      0x1C000002
#define ROACH_BE_FLAG_CLEAR_ATTACH     0xFEFFFFFF
#define ROACH_AI_FLAG_CLEAR_FLYING     0xFFFE
#define ROACH_ACTOR_POS_OFFSET         0x28
#define ROACH_INIT_HP                  10
#define ROACH_STATUS_INIT_FLAG         0x2000
#define ROACH_ANIM_INIT_STATE          RE2_BE4(0x01000000)
#define ROACH_ANIM_STEP_INIT           0x0100
#define ROACH_ANIM_STEP_SHAKE          0x0400
#define ROACH_COL_CEIL_HEIGHT          100
#define ROACH_SIGHT_RANGE              800
#define ROACH_CRAWL_SPEED_MAX          140
#define ROACH_CRAWL_ACCEL              20
#define ROACH_CRAWL_TURN_STEP          0x20
#define ROACH_FLY_SFX_INTERVAL         16
#define ROACH_FLY_HOMING_LIMIT         90
#define ROACH_FLY_TURN_SPEED           0x40
#define ROACH_FLY_VEL_Y_MAX            100
#define ROACH_FLY_SPEED_MAX            200
#define ROACH_PL_PART_STRIDE           0x178
#define ROACH_PL_PART_MTX_OFS          0x38
#define ROACH_LATCH_HIT_RADIUS         200
#define ROACH_SWARM_KILL_DRAIN_TICKS_U 226U
#define ROACH_PL_GRAB_DEAD             0x80
#define ROACH_RUMBLE_LATCH_DUR         12
#define ROACH_RUMBLE_LATCH_START       140
#define ROACH_RUMBLE_LATCH_END         50
#define ROACH_LATCH_TIMER_BASE         90
#define ROACH_DETACH_VEL_X             50
#define ROACH_DETACH_VEL_Y             20
#define ROACH_FALL_ROT_STEP            0x10
#define ROACH_FALL_ROT_THRESH          17
#define ROACH_FLOOR_QUERY_RANGE        0x0400
#define ROACH_DIE_FALL_INIT_VEL_Y      50
#define ROACH_DIE_SLIDE_VEL_Y          20
#define ROACH_ESP_BURN_SCALE           0x0C00
#define ROACH_ESP_STOMP_SPLAT          0x00100C00
#define ROACH_PLAYER_ID_SHERRY         15
#define ROACH_SFX_PL_SHAKE             0x04000001
#define ROACH_PL_ANIM_SHAKE_LOOP       RE2_BE4(0x01000000)
#define ROACH_SHERRY_ANIM_SHAKE        RE2_BE4(0x0F000000)
#define ROACH_LATCH_SLOT_COUNT_U       32U
#define ROACH_ESP_HIT_BLOOD_SEQ        16
#define ROACH_ESP_HIT_BLOOD_SCALE      0x1000
#define ROACH_ESP_HIT_ACID_SCALE       0x0800
#define ROACH_ESP_HIT_FIRE_SCALE       0x1300
#define ROACH_PART_GORE_FLAG_MASK      0x4A
#define ROACH_RAND_YAW_STEP            16
#define ROACH_PART_GORE_ROT_VEL_Y      10

typedef union {
    s32 l;
    u32 ul;
    struct {
        RE2_BE_PAIR(s16 hi, s16 lo);
    } s;
    struct {
        RE2_BE_PAIR(u16 hi, u16 lo);
    } u;
} RoachSplit32;
typedef struct {
    u32 mask;
} RoachLatchMask;
typedef struct {
    s32 w[8];
} Chunk32;
typedef void (*RoachPlGrabCbFn)(void *, s32, s32, s32);
typedef struct {
    s16 pipe_angle;
    s16 pipe_ang_step;
    s16 target_yaw;
    Re2I16 ai_flags;
    s16 latch_pos_x;
    s16 latch_pos_y;
    s16 latch_pos_z;
    u8 latch_slot;
    u8 stomp_flag;
    u8 burn_fx_timer;
} RoachPipeState;
typedef struct {
    u16 part_idx;
    s16 ofs_x;
    s16 ofs_y;
    s16 ofs_z;
    union {
        struct {
            u16 x;
            u16 y;
            u16 z;
        } u;
        s16 arr[3];
    } rot;
} RoachLatchEntry;
typedef struct RoachActor {
    u32 be_flg; /* 0x0 */
    Re2RoutineState routine; /* 0x4 */
    u8 pad_8[0x20];
    RoachSplit32 pos_x; /* 0x28 */
    RoachSplit32 pos_y; /* 0x2c */
    RoachSplit32 pos_z; /* 0x30 */
    u8 pad_34[0x4];
    s16 pipe_limit_z; /* 0x38 */
    u8 pad_3a[0x2a];
    Re2I16 rot_x; /* 0x64 */
    Re2I16 rot_y; /* 0x66 */
    Re2I16 rot_z; /* 0x68 */
    u8 pad_6a[0x6];
    RE2_PTR_CELL(void) rot_mtx_ptr; /* 0x70 */
    u8 pad_74[0xb8];
    s16 col_ofs_x; /* 0x12c */
    s16 col_ofs_y; /* 0x12e */
    s16 col_ofs_z; /* 0x130 */
    s16 col_rad_x; /* 0x132 */
    s16 col_rad_y; /* 0x134 */
    s16 col_rad_z; /* 0x136 */
    s16 col_floor; /* 0x138 */
    s16 col_ceil; /* 0x13a */
    u8 pad_13c[0x68];
    s32 anim_data_ptr; /* 0x1a4 */
    u8 pad_1a8[0x2];
    u16 status_flags; /* 0x1aa */
    u8 pad_1ac[0xc];
    Chunk32 local_mtx; /* 0x1b8 */
    s16 local_rot_x; /* 0x1d8 */
    s16 local_rot_y; /* 0x1da */
    s16 local_rot_z; /* 0x1dc */
    u8 pad_1de[0x2];
    s16 vel_x; /* 0x1e0 */
    s16 vel_y; /* 0x1e2 */
    s16 vel_z; /* 0x1e4 */
    u8 pad_1e6[0x2];
    Re2RoutineState anim_state; /* 0x1e8 */
    u8 pad_1ec[0x6];
    s16 hp; /* 0x1f2 */
    Re2I16 state_timer; /* 0x1f4 */
    u16 accel_step; /* 0x1f6 */
    u8 pad_1f8[0xe];
    s8 sfx_timer; /* 0x206 */
    u8 pad_207[0x1];
    u8 shadow_work[0x10]; /* 0x208 */
    s32 bone_data_ptr; /* 0x218 */
    u8 pad_21c[0x8];
    s32 grab_ofs_x; /* 0x224 */
    s32 grab_ofs_z; /* 0x228 */
    u8 pad_22c[0x8];
    RE2_PTR_CELL(Re2PartsWork) parts; /* 0x234 */
    u8 pad_238[0x25];
    s8 floor_id; /* 0x25d */
    u8 pad_25e[0x6];
    s16 ai_var_0; /* 0x264 */
    u8 pad_266[0x2];
    s16 ai_var_1; /* 0x268 */
    u8 pad_26a[0x2];
    s16 ai_var_2; /* 0x26c */
    u8 pad_26e[0x1];
    u8 hit_cooldown; /* 0x26f */
    u8 pad_270[0x14];
    s32 scale_param; /* 0x284 */
    u8 pad_288[0x2];
    s16 sight_range; /* 0x28a */
    u32 player_dist; /* 0x28c */
    u8 pad_290[0x24];
    RoachPipeState pipe_state; /* 0x2b4 */
} RoachActor;

extern s32 g_roach_rumble_power_tbl[];
typedef void (*k_roach_main_state_tbl_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_roach_main_state_tbl_PcFn) k_roach_main_state_tbl[];
extern s32 g_roach_swarm_kill_flag;
extern u32 g_roach_rumble_decay_timer;
typedef void (*k_roach_move_think_tbl_PcFn)(void *);
extern RE2_FPTR_CELL(k_roach_move_think_tbl_PcFn) k_roach_move_think_tbl[];
typedef void (*k_roach_move_exec_tbl_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_roach_move_exec_tbl_PcFn) k_roach_move_exec_tbl[];
extern s32 g_player_state_word;
extern u16 g_player_routine_sub;
extern s32 g_pad_stick_dir_pressed;
extern const Re2SVec k_roach_detach_fall_vel;
typedef s32 (*RoachDeathStateFn)(void *, s32, s32);
extern RE2_FPTR_CELL(RoachDeathStateFn) k_roach_death_tbl[];
typedef void (*k_roach_pl_grab_tbl_PcFn)(void *, s32, s32, s32);
extern RE2_FPTR_CELL(k_roach_pl_grab_tbl_PcFn) k_roach_pl_grab_tbl[];

extern void actor_trigger_anim_sfx(void *);
extern void col_update_actor_cylinders(void *, void *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s16 actor_calc_turn_step_yaw(RoachActor *, s16, s32);
extern void actor_turn_toward_xz(RoachActor *, s32, s32, s32);
extern s32 gte_sqrt_u32(s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void sndmgr_queue_sfx_3d(s32, s32 *);
extern void re2_memset(void *, s32, s32);
void roach_player_grab_update(void *player, s32 skel_data, s32 anim_data, s32 key_held);
void roach_snap_to_pipe(RoachActor *roach);
u32 roach_alloc_latch_slot(void);
void roach_spawn_hit_effect(void *actor, s32 weapon_id);
void roach_spawn_esp(void *actor, s32 bank_id, s32 seq_id, s32 spawn_param);

extern u8 g_game_state[];
extern u8 k_roach_latch_point_tbl[];
extern u32 g_roach_latch_slot_mask;
extern u32 g_roach_latched_count[1];
extern u32 g_roach_swarm_drain_timer;
extern s32 g_sca_query_ceil_y;
extern Chunk32 k_gte_identity_mtx;
extern void actor_apply_local_vel_xz(void *, s32);
extern s16 actor_atan2_xz(s16, s16, s16, s16);
extern s32 actor_rand_u8(void);
extern void camutil_rotate_vec_y(s16, void *, void *);
extern void em_util_reset_local_rot_mtx(void *);
extern s32 em_util_step_anim_primary(void *, s32, s32, s32);
extern s32 esp_spawn_basic(s32, s32, void *, void *);
extern void gte_comp_matrix_asm(void *, Re2Matrix *, Re2Matrix *);
extern s32 gte_rcos(s16);
extern void gte_rot_matrix_yxz(void *, void *);
extern s32 gte_rsin(s16);
extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, s32);
extern void sndmgr_queue_actor_sfx(s32, void *);

void roach_update(RoachActor *roach) {
    RoachLatchEntry *ent = &((RoachLatchEntry *)k_roach_latch_point_tbl)[roach->pipe_state.latch_slot];

    if (roach == RE2_PTR_GET(((Re2GameState *)g_game_state)->boss_actor, void)) {
        if (g_roach_latched_count[0] != 0) {
            if (((Re2GameState *)g_game_state)->pl_hp > 0 && !(((Re2GameState *)g_game_state)->sys_flags & ROACH_GAME_FLAG_SWARM_KILL)) {
                pad_rumble_add_large(1, g_roach_rumble_power_tbl[g_roach_latched_count[0]], 0);
                g_roach_rumble_power_tbl[32] = ROACH_RUMBLE_POWER_INIT;
            } else {
                pad_rumble_add_large(1, g_roach_rumble_power_tbl[32], 0);
                if (((Re2GameState *)g_game_state)->frame_toggle != 0 && g_roach_rumble_power_tbl[31] != 0) {
                    g_roach_rumble_power_tbl[32]--;
                }
                g_roach_rumble_decay_timer++;
            }
        }
    }
    if ((roach->routine.word & RE2_BE4(~BYTE_MASK)) == ROACH_RTN_LATCH_CLING) {
        roach->pos_x.l = ent->ofs_x;
        roach->pos_y.l = ent->ofs_y;
        roach->pos_z.l = ent->ofs_z;
    }
    if (!(((Re2GameState *)g_game_state)->scenario_flags & ROACH_SCENARIO_FLAG_PAUSED)) {
        if (roach->hit_cooldown & BIT_MASK_7) {
            roach->hit_cooldown--;
        }
        RE2_FPTR_GET(k_roach_main_state_tbl[((Re2Actor *)roach)->routine.bytes.routine_0], k_roach_main_state_tbl_PcFn)(roach, roach->anim_data_ptr, roach->bone_data_ptr);
        actor_trigger_anim_sfx(roach);
        if (roach->pipe_state.ai_flags.u & 8) {
            if (roach->pos_x.l >= ROACH_PIPE_X_MAX_EXCL) {
                roach->pos_x.l = ROACH_PIPE_X_MAX;
            }
            if (roach->pos_x.l < ROACH_PIPE_X_MIN) {
                roach->pos_x.l = ROACH_PIPE_X_MIN;
            }
            if (roach->player_dist < ROACH_STOMP_DIST_MAX_U && (((Re2GameState *)g_game_state)->player_pos_y.w - ROACH_STOMP_Y_MARGIN) < roach->pos_y.l && roach->pipe_state.stomp_flag == 0) {
                if ((u32)(((Re2GameState *)g_game_state)->pl_r_no_1 - 1) < 4U) {
                    roach->pipe_state.stomp_flag = 1;
                    roach->hp = -1;
                    roach->pipe_state.ai_flags.u |= 4;
                    roach->be_flg |= ROACH_BE_FLAG_STOMPED;
                    if (g_roach_rumble_decay_timer < ROACH_RUMBLE_DECAY_LIMIT_U) {
                        pad_rumble_add_small(2, 0);
                    }
                    roach->routine.word = RE2_RTN_DEAD_0;
                }
            }
        }
        if (g_roach_latched_count[0] < 3U) {
            g_roach_swarm_drain_timer = 0;
        }
        if (g_roach_swarm_kill_flag != 0 && !(roach->pipe_state.ai_flags.u & 1)) {
            roach->routine.word = RE2_RTN_MOVE_2;
        }
        if (roach->pipe_state.burn_fx_timer != 0) {
            if (roach->pipe_state.burn_fx_timer == 1) {
                roach_spawn_esp(roach, 6, 0, ROACH_ESP_BURN_SCALE);
            }
            roach->pipe_state.burn_fx_timer--;
        }
        col_update_actor_cylinders(roach, RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, u8) + ROACH_ACTOR_POS_OFFSET);
    }
}

void roach_init(RoachActor *roach, s32 skel_data, s32 anim_data) {
    Re2PartsWork *parts = RE2_PTR_GET(roach->parts, Re2PartsWork);
    RoachPipeState *sub;
    u16 status;

    RE2_FPTR_SET(((Re2GameState *)g_game_state)->pl_grab_cb, RoachPlGrabCbFn, roach_player_grab_update);
    status = roach->status_flags;
    roach->routine.s_word = RE2_RTN_MOVE_0;
    roach->hp = ROACH_INIT_HP;
    roach->floor_id = 0;
    ((RoachLatchMask *)&g_roach_latch_slot_mask)->mask = 0;
    g_roach_latched_count[0] = 0;
    g_roach_swarm_drain_timer = 0;
    g_roach_swarm_kill_flag = 0;
    roach->ai_var_2 = 0;
    roach->ai_var_1 = 0;
    roach->ai_var_0 = 0;
    roach->pipe_state.pipe_angle = 0;
    roach->pipe_state.pipe_ang_step = 0;
    roach->pipe_state.target_yaw = 0;
    roach->pipe_state.ai_flags.s = 0;
    roach->pipe_state.latch_slot = 0;
    roach->status_flags = status | ROACH_STATUS_INIT_FLAG;
    roach->be_flg |= ROACH_BE_FLAG_INIT_A;
    sub = &roach->pipe_state;
    sub->latch_pos_z = 0;
    sub->latch_pos_y = 0;
    roach->pipe_state.latch_pos_x = 0;
    roach->pipe_state.stomp_flag = 0;
    roach->pipe_state.burn_fx_timer = 0;
    roach->anim_state.s_word = ROACH_ANIM_INIT_STATE;
    skelanim_step_euler_keyframe(roach, RE2_PTR(void, skel_data), RE2_PTR(void, anim_data), ROACH_ANIM_STEP_INIT);
    parts[2].flags = 0;
    parts[3].flags = 0;
    roach->local_rot_y = ANGLE_270;
    roach->local_rot_x = 0;
    roach->local_rot_z = 0;
    roach->be_flg |= ROACH_BE_FLAG_USE_LOCAL_MTX;
    roach->local_mtx = k_gte_identity_mtx;
    roach->scale_param = 1;
    roach->col_ceil = ROACH_COL_CEIL_HEIGHT;
    roach->col_ofs_z = 0;
    roach->col_rad_y = 0;
    roach->col_rad_x = 0;
    roach->col_ofs_x = 1;
    roach->col_rad_z = 1;
    roach->col_ofs_y = 1;
    roach->col_floor = 1;
    roach->sight_range = ROACH_SIGHT_RANGE;
    em_util_reset_local_rot_mtx(roach);
    roach->rot_y.s = (actor_rand_u8() & BYTE_MASK) * ROACH_RAND_YAW_STEP;
    roach->rot_z.s = 0;
    roach_snap_to_pipe(roach);
    roach->be_flg |= ROACH_BE_FLAG_ACTIVE_MASK;
    shadow_alloc_slot(roach->shadow_work, 0, 0, 0, &roach->pos_x.l);
}

void roach_move(Re2Actor *roach, s32 skel_data, s32 anim_data) {
    RE2_FPTR_GET(k_roach_move_think_tbl[roach->routine.bytes.routine_1], k_roach_move_think_tbl_PcFn)(roach);
    RE2_FPTR_GET(k_roach_move_exec_tbl[roach->routine.bytes.routine_1], k_roach_move_exec_tbl_PcFn)(roach, skel_data, anim_data);
}

void roach_idle_think(void) {

}

enum RoachIdleStep {
    ROACH_IDLE_ANIM_A = 0,
    ROACH_IDLE_ANIM_B = 1
};

void roach_idle_exec(RoachActor *roach) {
    roach->pipe_state.ai_flags.u |= 8;
    switch (roach->routine.bytes.routine_2) {
    case ROACH_IDLE_ANIM_A:
        if (em_util_step_anim_primary(roach, 1, 0, 0) != 0) {
            if (!(actor_rand_u8() & 2)) {
                roach->routine.s_word = RE2_RTN_MOVE_1;
            } else {
                roach->routine.bytes.routine_2 += 1;
            }
        }
        break;
    case ROACH_IDLE_ANIM_B:
        roach->routine.bytes.routine_2 -= em_util_step_anim_primary(roach, 0, 0, 0);
        if (roach->routine.bytes.routine_2 != 0) {
            if (!(actor_rand_u8() & 2)) {
                roach->routine.s_word = RE2_RTN_MOVE_1;
            } else {
                roach->routine.bytes.routine_2 -= 1;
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

void roach_crawl_exec(RoachActor *roach) {
    Re2SVec step_vec;
    s16 d;

    roach->pipe_state.ai_flags.u |= 8;
    switch (roach->routine.bytes.routine_2) {
    case ROACH_CRAWL_INIT_PIPE_ANGLE:
        roach->pipe_state.pipe_angle = actor_atan2_xz(ROACH_PIPE_CENTER_Z, -ROACH_PIPE_RADIUS, roach->pos_z.s.lo, roach->pos_y.s.lo);
        roach->vel_x = 0;
        roach->routine.bytes.routine_2++;
    case ROACH_CRAWL_PICK_HEADING:
        if (!(actor_rand_u8() & 3)) {
            if (roach->pos_y.l < -ROACH_PIPE_RADIUS && !(actor_rand_u8() & 3)) {
                roach->routine.word = RE2_RTN_MOVE_2;
            } else {
                roach->routine.word = RE2_RTN_MOVE_0;
            }
            return;
        }
        if ((actor_rand_u8() & 3) == 2) {
            sndmgr_queue_actor_sfx(0, roach);
        }
        roach->pipe_state.target_yaw = (s16)(roach->rot_y.s - ANGLE_90) + (actor_rand_u8() & BYTE_MASK) * 8;
        roach->routine.bytes.routine_2++;
    case ROACH_CRAWL_ADVANCE:
        if (roach->vel_x < ROACH_CRAWL_SPEED_MAX) {
            roach->vel_x += ROACH_CRAWL_ACCEL;
        }
        step_vec.vz = roach->vel_x;
        step_vec.vx = 0;
        step_vec.vy = 0;
        d = actor_calc_turn_step_yaw(roach, roach->pipe_state.target_yaw, ROACH_CRAWL_TURN_STEP);
        if (d == 0) {
            roach->routine.bytes.routine_2 = 1;
        }
        roach->rot_y.s += d;
        camutil_rotate_vec_y(roach->rot_y.s, &step_vec, &step_vec);
        roach->pipe_state.pipe_ang_step = (step_vec.vz * ROACH_PIPE_ARC_NUM) / ROACH_PIPE_ARC_DENOM;
        roach->pipe_state.pipe_angle = (roach->pipe_state.pipe_angle + roach->pipe_state.pipe_ang_step) & ANGLE_MASK;
        roach->pos_x.l += step_vec.vx;
        roach->pos_z.l = (gte_rcos(roach->pipe_state.pipe_angle) * ROACH_PIPE_RADIUS) / FX_ONE + ROACH_PIPE_CENTER_Z;
        roach->pos_y.l = (-(gte_rsin(roach->pipe_state.pipe_angle) * ROACH_PIPE_RADIUS)) / FX_ONE - ROACH_PIPE_RADIUS;
        roach->local_rot_y = ANGLE_270;
        roach->local_rot_z = ANGLE_270 - roach->pipe_state.pipe_angle;
        gte_rot_matrix_yxz(&roach->local_rot_x, RE2_PTR_GET(roach->rot_mtx_ptr, void));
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

void roach_fly_attack_exec(RoachActor *roach) {
    Re2Matrix mat2;
    Re2Matrix mat1;
    s32 pad[4];
    Re2PartsWork *parts;

    parts = RE2_PTR_GET(roach->parts, Re2PartsWork);
    roach->pipe_state.ai_flags.u |= 8;
    switch (roach->routine.bytes.routine_2) {
    case ROACH_FLY_TAKEOFF_INIT:
        sndmgr_queue_actor_sfx(3, roach);
        parts[2].flags = 1;
        parts[3].flags = 1;
        roach->state_timer.s = 0;
        roach->accel_step = 0;
        roach->sfx_timer = 0;
        roach->vel_x = 0;
        roach->vel_y = 0;
        roach->vel_z = 0;
        roach->pipe_state.latch_slot = roach_alloc_latch_slot();
        roach->pipe_state.ai_flags.u |= 1;
        roach->routine.bytes.routine_2++;
    case ROACH_FLY_TAKEOFF_ANIM:
        if (em_util_step_anim_primary(roach, 2, 0, 0) != 0) {
            em_util_reset_local_rot_mtx(roach);
            actor_turn_toward_xz(roach, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_180);
            roach->state_timer.s = 0;
            roach->be_flg |= ROACH_BE_FLAG_FLYING;
            roach->routine.bytes.routine_2++;
        }
        break;
    case ROACH_FLY_HOMING:
        {
            s32 dy, dist, dz;
            RoachLatchEntry *ti;
            u8 *p;
            s32 dx, dz2;
            s32 hit;

            em_util_step_anim_primary(roach, 3, 0, 0);
            dz = ROACH_PIPE_CENTER_Z - roach->pos_z.l;
            dy = -ROACH_PIPE_RADIUS - roach->pos_y.l;
            dist = gte_sqrt_u32(dz * dz + dy * dy);
            if (++roach->sfx_timer == ROACH_FLY_SFX_INTERVAL) {
                roach->sfx_timer = 0;
                sndmgr_queue_actor_sfx(3, roach);
            }
            if (dist >= ROACH_PIPE_RADIUS + 1) {
                if ((roach->pipe_state.ai_flags.u & 2) || roach->state_timer.s >= ROACH_FLY_HOMING_LIMIT) {
                    roach->pipe_state.ai_flags.u &= ~2;
                    roach_snap_to_pipe(roach);
                    parts[2].flags = 0;
                    parts[3].flags = 0;
                    roach->pipe_state.ai_flags.u &= ~1;
                    g_roach_latch_slot_mask &= ~(1 << roach->pipe_state.latch_slot);
                    roach->be_flg &= ~ROACH_BE_FLAG_FLYING;
                    {
                        s32 *st = &roach->routine.s_word;
                        *st = RE2_RTN_MOVE_0;
                    }
                    return;
                }
                roach->vel_y = 0;
                roach->pos_z.l = ROACH_PIPE_CENTER_Z - (dz * ROACH_PIPE_RADIUS) / dist;
                roach->pos_y.l = -ROACH_PIPE_RADIUS - (dy * ROACH_PIPE_RADIUS) / dist;
            }
            if (roach->state_timer.s < ROACH_FLY_HOMING_LIMIT) {
                roach->state_timer.s++;
            }
            ti = &((RoachLatchEntry *)k_roach_latch_point_tbl)[roach->pipe_state.latch_slot];
            p = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, u8);
            gte_rot_matrix_yxz(&ti->rot.arr, &mat1);
            mat1.t[0] = ti->ofs_x;
            mat1.t[1] = ti->ofs_y;
            mat1.t[2] = ti->ofs_z;
            gte_comp_matrix_asm(p + ti->part_idx * ROACH_PL_PART_STRIDE + ROACH_PL_PART_MTX_OFS, &mat1, &mat2);
            roach->pipe_state.latch_pos_x = mat2.t[0];
            roach->pipe_state.latch_pos_y = mat2.t[1];
            roach->pipe_state.latch_pos_z = mat2.t[2];
            dx = roach->pos_x.l - mat2.t[0];
            dz2 = roach->pos_z.l - mat2.t[2];
            hit = 0;
            if (gte_sqrt_u32(dx * dx + dz2 * dz2) < ROACH_LATCH_HIT_RADIUS) {
                s32 ady = roach->pos_y.l - roach->pipe_state.latch_pos_y;
                if (ady < 0) {
                    ady = -ady;
                }
                if (ady < ROACH_LATCH_HIT_RADIUS) {
                    hit = 1;
                }
            }
            if (hit != 0) {
                roach->pipe_state.ai_flags.u = (roach->pipe_state.ai_flags.u | 2) & ~8;
                g_roach_latched_count[0]++;
                if (((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
                    ((Re2GameState *)g_game_state)->pl_routine_0 = 5;
                    ((Re2GameState *)g_game_state)->pl_r_no_1 = 0;
                    RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, void, roach);
                    ((Re2GameState *)g_game_state)->player_grapple_anim_a = roach->grab_ofs_x;
                    g_player_routine_sub = 0;
                    ((Re2GameState *)g_game_state)->player_grapple_anim_b = roach->grab_ofs_z;
                    if (g_roach_swarm_drain_timer >= ROACH_SWARM_KILL_DRAIN_TICKS_U) {
                        g_player_state_word = RE2_RTN_DEAD_0;
                        ((Re2GameState *)g_game_state)->pl_hp = -1;
                        ((Re2GameState *)g_game_state)->player_invuln_flg = ROACH_PL_GRAB_DEAD;
                        g_roach_swarm_kill_flag = 1;
                        ((Re2GameState *)g_game_state)->sys_flags |= ROACH_GAME_FLAG_SWARM_KILL;
                    }
                }
                roach->routine.s_word = ROACH_RTN_MOVE_LATCH;
                roach->be_flg &= ~ROACH_BE_FLAG_FLYING;
                if (g_roach_rumble_decay_timer < ROACH_RUMBLE_DECAY_LIMIT_U) {
                    pad_rumble_add_small(4, 0);
                    pad_rumble_add_ramp(ROACH_RUMBLE_LATCH_DUR, ROACH_RUMBLE_LATCH_START, ROACH_RUMBLE_LATCH_END, 1);
                }
            } else {
                if (!(roach->pipe_state.ai_flags.u & 2) && roach->state_timer.s < ROACH_FLY_HOMING_LIMIT) {
                    actor_turn_toward_xz(roach, roach->pipe_state.latch_pos_x, roach->pipe_state.latch_pos_z, ROACH_FLY_TURN_SPEED);
                    dy = roach->pipe_state.latch_pos_y - (roach->pos_y.l + roach->vel_y);
                    if (dy >= ROACH_FLY_VEL_Y_MAX + 1) {
                        dy = ROACH_FLY_VEL_Y_MAX;
                    }
                    if (dy < -ROACH_FLY_VEL_Y_MAX) {
                        dy = -ROACH_FLY_VEL_Y_MAX;
                    }
                    roach->vel_y = dy;
                } else {
                    roach->vel_y++;
                }
                roach->pos_y.l += roach->vel_y;
                if (roach->vel_x < ROACH_FLY_SPEED_MAX) {
                    roach->vel_x += roach->accel_step++;
                }
                actor_apply_local_vel_xz(roach, 0);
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

void roach_latch_exec(RoachActor *roach) {
    Re2PartsWork *base = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, Re2PartsWork);
    RoachLatchEntry *p = &((RoachLatchEntry *)k_roach_latch_point_tbl)[roach->pipe_state.latch_slot];

    switch (roach->routine.bytes.routine_2) {
    case ROACH_LATCH_ATTACH_INIT:
        sndmgr_queue_actor_sfx(3, roach);
        roach->be_flg |= ROACH_BE_FLAG_LATCHED;
        roach->rot_x.u = p->rot.u.x;
        roach->rot_y.u = p->rot.u.y;
        roach->rot_z.u = p->rot.u.z;
        RE2_PTR_SET(roach->rot_mtx_ptr, void, base[p->part_idx].world_mtx);
        roach->state_timer.s = ((u8)actor_rand_u8() >> 4) + ROACH_LATCH_TIMER_BASE;
        roach->routine.bytes.routine_2++;
    case ROACH_LATCH_CLING_DRAIN:
        roach->pos_x.l = p->ofs_x;
        roach->pos_y.l = p->ofs_y;
        roach->pos_z.l = p->ofs_z;
        em_util_step_anim_primary(roach, 2, 0, 0);
        if (((Re2GameState *)g_game_state)->pad_trig != 0 || g_pad_stick_dir_pressed != 0) {
            roach->state_timer.s -= 8;
        } else {
            roach->state_timer.s--;
        }
        if (roach->state_timer.s < 0 && g_roach_swarm_kill_flag == 0) {
            roach->routine.s_word = ROACH_RTN_MOVE_DETACH;
            if (--g_roach_latched_count[0] == 0) {
                ((Re2GameState *)g_game_state)->pl_routine_0 = 1;
                ((Re2GameState *)g_game_state)->pl_r_no_1 = 0;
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

void roach_detach_fall_exec(RoachActor *roach) {
    Re2SVec sv;
    Re2Matrix m0;
    Re2Matrix m1;
    s32 pad[4];
    Re2PartsWork *parts;

    parts = RE2_PTR_GET(roach->parts, Re2PartsWork);
    sv = k_roach_detach_fall_vel;
    switch (roach->routine.bytes.routine_2) {
    case ROACH_DETACH_LAUNCH: {
        RoachLatchEntry *tbl = &((RoachLatchEntry *)k_roach_latch_point_tbl)[roach->pipe_state.latch_slot];
        u8 *p;
        s16 ang;
        roach->be_flg &= ROACH_BE_FLAG_CLEAR_ATTACH;
        p = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, u8);
        gte_rot_matrix_yxz(tbl->rot.arr, &m0);
        m0.t[0] = tbl->ofs_x;
        m0.t[1] = tbl->ofs_y;
        m0.t[2] = tbl->ofs_z;
        gte_comp_matrix_asm(p + tbl->part_idx * ROACH_PL_PART_STRIDE + ROACH_PL_PART_MTX_OFS, &m0, &m1);
        roach->pos_x.l = m1.t[0];
        roach->pos_y.l = m1.t[1];
        roach->pos_z.l = m1.t[2];
        ang = actor_atan2_xz(((Re2GameState *)g_game_state)->player_pos_x.s.lo, ((Re2GameState *)g_game_state)->player_pos_z.s.lo, roach->pos_x.s.lo, roach->pos_z.s.lo);
        roach->vel_x = ROACH_DETACH_VEL_X;
        roach->vel_z = 0;
        camutil_rotate_vec_y(ang, &roach->vel_x, &roach->vel_x);
        roach->rot_x.s = 0;
        roach->rot_y.s = 0;
        roach->rot_z.s = 0;
        RE2_PTR_SET(roach->rot_mtx_ptr, void, &roach->local_mtx);
        em_util_reset_local_rot_mtx(roach);
        roach->state_timer.u = 0;
        roach->vel_y = ROACH_DETACH_VEL_Y;
        roach->routine.bytes.routine_2 += 1;
    }
    case ROACH_DETACH_FALLING: {
        s32 diff;
        s16 flr;
        actor_apply_local_vel_xz(roach, 0);
        roach->state_timer.u += 2;
        roach->vel_y += roach->state_timer.u;
        roach->pos_y.l += roach->vel_y;
        diff = roach->local_rot_z - ANGLE_270;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff > ROACH_FALL_ROT_STEP) {
            if (roach->local_rot_z >= ANGLE_270) {
                roach->local_rot_z += ROACH_FALL_ROT_STEP;
            } else {
                roach->local_rot_z -= ROACH_FALL_ROT_STEP;
            }
            gte_rot_matrix_yxz(&roach->local_rot_x, RE2_PTR_GET(roach->rot_mtx_ptr, void));
        }
        flr = sca_query_floor_ceil_y(&roach->pos_x.l, 1, ROACH_FLOOR_QUERY_RANGE, 0);
        if (g_sca_query_ceil_y < flr) {
            flr = g_sca_query_ceil_y;
        }
        if (roach->pos_y.l >= flr) {
            sndmgr_queue_actor_sfx(1, roach);
            roach->pos_y.l = flr;
            roach_snap_to_pipe(roach);
            parts[2].flags = 0;
            parts[3].flags = 0;
            roach->pipe_state.ai_flags.u &= ROACH_AI_FLAG_CLEAR_FLYING;
            ((RoachLatchMask *)&g_roach_latch_slot_mask)->mask &= ~(1 << roach->pipe_state.latch_slot);
            roach->routine.s_word = RE2_RTN_MOVE_0;
        }
        break;
    }
    }
}

void roach_select_death_type(Re2Actor *roach) {
    if (roach->tactic_state & 4) {
        roach->hit_zone = 1;
        return;
    }
    roach->hit_zone = 0;
}

s32 roach_die(Re2Actor *roach, s32 skel_data, s32 anim_data) {
    if (roach->routine.bytes.routine_1 != INVALID_IDX_U8) {
        roach_spawn_hit_effect(roach, roach->routine.bytes.routine_1);
        roach->routine.bytes.routine_1 = BYTE_MASK_U;
        roach_select_death_type(roach);
    }
    return RE2_FPTR_GET(k_roach_death_tbl[roach->hit_zone], RoachDeathStateFn)(roach, skel_data, anim_data);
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

void roach_die_fall(RoachActor *roach) {
    Re2PartsWork *parts = RE2_PTR_GET(roach->parts, Re2PartsWork);
    s32 diff;
    s16 y;

    switch (roach->routine.bytes.routine_2) {
    case ROACH_DIE_FALL_INIT:
        roach->state_timer.s = 0;
        roach->vel_y = ROACH_DIE_FALL_INIT_VEL_Y;
        roach->routine.bytes.routine_2++;
    case ROACH_DIE_FALL_DROP:
        roach->state_timer.s += 2;
        roach->vel_y += roach->state_timer.s;
        roach->pos_y.l += roach->vel_y;
        diff = roach->local_rot_z - ANGLE_270;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff >= ROACH_FALL_ROT_THRESH) {
            if (roach->local_rot_z < ANGLE_270) {
                roach->local_rot_z -= ROACH_FALL_ROT_STEP;
            } else {
                roach->local_rot_z += ROACH_FALL_ROT_STEP;
            }
            gte_rot_matrix_yxz(&roach->local_rot_x, RE2_PTR_GET(roach->rot_mtx_ptr, void));
        }
        y = sca_query_floor_ceil_y(&roach->pos_x.l, 1, ROACH_FLOOR_QUERY_RANGE, 0);
        if (g_sca_query_ceil_y < y) {
            y = g_sca_query_ceil_y;
        }
        if (y >= ROACH_PIPE_FLOOR_MIN_Y && roach->pos_y.l >= y) {
            roach->pos_y.l = y;
            parts[2].flags = 1;
            parts[3].flags = 1;
            roach->vel_y = ROACH_DIE_SLIDE_VEL_Y;
            roach->routine.bytes.routine_2++;
        }
        break;
    case ROACH_DIE_FALL_FLAP:
        roach->routine.bytes.routine_2 += em_util_step_anim_primary(roach, 4, 0, 0);
    case ROACH_DIE_FALL_SLIDE:
        roach->pos_y.l += roach->vel_y;
        roach_snap_to_pipe(roach);
        if (roach->pos_z.l == roach->pipe_limit_z) {
            roach->routine.bytes.routine_2++;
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

void roach_die_stomp(RoachActor *roach) {
    u16 spawn_pos[3];
    u8 step;
    Re2PartsWork *parts;

    step = roach->routine.bytes.routine_2;
    parts = RE2_PTR_GET(roach->parts, Re2PartsWork);
    switch (step) {
    case ROACH_STOMP_INIT_FX:
        sndmgr_queue_actor_sfx(2, roach);
        spawn_pos[0] = roach->pos_x.u.lo;
        spawn_pos[1] = roach->pos_y.u.lo;
        spawn_pos[2] = roach->pos_z.u.lo;
        parts[2].flags = 1;
        parts[3].flags = 1;
        esp_spawn_basic(ROACH_ESP_STOMP_SPLAT, 0, &k_gte_identity_mtx, spawn_pos);
        roach->routine.bytes.routine_2 += 1;
    case ROACH_STOMP_SQUASH_HOLD:
        roach->anim_state.sbytes.routine_1 = 0;
        em_util_step_anim_primary(roach, 4, 0, 0);
        return;
    }
}

void roach_player_grab_update(void *player, s32 skel_data, s32 anim_data, s32 key_held) {
    s32 idx = (((Re2GameState *)g_game_state)->player_char_id == ROACH_PLAYER_ID_SHERRY);
    RE2_FPTR_GET(k_roach_pl_grab_tbl[idx], k_roach_pl_grab_tbl_PcFn)(player, skel_data, anim_data, key_held);
}

enum RoachPlayerShakeStep {
    ROACH_PL_SHAKE_INIT  = 0,
    ROACH_PL_SHAKE_ENTER = 1,
    ROACH_PL_SHAKE_LOOP  = 2
};

void roach_player_shake_default(Re2Actor *player, s32 skel_data, s32 anim_data) {
    u8 step;

    step = player->routine.bytes.routine_2;
    switch (step) {
    case ROACH_PL_SHAKE_INIT:
        player->anim_state.s_word = 0;
        sndmgr_queue_sfx_3d(ROACH_SFX_PL_SHAKE, &player->pos_x.w);
        player->routine.bytes.routine_2 = (u8)(player->routine.bytes.routine_2 + 1);

    case ROACH_PL_SHAKE_ENTER:
        if (skelanim_step_euler_keyframe(player, RE2_PTR(void, skel_data), RE2_PTR(void, anim_data), ROACH_ANIM_STEP_SHAKE) != 0) {
            player->anim_state.s_word = ROACH_PL_ANIM_SHAKE_LOOP;
            player->routine.bytes.routine_2 = (u8)(player->routine.bytes.routine_2 + 1);
            return;
        }
        return;
    case ROACH_PL_SHAKE_LOOP:
        skelanim_step_euler_keyframe(player, RE2_PTR(void, skel_data), RE2_PTR(void, anim_data), ROACH_ANIM_STEP_SHAKE);
        break;
    }
}

enum RoachSherryShakeStep {
    ROACH_SHERRY_SHAKE_INIT = 0,
    ROACH_SHERRY_SHAKE_LOOP = 1
};

void roach_player_shake_sherry(Re2Actor *player) {
    u8 step;

    step = player->routine.bytes.routine_2;
    switch (step) {
    case ROACH_SHERRY_SHAKE_INIT:
        player->anim_state.s_word = ROACH_SHERRY_ANIM_SHAKE;
        sndmgr_queue_sfx_3d(ROACH_SFX_PL_SHAKE, &player->pos_x.w);
        player->routine.bytes.routine_2 = (u8)(player->routine.bytes.routine_2 + 1);

    case ROACH_SHERRY_SHAKE_LOOP:
        skelanim_step_euler_keyframe(player, RE2_PTR(void, player->extra_anim_hdr), RE2_PTR(void, player->extra_anim_bank), ROACH_ANIM_STEP_SHAKE);
        return;
    }
}

void roach_snap_to_pipe(RoachActor *roach) {
    s16 angle;
    s32 sin_val;

    angle = actor_atan2_xz(ROACH_PIPE_CENTER_Z, -ROACH_PIPE_RADIUS, roach->pos_z.s.lo, roach->pos_y.s.lo);
    roach->pipe_state.pipe_angle = angle;
    roach->pos_z.l = (s32)(((s32)(gte_rcos(angle) * ROACH_PIPE_RADIUS) / FX_ONE) + ROACH_PIPE_CENTER_Z);
    sin_val = -(gte_rsin(roach->pipe_state.pipe_angle) * ROACH_PIPE_RADIUS);
    if (sin_val < 0) {
        sin_val += ANGLE_MASK;
    }
    roach->pos_y.l = (s32)((sin_val >> FX_SHIFT) - ROACH_PIPE_RADIUS);
    roach->local_rot_y = ANGLE_270;
    roach->local_rot_z = (s16)(ANGLE_270 - (u16)roach->pipe_state.pipe_angle);
    gte_rot_matrix_yxz(&roach->local_rot_x, RE2_PTR_GET(roach->rot_mtx_ptr, void));
}

u32 roach_alloc_latch_slot(void) {
    u32 i;
    u32 r;
    u32 mask;

    for (i = 0; i < ROACH_LATCH_SLOT_COUNT_U; i++) {
        r = (u32)(actor_rand_u8() & BYTE_MASK) >> 3;
        mask = 1U << r;
        if (!(g_roach_latch_slot_mask & mask)) {
            g_roach_latch_slot_mask |= mask;
            return r;
        }
    }
    mask = 1;
    for (r = 0; r < ROACH_LATCH_SLOT_COUNT_U; r++) {
        if (!(g_roach_latch_slot_mask & mask)) {
            g_roach_latch_slot_mask |= r;
            return r;
        }
        mask <<= 1;
    }
}

void roach_spawn_hit_effect(void *actor, s32 weapon_id) {
    Re2Actor *work = (Re2Actor *)actor;
    switch (weapon_id) {
    case WPN_KNIFE:
        break;
    case WPN_HANDGUN_LEON:
    case WPN_HANDGUN_CLAIRE:
    case WPN_HANDGUN_CUSTOM:
    case WPN_MAGNUM:
    case WPN_MAGNUM_CUSTOM:
    case WPN_SHOTGUN:
    case WPN_SHOTGUN_CUSTOM:
        roach_spawn_esp(work, 0, ROACH_ESP_HIT_BLOOD_SEQ, ROACH_ESP_HIT_BLOOD_SCALE);
        break;
    case WPN_GRENADE_ACID:
        roach_spawn_esp(work, 4, 9, ROACH_ESP_HIT_ACID_SCALE);
        break;
    case WPN_COLT_SAA:
        roach_spawn_esp(work, 0, ROACH_ESP_HIT_BLOOD_SEQ, ROACH_ESP_HIT_BLOOD_SCALE);
        break;
    case WPN_SPARK_SHOT:
        work->jaw_state = 7;
        break;
    case WPN_SMG:
        roach_spawn_esp(work, 0, ROACH_ESP_HIT_BLOOD_SEQ, ROACH_ESP_HIT_BLOOD_SCALE);
        break;
    case WPN_GATLING_GUN:
        roach_spawn_esp(work, 0, ROACH_ESP_HIT_BLOOD_SEQ, ROACH_ESP_HIT_BLOOD_SCALE);
        break;
    case WPN_GRENADE_EXPL:
    case WPN_GRENADE_FLAME:
    case WPN_FLAMETHROWER:
    case WPN_ROCKET_LAUNCHER:
    case WPN_BERETTA:
        roach_spawn_esp(work, 5, 4, ROACH_ESP_HIT_FIRE_SCALE);
        break;
    }
}

void roach_spawn_esp(void *actor, s32 bank_id, s32 seq_id, s32 spawn_param) {
    s16 ofs_vec[4];
    Re2PartsWork *parts;

    parts = RE2_PTR_GET(((Re2Actor *)actor)->parts, Re2PartsWork);
    re2_memset(ofs_vec, 0, 8);
    esp_spawn_basic((bank_id << 24) | (seq_id << 16) | spawn_param, (s32)(actor_rand_u8() << 24) >> 20, parts->world_mtx, ofs_vec);
}

void roach_update_part_flags(Re2Actor *actor, Re2PartsWork *part) {
    u16 rot;

    if (((Re2GameState *)g_game_state)->opt_flags & 8) {
        part->flags |= ROACH_PART_GORE_FLAG_MASK;
    } else {
        part->flags = 0;
    }
    rot = actor->rot_y.u;
    part->ik_limit_c = 0;
    part->cur_rot_z = 0;
    part->vel_y = -ROACH_PART_GORE_ROT_VEL_Y;
    part->ang_vel_x = 0;
    part->gravity_y = 0;
    part->col_ofs_x = (s16)(rot + ANGLE_180);
}
