/* enemies/em_roach.c (27 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"
#include "common.h"

#define ROACH_GAME_FLAG_SWARM_KILL     0x04000000
#define ROACH_SCENARIO_FLAG_PAUSED     0x20000000
#define ROACH_RUMBLE_POWER_INIT        0xBE
#define ROACH_RUMBLE_DECAY_LIMIT_U     160U
#define ROACH_RTN_LATCH_CLING          0x01030100
#define ROACH_RTN_MOVE_LATCH           0x01030000
#define ROACH_RTN_MOVE_DETACH          0x01040000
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
#define ROACH_ANIM_INIT_STATE          0x01000000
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
#define ROACH_PL_ANIM_SHAKE_LOOP       0x01000000
#define ROACH_SHERRY_ANIM_SHAKE        0x0F000000
#define ROACH_LATCH_SLOT_COUNT_U       32U
#define ROACH_ESP_HIT_BLOOD_SEQ        16
#define ROACH_ESP_HIT_BLOOD_SCALE      0x1000
#define ROACH_ESP_HIT_ACID_SCALE       0x0800
#define ROACH_ESP_HIT_FIRE_SCALE       0x1300
#define ROACH_PART_GORE_FLAG_MASK      0x4A
#define ROACH_RAND_YAW_STEP            16
#define ROACH_PART_GORE_ROT_VEL_Y      10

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
        F5_PTR_CELL(u8) player_ptr;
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
        F5_PTR_CELL(void) lead_roach_ptr;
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
typedef void (*RoachPlGrabCbFn)(void *, s32, s32, s32);
typedef struct {
    u8 pad00[0x182FC];
    F5_FPTR_CELL(RoachPlGrabCbFn) pl_grab_cb;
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
    F5_PTR_CELL(Parts) parts;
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
    F5_PTR_CELL(void) rot_mtx_ptr;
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
        F5_PTR_CELL(u8) pl_parts_ptr;
        u8 pad1CB8[0x18];
        F5_PTR_CELL(void) pl_grabber_ptr;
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
    F5_PTR_CELL(Parts) parts;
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
    F5_PTR_CELL(void) rot_mtx_ptr;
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
    F5_PTR_CELL(Parts) parts;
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
    F5_PTR_CELL(void) rot_mtx_ptr;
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
    F5_PTR_CELL(RoachPlayerPart) pl_parts_ptr;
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
    F5_PTR_CELL(u8) pl_parts_ptr;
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
    F5_PTR_CELL(void) rot_mtx_ptr;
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
    F5_PTR_CELL(RoachDieParts) parts;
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
typedef struct {
    u8 pad00[4];
    union {
        s32 word;
        struct {
            u8 main_state;
            u8 sub_state;
            u8 step;
            u8 sub_step;
        } bytes;
    } routine;
    u8 pad08[0x2B2];
    u16 ai_flags;
} RoachIdleWork;
typedef struct {
    u8 pad00[5];
    u8 hit_weapon_id;
    u8 pad06[0x268];
    u8 death_type;
    u8 pad26F[0x4B];
    u16 ai_flags;
} RoachDieDispatchWork;
typedef struct {
    u8 pad00[6];
    u8 routine_2;
    u8 pad07[0x21];
    union {
        s32 l;
        struct { u16 hi, lo; } u;
    } pos_x;
    union {
        s32 l;
        struct { u16 hi, lo; } u;
    } pos_y;
    union {
        s32 l;
        struct { u16 hi, lo; } u;
    } pos_z;
    u8 pad34[0x1B5];
    s8 anim_frame;
    u8 pad1EA[0x4A];
    F5_PTR_CELL(RoachDieParts) parts;
} RoachStompWork;
typedef struct {
    u8 pad00[6];
    u8 routine_2;
    u8 pad07[0x21];
    s32 pos_x;
    u8 pad2C[0x1BC];
    s32 anim_state;
    u8 pad1EC[0x40];
    s32 extra_anim_hdr;
    s32 extra_anim_bank;
} RoachPlayerShakeWork;
typedef struct {
    u8 pad00[0x234];
    F5_PTR_CELL(RoachPlayerPart) parts;
} RoachEspWork;
typedef struct {
    u8 pad00[0x66];
    u16 rot_y;
} RoachPartFlagActor;
typedef struct {
    s32 flags;
    u8 pad04[0x12C];
    s16 rot_vel_x;
    s16 rot_vel_y;
    s16 rot_vel_z;
    s16 ang_acc_x;
    s16 ang_acc_y;
    u8 pad13A[2];
    s16 ang_acc_z;
} RoachPartFlagPart;

extern s32 g_roach_rumble_power_tbl[];
typedef void (*k_roach_main_state_tbl_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_roach_main_state_tbl_PcFn) k_roach_main_state_tbl[];
extern s32 g_roach_swarm_kill_flag;
extern u32 g_roach_rumble_decay_timer;
typedef void (*k_roach_move_think_tbl_PcFn)(void *);
extern F5_FPTR_CELL(k_roach_move_think_tbl_PcFn) k_roach_move_think_tbl[];
typedef void (*k_roach_move_exec_tbl_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_roach_move_exec_tbl_PcFn) k_roach_move_exec_tbl[];
extern s32 g_player_state_word;
extern u16 g_player_routine_sub;
extern s32 g_pad_stick_dir_pressed;
extern const RoachFallVelVec k_roach_detach_fall_vel;
typedef s32 (*RoachDeathStateFn)(void *, s32, s32);
extern F5_FPTR_CELL(RoachDeathStateFn) k_roach_death_tbl[];
typedef void (*k_roach_pl_grab_tbl_PcFn)(void *, s32, s32, s32);
extern F5_FPTR_CELL(k_roach_pl_grab_tbl_PcFn) k_roach_pl_grab_tbl[];

extern void actor_trigger_anim_sfx(void *);
extern void col_update_actor_cylinders(void *, void *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s16 actor_calc_turn_step_yaw(RoachCrawlWork *, s16, s32);
extern void actor_turn_toward_xz(RoachFlyWork *, s32, s32, s32);
extern s32 gte_sqrt_u32(s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void sndmgr_queue_sfx_3d(s32, s32 *);
extern void re2_memset(void *, s32, s32);
void roach_player_grab_update(void *player, s32 skel_data, s32 anim_data, s32 key_held);
void roach_snap_to_pipe(RoachCrawlWork *roach);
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
extern void gte_comp_matrix_asm(void *, MATRIX *, MATRIX *);
extern s32 gte_rcos(s16);
extern void gte_rot_matrix_yxz(void *, void *);
extern s32 gte_rsin(s16);
extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, s32);
extern void sndmgr_queue_actor_sfx(s32, void *);

void roach_update(RoachUpdateWork *roach) {
    RoachLatchPosEntry *ent = &((RoachLatchPosEntry *)k_roach_latch_point_tbl)[roach->latch_slot];

    if (roach == F5_PTR_GET(((GameState *)g_game_state)->s18000.lead_roach_ptr, void)) {
        if (g_roach_latched_count[0] != 0) {
            if (((GameState *)g_game_state)->s18000.pl_hp > 0 && !(((GameState *)g_game_state)->s18000.game_flags & ROACH_GAME_FLAG_SWARM_KILL)) {
                pad_rumble_add_large(1, g_roach_rumble_power_tbl[g_roach_latched_count[0]], 0);
                g_roach_rumble_power_tbl[32] = ROACH_RUMBLE_POWER_INIT;
            } else {
                pad_rumble_add_large(1, g_roach_rumble_power_tbl[32], 0);
                if (((GameState *)g_game_state)->s18000.frame_toggle != 0 && g_roach_rumble_power_tbl[31] != 0) {
                    g_roach_rumble_power_tbl[32]--;
                }
                g_roach_rumble_decay_timer++;
            }
        }
    }
    if ((roach->routine & ~BYTE_MASK) == ROACH_RTN_LATCH_CLING) {
        roach->pos_x = ent->ofs_x;
        roach->pos_y = ent->ofs_y;
        roach->pos_z = ent->ofs_z;
    }
    if (!(((GameState *)g_game_state)->s18000.scenario_flags & ROACH_SCENARIO_FLAG_PAUSED)) {
        if (roach->hit_cooldown & BIT_MASK_7) {
            roach->hit_cooldown--;
        }
        F5_FPTR_GET(k_roach_main_state_tbl[((RoachRoutineBytes *)roach)->routine_0], k_roach_main_state_tbl_PcFn)(roach, roach->anim_data_ptr, roach->bone_data_ptr);
        actor_trigger_anim_sfx(roach);
        if (roach->ai_flags & 8) {
            if (roach->pos_x >= ROACH_PIPE_X_MAX_EXCL) {
                roach->pos_x = ROACH_PIPE_X_MAX;
            }
            if (roach->pos_x < ROACH_PIPE_X_MIN) {
                roach->pos_x = ROACH_PIPE_X_MIN;
            }
            if (roach->player_dist < ROACH_STOMP_DIST_MAX_U && (((GameState *)g_game_state)->s18000.pl_pos_y - ROACH_STOMP_Y_MARGIN) < roach->pos_y && roach->stomp_flag == 0) {
                if ((u32)(((GameState *)g_game_state)->s18000.pl_routine_1 - 1) < 4U) {
                    roach->stomp_flag = 1;
                    roach->hp = -1;
                    roach->ai_flags |= 4;
                    roach->be_flg |= ROACH_BE_FLAG_STOMPED;
                    if (g_roach_rumble_decay_timer < ROACH_RUMBLE_DECAY_LIMIT_U) {
                        pad_rumble_add_small(2, 0);
                    }
                    roach->routine = RE2_RTN_DEAD_0;
                }
            }
        }
        if (g_roach_latched_count[0] < 3U) {
            g_roach_swarm_drain_timer = 0;
        }
        if (g_roach_swarm_kill_flag != 0 && !(roach->ai_flags & 1)) {
            roach->routine = RE2_RTN_MOVE_2;
        }
        if (roach->burn_fx_timer != 0) {
            if (roach->burn_fx_timer == 1) {
                roach_spawn_esp(roach, 6, 0, ROACH_ESP_BURN_SCALE);
            }
            roach->burn_fx_timer--;
        }
        col_update_actor_cylinders(roach, F5_PTR_GET(((GameState *)g_game_state)->s18000.player_ptr, u8) + ROACH_ACTOR_POS_OFFSET);
    }
}

void roach_init(RoachInitWork *roach, s32 skel_data, s32 anim_data) {
    Parts *parts = F5_PTR_GET(roach->parts, Parts);
    RoachPipeState *sub;
    u16 status;

    F5_FPTR_SET(((RoachInitGameState *)g_game_state)->pl_grab_cb, RoachPlGrabCbFn, roach_player_grab_update);
    status = roach->status_flags;
    roach->routine = RE2_RTN_MOVE_0;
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
    roach->pipe_state.ai_flags = 0;
    roach->pipe_state.latch_slot = 0;
    roach->status_flags = status | ROACH_STATUS_INIT_FLAG;
    roach->be_flg |= ROACH_BE_FLAG_INIT_A;
    sub = &roach->pipe_state;
    sub->latch_pos_z = 0;
    sub->latch_pos_y = 0;
    roach->pipe_state.latch_pos_x = 0;
    roach->pipe_state.stomp_flag = 0;
    roach->pipe_state.burn_fx_timer = 0;
    roach->anim_state = ROACH_ANIM_INIT_STATE;
    skelanim_step_euler_keyframe(roach, F5_PTR(void, skel_data), F5_PTR(void, anim_data), ROACH_ANIM_STEP_INIT);
    parts->wing_l_visible = 0;
    parts->wing_r_visible = 0;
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
    roach->rot_y = (actor_rand_u8() & BYTE_MASK) * ROACH_RAND_YAW_STEP;
    roach->rot_z = 0;
    roach_snap_to_pipe((RoachCrawlWork *)roach);
    roach->be_flg |= ROACH_BE_FLAG_ACTIVE_MASK;
    shadow_alloc_slot(roach->shadow_work, 0, 0, 0, &roach->pos_x);
}

void roach_move(RoachRoutineBytes *roach, s32 skel_data, s32 anim_data) {
    F5_FPTR_GET(k_roach_move_think_tbl[roach->routine_1], k_roach_move_think_tbl_PcFn)(roach);
    F5_FPTR_GET(k_roach_move_exec_tbl[roach->routine_1], k_roach_move_exec_tbl_PcFn)(roach, skel_data, anim_data);
}

void roach_idle_think(void) {

}

enum RoachIdleStep {
    ROACH_IDLE_ANIM_A = 0,
    ROACH_IDLE_ANIM_B = 1
};

void roach_idle_exec(RoachIdleWork *roach) {
    roach->ai_flags |= 8;
    switch (roach->routine.bytes.step) {
    case ROACH_IDLE_ANIM_A:
        if (em_util_step_anim_primary(roach, 1, 0, 0) != 0) {
            if (!(actor_rand_u8() & 2)) {
                roach->routine.word = RE2_RTN_MOVE_1;
            } else {
                roach->routine.bytes.step += 1;
            }
        }
        break;
    case ROACH_IDLE_ANIM_B:
        roach->routine.bytes.step -= em_util_step_anim_primary(roach, 0, 0, 0);
        if (roach->routine.bytes.step != 0) {
            if (!(actor_rand_u8() & 2)) {
                roach->routine.word = RE2_RTN_MOVE_1;
            } else {
                roach->routine.bytes.step -= 1;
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

void roach_crawl_exec(RoachCrawlWork *roach) {
    SVECTOR step_vec;
    s16 d;

    roach->ai_flags |= 8;
    switch (roach->state.b.b2) {
    case ROACH_CRAWL_INIT_PIPE_ANGLE:
        roach->pipe_angle = actor_atan2_xz(ROACH_PIPE_CENTER_Z, -ROACH_PIPE_RADIUS, roach->z.s.lo, roach->y.s.lo);
        roach->vel_x = 0;
        roach->state.b.b2++;
    case ROACH_CRAWL_PICK_HEADING:
        if (!(actor_rand_u8() & 3)) {
            if (roach->y.l < -ROACH_PIPE_RADIUS && !(actor_rand_u8() & 3)) {
                roach->state.w = RE2_RTN_MOVE_2;
            } else {
                roach->state.w = RE2_RTN_MOVE_0;
            }
            return;
        }
        if ((actor_rand_u8() & 3) == 2) {
            sndmgr_queue_actor_sfx(0, roach);
        }
        roach->target_yaw = (s16)(roach->rot_y - ANGLE_90) + (actor_rand_u8() & BYTE_MASK) * 8;
        roach->state.b.b2++;
    case ROACH_CRAWL_ADVANCE:
        if (roach->vel_x < ROACH_CRAWL_SPEED_MAX) {
            roach->vel_x += ROACH_CRAWL_ACCEL;
        }
        step_vec.vz = roach->vel_x;
        step_vec.vx = 0;
        step_vec.vy = 0;
        d = actor_calc_turn_step_yaw(roach, roach->target_yaw, ROACH_CRAWL_TURN_STEP);
        if (d == 0) {
            roach->state.b.b2 = 1;
        }
        roach->rot_y += d;
        camutil_rotate_vec_y(roach->rot_y, &step_vec, &step_vec);
        roach->pipe_ang_step = (step_vec.vz * ROACH_PIPE_ARC_NUM) / ROACH_PIPE_ARC_DENOM;
        roach->pipe_angle = (roach->pipe_angle + roach->pipe_ang_step) & ANGLE_MASK;
        roach->pos_x += step_vec.vx;
        roach->z.l = (gte_rcos(roach->pipe_angle) * ROACH_PIPE_RADIUS) / FX_ONE + ROACH_PIPE_CENTER_Z;
        roach->y.l = (-(gte_rsin(roach->pipe_angle) * ROACH_PIPE_RADIUS)) / FX_ONE - ROACH_PIPE_RADIUS;
        roach->local_rot_y = ANGLE_270;
        roach->local_rot_z = ANGLE_270 - roach->pipe_angle;
        gte_rot_matrix_yxz(&roach->local_rot_x, F5_PTR_GET(roach->rot_mtx_ptr, void));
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

void roach_fly_attack_exec(RoachFlyWork *roach) {
    MATRIX mat2;
    MATRIX mat1;
    s32 pad[4];
    Parts *parts;

    parts = F5_PTR_GET(roach->parts, Parts);
    roach->ai_flags |= 8;
    switch (roach->state.b.b2) {
    case ROACH_FLY_TAKEOFF_INIT:
        sndmgr_queue_actor_sfx(3, roach);
        parts->wing_l_visible = 1;
        parts->wing_r_visible = 1;
        roach->state_timer = 0;
        roach->accel_step = 0;
        roach->sfx_timer = 0;
        roach->vel_x = 0;
        roach->vel_y = 0;
        roach->vel_z = 0;
        roach->latch_slot = roach_alloc_latch_slot();
        roach->ai_flags |= 1;
        roach->state.b.b2++;
    case ROACH_FLY_TAKEOFF_ANIM:
        if (em_util_step_anim_primary(roach, 2, 0, 0) != 0) {
            em_util_reset_local_rot_mtx(roach);
            actor_turn_toward_xz(roach, ((RoachFlyGameState *)g_game_state)->s18000.pl_pos_x, ((RoachFlyGameState *)g_game_state)->s18000.pl_pos_z, ANGLE_180);
            roach->state_timer = 0;
            roach->be_flg |= ROACH_BE_FLAG_FLYING;
            roach->state.b.b2++;
        }
        break;
    case ROACH_FLY_HOMING:
        {
            s32 dy, dist, dz;
            TargetInfo *ti;
            u8 *p;
            s32 dx, dz2;
            s32 hit;

            em_util_step_anim_primary(roach, 3, 0, 0);
            dz = ROACH_PIPE_CENTER_Z - roach->pos_z;
            dy = -ROACH_PIPE_RADIUS - roach->pos_y;
            dist = gte_sqrt_u32(dz * dz + dy * dy);
            if (++roach->sfx_timer == ROACH_FLY_SFX_INTERVAL) {
                roach->sfx_timer = 0;
                sndmgr_queue_actor_sfx(3, roach);
            }
            if (dist >= ROACH_PIPE_RADIUS + 1) {
                if ((roach->ai_flags & 2) || roach->state_timer >= ROACH_FLY_HOMING_LIMIT) {
                    roach->ai_flags &= ~2;
                    roach_snap_to_pipe((RoachCrawlWork *)roach);
                    parts->wing_l_visible = 0;
                    parts->wing_r_visible = 0;
                    roach->ai_flags &= ~1;
                    g_roach_latch_slot_mask &= ~(1 << roach->latch_slot);
                    roach->be_flg &= ~ROACH_BE_FLAG_FLYING;
                    {
                        s32 *st = &roach->state.w;
                        *st = RE2_RTN_MOVE_0;
                    }
                    return;
                }
                roach->vel_y = 0;
                roach->pos_z = ROACH_PIPE_CENTER_Z - (dz * ROACH_PIPE_RADIUS) / dist;
                roach->pos_y = -ROACH_PIPE_RADIUS - (dy * ROACH_PIPE_RADIUS) / dist;
            }
            if (roach->state_timer < ROACH_FLY_HOMING_LIMIT) {
                roach->state_timer++;
            }
            ti = &((TargetInfo *)k_roach_latch_point_tbl)[roach->latch_slot];
            p = F5_PTR_GET(((RoachFlyGameState *)g_game_state)->s18000.pl_parts_ptr, u8);
            gte_rot_matrix_yxz(&ti->rot, &mat1);
            mat1.t[0] = ti->x;
            mat1.t[1] = ti->y;
            mat1.t[2] = ti->z;
            gte_comp_matrix_asm(p + ti->idx * ROACH_PL_PART_STRIDE + ROACH_PL_PART_MTX_OFS, &mat1, &mat2);
            roach->latch_pos_x = mat2.t[0];
            roach->latch_pos_y = mat2.t[1];
            roach->latch_pos_z = mat2.t[2];
            dx = roach->pos_x - mat2.t[0];
            dz2 = roach->pos_z - mat2.t[2];
            hit = 0;
            if (gte_sqrt_u32(dx * dx + dz2 * dz2) < ROACH_LATCH_HIT_RADIUS) {
                s32 ady = roach->pos_y - roach->latch_pos_y;
                if (ady < 0) {
                    ady = -ady;
                }
                if (ady < ROACH_LATCH_HIT_RADIUS) {
                    hit = 1;
                }
            }
            if (hit != 0) {
                roach->ai_flags = (roach->ai_flags | 2) & ~8;
                g_roach_latched_count[0]++;
                if (((RoachFlyGameState *)g_game_state)->s18000.pl_grab_state == 0) {
                    ((RoachFlyGameState *)g_game_state)->s18000.pl_routine_0 = 5;
                    ((RoachFlyGameState *)g_game_state)->s18000.pl_routine_1 = 0;
                    F5_PTR_SET(((RoachFlyGameState *)g_game_state)->s18000.pl_grabber_ptr, void, roach);
                    ((RoachFlyGameState *)g_game_state)->s18000.pl_grab_ofs_x = roach->grab_ofs_x;
                    g_player_routine_sub = 0;
                    ((RoachFlyGameState *)g_game_state)->s18000.pl_grab_ofs_z = roach->grab_ofs_z;
                    if (g_roach_swarm_drain_timer >= ROACH_SWARM_KILL_DRAIN_TICKS_U) {
                        g_player_state_word = RE2_RTN_DEAD_0;
                        ((RoachFlyGameState *)g_game_state)->s18000.pl_hp = -1;
                        ((RoachFlyGameState *)g_game_state)->s18000.pl_grab_state = ROACH_PL_GRAB_DEAD;
                        g_roach_swarm_kill_flag = 1;
                        ((RoachFlyGameState *)g_game_state)->s18000.game_flags |= ROACH_GAME_FLAG_SWARM_KILL;
                    }
                }
                roach->state.w = ROACH_RTN_MOVE_LATCH;
                roach->be_flg &= ~ROACH_BE_FLAG_FLYING;
                if (g_roach_rumble_decay_timer < ROACH_RUMBLE_DECAY_LIMIT_U) {
                    pad_rumble_add_small(4, 0);
                    pad_rumble_add_ramp(ROACH_RUMBLE_LATCH_DUR, ROACH_RUMBLE_LATCH_START, ROACH_RUMBLE_LATCH_END, 1);
                }
            } else {
                if (!(roach->ai_flags & 2) && roach->state_timer < ROACH_FLY_HOMING_LIMIT) {
                    actor_turn_toward_xz(roach, roach->latch_pos_x, roach->latch_pos_z, ROACH_FLY_TURN_SPEED);
                    dy = roach->latch_pos_y - (roach->pos_y + roach->vel_y);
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
                roach->pos_y += roach->vel_y;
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

void roach_latch_exec(RoachLatchWork *roach) {
    RoachPlayerPart *base = F5_PTR_GET(((RoachLatchGameState *)g_game_state)->pl_parts_ptr, RoachPlayerPart);
    RoachLatchEntry *p = &((RoachLatchEntry *)k_roach_latch_point_tbl)[roach->latch_slot];

    switch (roach->routine.b.b2) {
    case ROACH_LATCH_ATTACH_INIT:
        sndmgr_queue_actor_sfx(3, roach);
        roach->be_flg |= ROACH_BE_FLAG_LATCHED;
        roach->rot_x = p->rot_x;
        roach->rot_y = p->rot_y;
        roach->rot_z = p->rot_z;
        F5_PTR_SET(roach->rot_mtx_ptr, void, base[p->part_idx].world_mtx);
        roach->state_timer = ((u8)actor_rand_u8() >> 4) + ROACH_LATCH_TIMER_BASE;
        roach->routine.b.b2++;
    case ROACH_LATCH_CLING_DRAIN:
        roach->pos_x = p->ofs_x;
        roach->pos_y = p->ofs_y;
        roach->pos_z = p->ofs_z;
        em_util_step_anim_primary(roach, 2, 0, 0);
        if (((RoachLatchGameState *)g_game_state)->pad_pressed_mask != 0 || g_pad_stick_dir_pressed != 0) {
            roach->state_timer -= 8;
        } else {
            roach->state_timer--;
        }
        if (roach->state_timer < 0 && g_roach_swarm_kill_flag == 0) {
            roach->routine.w = ROACH_RTN_MOVE_DETACH;
            if (--g_roach_latched_count[0] == 0) {
                ((RoachLatchGameState *)g_game_state)->pl_routine_0 = 1;
                ((RoachLatchGameState *)g_game_state)->pl_routine_1 = 0;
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

void roach_detach_fall_exec(RoachDetachWork *roach) {
    RoachFallVelVec sv;
    MATRIX m0;
    MATRIX m1;
    s32 pad[4];
    Parts *parts;

    parts = F5_PTR_GET(roach->parts, Parts);
    sv = k_roach_detach_fall_vel;
    switch (roach->state.b.sub) {
    case ROACH_DETACH_LAUNCH: {
        RoachDetachLatchEntry *tbl = &((RoachDetachLatchEntry *)k_roach_latch_point_tbl)[roach->latch_slot];
        u8 *p;
        s16 ang;
        roach->flags &= ROACH_BE_FLAG_CLEAR_ATTACH;
        p = F5_PTR_GET(((RoachDetachGameState *)g_game_state)->pl_parts_ptr, u8);
        gte_rot_matrix_yxz(tbl->rot, &m0);
        m0.t[0] = tbl->ofs_x;
        m0.t[1] = tbl->ofs_y;
        m0.t[2] = tbl->ofs_z;
        gte_comp_matrix_asm(p + tbl->part_idx * ROACH_PL_PART_STRIDE + ROACH_PL_PART_MTX_OFS, &m0, &m1);
        roach->pos_x.l = m1.t[0];
        roach->pos_y = m1.t[1];
        roach->pos_z.l = m1.t[2];
        ang = actor_atan2_xz(((RoachDetachGameState *)g_game_state)->pl_pos_x_lo, ((RoachDetachGameState *)g_game_state)->pl_pos_z_lo, roach->pos_x.s.lo, roach->pos_z.s.lo);
        roach->vel_x = ROACH_DETACH_VEL_X;
        roach->vel_z = 0;
        camutil_rotate_vec_y(ang, &roach->vel_x, &roach->vel_x);
        roach->rot_x = 0;
        roach->rot_y = 0;
        roach->rot_z = 0;
        F5_PTR_SET(roach->rot_mtx_ptr, void, roach->local_mtx);
        em_util_reset_local_rot_mtx(roach);
        roach->fall_accel = 0;
        roach->vel_y = ROACH_DETACH_VEL_Y;
        roach->state.b.sub += 1;
    }
    case ROACH_DETACH_FALLING: {
        s32 diff;
        s16 flr;
        actor_apply_local_vel_xz(roach, 0);
        roach->fall_accel += 2;
        roach->vel_y += roach->fall_accel;
        roach->pos_y += roach->vel_y;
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
            gte_rot_matrix_yxz(&roach->local_rot_x, F5_PTR_GET(roach->rot_mtx_ptr, void));
        }
        flr = sca_query_floor_ceil_y(&roach->pos_x.l, 1, ROACH_FLOOR_QUERY_RANGE, 0);
        if (g_sca_query_ceil_y < flr) {
            flr = g_sca_query_ceil_y;
        }
        if (roach->pos_y >= flr) {
            sndmgr_queue_actor_sfx(1, roach);
            roach->pos_y = flr;
            roach_snap_to_pipe((RoachCrawlWork *)roach);
            parts->wing_l_visible = 0;
            parts->wing_r_visible = 0;
            roach->ai_flags &= ROACH_AI_FLAG_CLEAR_FLYING;
            ((RoachLatchMask *)&g_roach_latch_slot_mask)->mask &= ~(1 << roach->latch_slot);
            roach->state.w = RE2_RTN_MOVE_0;
        }
        break;
    }
    }
}

void roach_select_death_type(RoachDieDispatchWork *roach) {
    if (roach->ai_flags & 4) {
        roach->death_type = 1;
        return;
    }
    roach->death_type = 0;
}

s32 roach_die(RoachDieDispatchWork *roach, s32 skel_data, s32 anim_data) {
    if (roach->hit_weapon_id != INVALID_IDX_U8) {
        roach_spawn_hit_effect(roach, roach->hit_weapon_id);
        roach->hit_weapon_id = BYTE_MASK_U;
        roach_select_death_type(roach);
    }
    return F5_FPTR_GET(k_roach_death_tbl[roach->death_type], RoachDeathStateFn)(roach, skel_data, anim_data);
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

void roach_die_fall(RoachDieFallWork *roach) {
    RoachDieParts *parts = F5_PTR_GET(roach->parts, RoachDieParts);
    s32 diff;
    s16 y;

    switch (roach->routine_2) {
    case ROACH_DIE_FALL_INIT:
        roach->state_timer = 0;
        roach->vel_y = ROACH_DIE_FALL_INIT_VEL_Y;
        roach->routine_2++;
    case ROACH_DIE_FALL_DROP:
        roach->state_timer += 2;
        roach->vel_y += roach->state_timer;
        roach->pos_y += roach->vel_y;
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
            gte_rot_matrix_yxz(&roach->local_rot_x, F5_PTR_GET(roach->rot_mtx_ptr, void));
        }
        y = sca_query_floor_ceil_y(&roach->pos_x, 1, ROACH_FLOOR_QUERY_RANGE, 0);
        if (g_sca_query_ceil_y < y) {
            y = g_sca_query_ceil_y;
        }
        if (y >= ROACH_PIPE_FLOOR_MIN_Y && roach->pos_y >= y) {
            roach->pos_y = y;
            parts->wing_l_visible = 1;
            parts->wing_r_visible = 1;
            roach->vel_y = ROACH_DIE_SLIDE_VEL_Y;
            roach->routine_2++;
        }
        break;
    case ROACH_DIE_FALL_FLAP:
        roach->routine_2 += em_util_step_anim_primary(roach, 4, 0, 0);
    case ROACH_DIE_FALL_SLIDE:
        roach->pos_y += roach->vel_y;
        roach_snap_to_pipe((RoachCrawlWork *)roach);
        if (roach->pos_z == roach->pipe_limit_z) {
            roach->routine_2++;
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

void roach_die_stomp(RoachStompWork *roach) {
    u16 spawn_pos[3];
    u8 step;
    RoachDieParts *parts;

    step = roach->routine_2;
    parts = F5_PTR_GET(roach->parts, RoachDieParts);
    switch (step) {
    case ROACH_STOMP_INIT_FX:
        sndmgr_queue_actor_sfx(2, roach);
        spawn_pos[0] = roach->pos_x.u.lo;
        spawn_pos[1] = roach->pos_y.u.lo;
        spawn_pos[2] = roach->pos_z.u.lo;
        parts->wing_l_visible = 1;
        parts->wing_r_visible = 1;
        esp_spawn_basic(ROACH_ESP_STOMP_SPLAT, 0, &k_gte_identity_mtx, spawn_pos);
        roach->routine_2 += 1;
    case ROACH_STOMP_SQUASH_HOLD:
        roach->anim_frame = 0;
        em_util_step_anim_primary(roach, 4, 0, 0);
        return;
    }
}

void roach_player_grab_update(void *player, s32 skel_data, s32 anim_data, s32 key_held) {
    s32 idx = (((RoachGrabGameState *)g_game_state)->player_char_id == ROACH_PLAYER_ID_SHERRY);
    F5_FPTR_GET(k_roach_pl_grab_tbl[idx], k_roach_pl_grab_tbl_PcFn)(player, skel_data, anim_data, key_held);
}

enum RoachPlayerShakeStep {
    ROACH_PL_SHAKE_INIT  = 0,
    ROACH_PL_SHAKE_ENTER = 1,
    ROACH_PL_SHAKE_LOOP  = 2
};

void roach_player_shake_default(RoachPlayerShakeWork *player, s32 skel_data, s32 anim_data) {
    u8 step;

    step = player->routine_2;
    switch (step) {
    case ROACH_PL_SHAKE_INIT:
        player->anim_state = 0;
        sndmgr_queue_sfx_3d(ROACH_SFX_PL_SHAKE, &player->pos_x);
        player->routine_2 = (u8)(player->routine_2 + 1);

    case ROACH_PL_SHAKE_ENTER:
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), ROACH_ANIM_STEP_SHAKE) != 0) {
            player->anim_state = ROACH_PL_ANIM_SHAKE_LOOP;
            player->routine_2 = (u8)(player->routine_2 + 1);
            return;
        }
        return;
    case ROACH_PL_SHAKE_LOOP:
        skelanim_step_euler_keyframe(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), ROACH_ANIM_STEP_SHAKE);
        break;
    }
}

enum RoachSherryShakeStep {
    ROACH_SHERRY_SHAKE_INIT = 0,
    ROACH_SHERRY_SHAKE_LOOP = 1
};

void roach_player_shake_sherry(RoachPlayerShakeWork *player) {
    u8 step;

    step = player->routine_2;
    switch (step) {
    case ROACH_SHERRY_SHAKE_INIT:
        player->anim_state = ROACH_SHERRY_ANIM_SHAKE;
        sndmgr_queue_sfx_3d(ROACH_SFX_PL_SHAKE, &player->pos_x);
        player->routine_2 = (u8)(player->routine_2 + 1);

    case ROACH_SHERRY_SHAKE_LOOP:
        skelanim_step_euler_keyframe(player, F5_PTR(void, player->extra_anim_hdr), F5_PTR(void, player->extra_anim_bank), ROACH_ANIM_STEP_SHAKE);
        return;
    }
}

void roach_snap_to_pipe(RoachCrawlWork *roach) {
    s16 angle;
    s32 sin_val;

    angle = actor_atan2_xz(ROACH_PIPE_CENTER_Z, -ROACH_PIPE_RADIUS, roach->z.s.lo, roach->y.s.lo);
    roach->pipe_angle = angle;
    roach->z.l = (s32)(((s32)(gte_rcos(angle) * ROACH_PIPE_RADIUS) / FX_ONE) + ROACH_PIPE_CENTER_Z);
    sin_val = -(gte_rsin(roach->pipe_angle) * ROACH_PIPE_RADIUS);
    if (sin_val < 0) {
        sin_val += ANGLE_MASK;
    }
    roach->y.l = (s32)((sin_val >> FX_SHIFT) - ROACH_PIPE_RADIUS);
    roach->local_rot_y = ANGLE_270;
    roach->local_rot_z = (s16)(ANGLE_270 - (u16)roach->pipe_angle);
    gte_rot_matrix_yxz(&roach->local_rot_x, F5_PTR_GET(roach->rot_mtx_ptr, void));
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
    RoachHitFxWork *work = (RoachHitFxWork *)actor;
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
        work->burn_fx_timer = 7;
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
    RoachPlayerPart *parts;

    parts = F5_PTR_GET(((RoachEspWork *)actor)->parts, RoachPlayerPart);
    re2_memset(ofs_vec, 0, 8);
    esp_spawn_basic((bank_id << 24) | (seq_id << 16) | spawn_param, (s32)(actor_rand_u8() << 24) >> 20, parts->world_mtx, ofs_vec);
}

void roach_update_part_flags(RoachPartFlagActor *actor, RoachPartFlagPart *part) {
    u16 rot;

    if (((RoachPartFlagGameState *)g_game_state)->fx_env_flags & 8) {
        part->flags |= ROACH_PART_GORE_FLAG_MASK;
    } else {
        part->flags = 0;
    }
    rot = actor->rot_y;
    part->ang_acc_y = 0;
    part->rot_vel_z = 0;
    part->rot_vel_y = -ROACH_PART_GORE_ROT_VEL_Y;
    part->ang_acc_x = 0;
    part->ang_acc_z = 0;
    part->rot_vel_x = (s16)(rot + ANGLE_180);
}
