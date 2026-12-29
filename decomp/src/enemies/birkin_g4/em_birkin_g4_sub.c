/* enemies/birkin_g4/em_birkin_g4_sub.c (30 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef enum BirkinG4DeathCollapseStep {
    BIRKIN_G4_DEATH_INIT = 0,
    BIRKIN_G4_DEATH_COLLAPSE_ANIM = 1,
    BIRKIN_G4_DEATH_MUTATE_MELT = 2,
    BIRKIN_G4_DEATH_DONE = 3
} BirkinG4DeathCollapseStep;

typedef enum BirkinG4PlHitMaulStep {
    BIRKIN_G4_MAUL_HIT_INIT = 0,
    BIRKIN_G4_MAUL_HIT_GRAB_ALIGN = 1,
    BIRKIN_G4_MAUL_HIT_CHOMP = 2,
    BIRKIN_G4_MAUL_HIT_THROW_START = 3,
    BIRKIN_G4_MAUL_HIT_THROW_SLIDE = 4,
    BIRKIN_G4_MAUL_HIT_RECOVER_START = 5,
    BIRKIN_G4_MAUL_HIT_RECOVER_ANIM = 6
} BirkinG4PlHitMaulStep;

typedef enum BirkinG4PlDeadSlashStep {
    BIRKIN_G4_DEAD_SLASH_INIT = 0,
    BIRKIN_G4_DEAD_SLASH_ANIM = 1,
    BIRKIN_G4_DEAD_SLASH_DONE = 2
} BirkinG4PlDeadSlashStep;

typedef enum BirkinG4PlDeadMaulStep {
    BIRKIN_G4_DEAD_MAUL_INIT = 0,
    BIRKIN_G4_DEAD_MAUL_GRAB_ALIGN = 1,
    BIRKIN_G4_DEAD_MAUL_CHOMP = 2,
    BIRKIN_G4_DEAD_MAUL_THROW_START = 3,
    BIRKIN_G4_DEAD_MAUL_THROW_SLIDE = 4,
    BIRKIN_G4_DEAD_MAUL_SETTLE = 5,
    BIRKIN_G4_DEAD_MAUL_DONE = 6
} BirkinG4PlDeadMaulStep;

typedef enum BirkinG4JawIdleStep {
    BIRKIN_G4_JAW_IDLE_INIT = 0,
    BIRKIN_G4_JAW_IDLE_PULSE_C = 1,
    BIRKIN_G4_JAW_IDLE_PULSE_A = 2,
    BIRKIN_G4_JAW_IDLE_PULSE_B = 3
} BirkinG4JawIdleStep;

typedef enum BirkinG4JawRoarStep {
    BIRKIN_G4_JAW_ROAR_INIT = 0,
    BIRKIN_G4_JAW_ROAR_WIDEN = 1,
    BIRKIN_G4_JAW_ROAR_OPEN_FULL = 2,
    BIRKIN_G4_JAW_ROAR_CHOMP_CLOSE = 3,
    BIRKIN_G4_JAW_ROAR_CHOMP_OPEN = 4,
    BIRKIN_G4_JAW_ROAR_RELAX = 5
} BirkinG4JawRoarStep;

typedef enum BirkinG4JawSlowOpenStep {
    BIRKIN_G4_JAW_SLOW_OPEN_INIT = 0,
    BIRKIN_G4_JAW_SLOW_OPEN_MOVE = 1
} BirkinG4JawSlowOpenStep;

typedef enum BirkinG4JawSnapShutStep {
    BIRKIN_G4_JAW_SNAP_INIT = 0,
    BIRKIN_G4_JAW_SNAP_CLAMP = 1,
    BIRKIN_G4_JAW_SNAP_REBOUND = 2,
    BIRKIN_G4_JAW_SNAP_DONE = 3
} BirkinG4JawSnapShutStep;

typedef enum BirkinG4JawFastOpenStep {
    BIRKIN_G4_JAW_FAST_OPEN_INIT = 0,
    BIRKIN_G4_JAW_FAST_OPEN_MOVE = 1
} BirkinG4JawFastOpenStep;

typedef enum BirkinG4JawCloseStep {
    BIRKIN_G4_JAW_CLOSE_INIT = 0,
    BIRKIN_G4_JAW_CLOSE_MOVE = 1
} BirkinG4JawCloseStep;

typedef enum BirkinG4JawGnashStep {
    BIRKIN_G4_JAW_GNASH_INIT = 0,
    BIRKIN_G4_JAW_GNASH_SWING_POS = 1,
    BIRKIN_G4_JAW_GNASH_SWING_NEG = 2
} BirkinG4JawGnashStep;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad00[0x1C];
    s16 morph_blend;
} SubMat;
typedef struct {
    u32 be_flag;
    u8 pad04[0x34];
    u8 world_mtx[0x14];
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } world_x;
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } world_y;
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } world_z;
    u8 pad58[0xC8];
    SubMat *morph_weights;
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad12A[6];
    s32 stain_rate;
    s32 stain_color;
    u8 pad138[0x40];
} Part;
typedef struct {
    u32 be_flag;
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } routine;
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
    u8 pad34[0x1AC];
    u16 move_speed;
    u8 pad1E2[6];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } anim;
    u8 pad1EC[0xA];
    s16 target_yaw;
    u8 pad1F8[0xE];
    s8 shake_idx;
    s8 shake_timer;
    s32 shadow_slot;
    u8 pad20C[0x28];
    Part *parts;
    u8 pad238[0x24];
    u8 grapple_flag;
    u8 pad25D[0x11];
    u8 hit_part_id;
    u8 invuln_flags;
    u16 boss_flags;
    u8 pad272[8];
    s16 head_scale;
    u8 pad27C[0x1C];
    s32 saved_routine;
    u8 pad29C[0x1A];
    u16 g4_flags;
    u8 pad2B8[4];
    s8 heavy_hit_flag;
} Work;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } pl_pos_x;
        u8 pad1AAC[4];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } pl_pos_z;
    } s18000;
} GameState;
typedef struct {
    s16 a[8];
} BirkinG4CollapseTbl;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} BirkinG4MaulVec3s;
typedef struct {
    u32 be_flag;
    union {
        u32 w;
        struct {
            u8 r_no_0;
            u8 r_no_1;
            u8 r_no_2;
            u8 r_no_3;
        } b;
    } st;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x13C];
    s32 alt_anim_table;
    u8 pad1A8[0x38];
    s16 move_speed;
    u8 pad1E2[0x6];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim;
    u8 pad1EC[0xA];
    s16 target_yaw;
    u8 pad1F8[0x8];
    s16 target_x;
    u8 pad202[0x2];
    s16 target_z;
    u8 pad206[0xE];
    u32 *anim_event_flags;
    s32 alt_anim_data;
    u8 pad21C[0x18];
    u8 *parts;
    u8 pad238[0x24];
    u8 grapple_flag;
    u8 pad25D[0x12];
    u8 invuln_flags;
} BirkinG4MaulActor;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_flags;
    u8 pad1[0x19AE6 - 0x19A60];
    s16 pl_rot_y;
} BirkinG4MaulGameView;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} BirkinG4SlashVec3s;
typedef struct {
    s16 val;
    s16 pad_a;
} BirkinG4WeightElem;
typedef struct {
    u32 flags;
    u8 pad_a[4];
    u8 local_mtx[0x14];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } local_tx;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } local_ty;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } local_tz;
    u8 pad_b[0x10];
    u8 world_mtx[0x20];
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
    u8 pad_c[6];
    void *parent_mtx;
    u8 pad_d[0xB8];
    BirkinG4WeightElem *aim_weights;
    u8 pad_e[8];
    void *parent_part;
    s32 stain_rate;
    s32 stain_color;
    u8 pad_f[0x40];
} BirkinG4ModelPart;
typedef struct {
    u32 flags;
    union {
        u32 word;
        struct {
            u8 main_state;
            u8 sub_state;
            u8 phase;
            u8 step;
        } bytes;
    } state;
    u8 pad_a[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_b[0x32];
    union {
        s16 s;
        u16 u;
    } yaw;
    u8 pad_c[0x13C];
    s32 alt_anim_table;
    u8 pad_d[0x40];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 frame;
            u8 blend;
            u8 mode;
        } bytes;
    } anim;
    u8 pad_e[0xA];
    union {
        s16 s;
        u16 u;
    } target_yaw;
    u8 pad_f[8];
    s16 target_x;
    u8 pad_g[2];
    s16 target_z;
    u8 pad_h[0xE];
    u32 *anim_event_flags;
    s32 alt_anim_data;
    u8 pad_i[0x18];
    BirkinG4ModelPart *parts;
    u8 pad_j[0x24];
    u8 grapple_flag;
    u8 pad_k[0x12];
    u8 invuln_flags;
} BirkinG4PlayerDeadActor;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A5C];
        u32 game_flags;
        u8 pad1A60[0x1D40 - 0x1A60];
        BirkinG4PlayerDeadActor *player_actor;
    } s18000;
} BirkinG4SlashGameView;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} BirkinG4DeadMaulVec3s;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A5C];
        u32 game_flags;
        u8 pad1A60[0x1AE6 - 0x1A60];
        u16 pl_rot_y;
    } s18000;
} BirkinG4DeadMaulGameView;
typedef struct {
    u8 pad00[8];
    MATRIX mat;
    u8 pad28[0x24];
    s32 world_x;
    s32 pad50;
    s32 world_z;
    u8 pad58[0x120];
} BirkinG4ClawPart;
typedef struct {
    u8 pad00[0x14];
    MATRIX root_mtx;
    u8 pad34[0x30];
    u8 rot_vec[0x17C];
    s16 move_speed;
    u8 pad1E2[0x52];
    BirkinG4ClawPart *parts;
} BirkinG4ClawActor;
typedef struct {
    u8 pad0[0x10];
    s16 jaw_weight_a;
    u8 pad12[2];
    s16 jaw_weight_b;
    u8 pad16[2];
    s16 jaw_weight_c;
} PartSub;
typedef struct {
    u8 pad0[0x120];
    PartSub *morph_weights;
} BirkinG4RoarJawPart;
typedef struct {
    u8 pad0[0x2C4];
    u8 jaw_state;
    u8 jaw_substate;
    s16 jaw_speed;
    s16 jaw_target;
    s8 jaw_repeat_cnt;
} EnemyWork;
typedef struct {
    s16 weight;
    s16 pad;
} BirkinG4JawWeight;
typedef struct {
    u8 pad0[0x120];
    BirkinG4JawWeight *morph_weights;
} Work2;
typedef struct {
    u8 pad0[0x2C4];
    s8 jaw_state;
    u8 jaw_substate;
    s16 jaw_speed;
    s16 jaw_target;
    u8 pad2CA[6];
    u8 jaw_bone_a;
    u8 jaw_bone_b;
} BirkinG4JawSlowOpenActor;
typedef struct {
    s16 x;
    s16 y;
} Pair;
typedef struct {
    u8 pad00[0x120];
    Pair *morph_weights;
} BirkinG4JawSubPart;
typedef struct {
    u8 pad00[0x2C4];
    s8 jaw_state;
    u8 jaw_substate;
    s16 jaw_speed;
    s16 jaw_target;
    u8 pad2CA[6];
    u8 jaw_bone_a;
    u8 jaw_bone_b;
} BirkinG4JawFastOpenActor;
typedef struct {
    u8 pad00[0x2C4];
    s8 jaw_state;
    u8 jaw_substate;
    u16 jaw_speed;
    u8 pad2C8[8];
    u8 jaw_bone_a;
    u8 jaw_bone_b;
} BirkinG4JawCloseActor;
typedef struct {
    s16 val;
    s16 pad;
} BirkinG4GnashWeight;
typedef struct {
    u8 pad00[0x120];
    BirkinG4GnashWeight *morph_weights;
} BirkinG4GnashJawPart;
typedef struct {
    u8 pad00[0x2C3];
    u8 jaw_cycle_cnt;
    u8 pad2C4;
    u8 jaw_substate;
    s16 jaw_speed;
    s16 jaw_target;
    s8 jaw_repeat_cnt;
    s8 jaw_decel_flag;
    u8 pad2CC[4];
    u8 jaw_bone_a;
    u8 jaw_bone_b;
} BirkinG4JawGnashActor;
typedef struct { s16 x, y, z, pad; } BirkinG4HeadAimVec3s;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
    u8 pad68[0x142];
    u16 status_flags;
    u8 pad1AC[0x88];
    BirkinG4ModelPart *parts;
    u8 pad238[0x18];
    void *aim_target;
} BirkinG4HeadAimActor;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} BirkinG4LaunchVec3s;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} BirkinG4LaunchMtx;
typedef struct {
    u8 pad[0x178];
} BirkinG4EyePart;
typedef struct {
    u8 pad00[0x234];
    BirkinG4EyePart *parts;
} BirkinG4EyeActor;
typedef struct {
    s8 uv_x;
    s8 uv_y;
    s8 target_x;
    s8 target_y;
    union {
        s16 w;
        struct {
            s8 hi;
            u8 lo;
        } b;
    } vel_x;
    union {
        s16 w;
        struct {
            s8 hi;
            u8 lo;
        } b;
    } vel_y;
    s16 accel_x;
    s16 accel_y;
    u8 pad0C[0x8];
    u8 part_idx;
    s8 max_x;
    s8 min_x;
    s8 max_y;
    s8 min_y;
    u8 pad19[0x3];
} BirkinG4EyeUvState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} BirkinG4LeapVec3s;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    s16 x;
    s16 z;
} Pair16;
typedef struct {
    u8 pad00[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
} BirkinG4LeapActor;
typedef struct {
    u8 pad00[0x19AA8];
    s32 pl_pos_x;
    s32 pl_pos_y;
    s32 pl_pos_z;
} GState;
typedef struct {
    s16 x;
    s16 z;
} Point2s;
typedef struct {
    u8 pad0[0x1AA8];
    s32 pl_pos_x;
    s32 pad1;
    s32 pl_pos_z;
} BirkinG4JumpGameHiView;

typedef struct {
    u8 pad0[5];
    u8 sub_state;
} BirkinG4SubStateHdr;
typedef struct {
    u8 pad0[0x66];
    u16 rot_y;
    u16 rot_z;
    u16 rot_pad;
} BirkinG4YawActor;
typedef struct {
    u8 pad0[0x1AA];
    u16 status_flags;
    u8 pad1AC[0x117];
    u8 jaw_phase;
    u8 jaw_state;
    u8 jaw_substate;
    s16 jaw_speed;
} BirkinG4JawIdleActor;
typedef struct {
    u8 pad0[0x1E0];
    s16 vel[3];
} BirkinG4LaunchActor;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    u8 pad2C[0x28A];
    u16 g4_flags;
} BirkinG4JumpActor;
typedef void (*BirkinG4StateFn)();

extern s32 k_gte_identity_mtx;
extern BirkinG4CollapseTbl k_birkin_g4_death_collapse_params;
extern u32 g_birkin_g4_death_shadow_color;
extern BirkinG4StateFn k_birkin_g4_attack_pl_hit_tbl;
extern BirkinG4StateFn k_birkin_g4_pl_dead_tbl;
extern BirkinG4StateFn k_birkin_g4_jaw_state_tbl;
extern s8 k_birkin_g4_jaw_pulse_curve[];
extern u16 k_birkin_g4_jaw_open_amp_tbl[];
extern s32 g_player_actor;
extern s32 k_birkin_g4_head_aim_weights[];
extern s32 g_birkin_g4_skin_joint_0;
extern s32 g_em_eyeball_tex_slot;
extern Pair16 k_birkin_g4_leap_probe_ofs_tbl[];
extern BirkinG4JumpGameHiView g_game_state_hi;
extern Point2s k_birkin_g4_crate_jump_nodes[];
extern u8 g_birkin_g4_valid_jump_node_cnt;
extern u8 g_birkin_g4_valid_jump_node_ids[];
extern Point2s k_birkin_g4_evade_hop_nodes[];
extern u8 g_birkin_g4_nearest_evade_node;

extern void shadow_set_slot_color(s32, s32);
extern void morph_anim_eval_bones_only(Work *, Part *);
extern void sndmgr_queue_actor_sfx(s32, Work *);
extern void birkin_g4_ai_dispatch(Work *, s32, s32);
extern void birkin_g4_fx_flame_hit(Work *);
extern void birkin_g4_fx_acid_hit(Work *);
extern void birkin_g4_fx_grenade_hit(Work *);
extern void birkin_g4_fx_heavy_explosive_hit(Work *);
extern void birkin_g4_fx_rocket_hit(Work *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void ik_calc_head_yaw_offset(void *, s32, u16 *);
extern s32 skin_alloc_joint_blend_bufs();
extern s32 skin_blend_joint_vertices();
extern s32 skin_submit_scaled_part_dl();
extern void actor_scroll_part_tex_uv(BirkinG4EyePart *, s16, s16, s32);
extern void gte_apply_matrix_asm(MATRIX *, BirkinG4LeapVec3s *, VECTOR *);
extern s32 sca_check_actor_collision(VECTOR *, s32, s32, s32);
extern s32 actor_calc_turn_step_xz();
extern void actor_apply_grapple_offset(void *, s32, s32, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern s32 actor_atan2_xz(s16, s16, s16, s16);
extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
extern u32 actor_rand_u8(void);
extern void actor_turn_toward_yaw(void *, s32, s32);
extern void esp_spawn_basic(s32, s32, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern s32 gte_sqrt_u32(s32);
extern void morph_anim_eval_part_and_bones(void *, void *);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void sndmgr_play_footstep_sfx(s32, s32, void *);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern BirkinG4EyeUvState g_birkin_g4_eye_uv_states[];
extern u8 g_game_state[];
void birkin_g4_set_eye_target(u8 eye_idx, s32 target_x, s32 target_y);

void birkin_g4_death_collapse(Work *actor, s32 skel_data, s32 anim_data) {

    BirkinG4CollapseTbl tbl;
    SVECTOR sv0;
    SVECTOR sv1;
    MATRIX mat;
    Part *p;

    tbl = k_birkin_g4_death_collapse_params;

    actor->g4_flags |= 0x40;
    switch (actor->routine.b.b2) {
    case BIRKIN_G4_DEATH_INIT:
        {
            s32 ang;
            p = &actor->parts[10];
            ang = actor_atan2_xz(actor->pos_x.h.lo, actor->pos_z.h.lo, ((GameState *)g_game_state)->s18000.pl_pos_x.h.lo, ((GameState *)g_game_state)->s18000.pl_pos_z.h.lo);
            sv0.vx = 0;
            sv0.vy = ang;
            sv0.vz = 0;
            gte_rot_matrix_yxz(&sv0, &mat);
            sv0.vx = 0xC8;
            sv0.vy = -0xC8;
            sv1.vx = actor->move_speed * 4 + 0x12C;
            sv1.vy = 0;
            sv1.vz = 0;
            if ((actor->hit_part_id % 3) == 0) {
                sv0.vx = 0x96;
                sv0.vy = 0x320;
                sv1.vx = actor->move_speed * 2 + 0x96;
                sv1.vy = 0x2BC;
            }
            gte_apply_matrix_sv_asm(&mat, &sv0, &sv0);
            sv0.vx += p->world_x.h.lo;
            sv0.vy += p->world_y.h.lo;
            sv0.vz += p->world_z.h.lo;
            gte_apply_matrix_sv_asm(&mat, &sv1, &sv1);
            sv1.vx += p->world_x.h.lo;
            sv1.vy += p->world_y.h.lo;
            sv1.vz += p->world_z.h.lo;
            if (actor->routine.b.b1 != 0x10 && actor->routine.b.b1 != 0xC) {
                esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sv0);
                sv0.vy -= (u8)(actor_rand_u8() & 0x3F) - 0x40;
                esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &sv0);
                esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &sv1);
                sv0.vy -= (u8)(actor_rand_u8() & 0x3F) - 0x40;
                esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &sv1);
                if (actor->routine.b.b1 != 1) {
                    sndmgr_queue_actor_sfx(0xD, actor);
                }
            }
            if (actor->routine.b.b1 == 5 || actor->routine.b.b1 == 6) {
                actor->heavy_hit_flag = 1;
            }
            if (actor->hit_part_id < 3) {
                if (actor->routine.b.b1 == 9) {
                    birkin_g4_fx_grenade_hit(actor);
                }
                if (actor->routine.b.b1 == 0x11) {
                    birkin_g4_fx_heavy_explosive_hit(actor);
                }
                if (actor->routine.b.b1 == 0xA) {
                    birkin_g4_fx_flame_hit(actor);
                }
                if (actor->routine.b.b1 == 0xB) {
                    birkin_g4_fx_acid_hit(actor);
                }
            }
            if (actor->routine.b.b1 == 0xE) {
                birkin_g4_fx_rocket_hit(actor);
            }
            if (actor->g4_flags & 0x80) {
                actor->routine.w = actor->saved_routine;
                birkin_g4_ai_dispatch(actor, skel_data, anim_data);
                actor->g4_flags |= 0x100;
                return;
            }
            actor->anim.w = 0x11000700;
            actor->routine.b.b2 = 1;
            actor->boss_flags |= 4;
            actor->invuln_flags |= 0x80;
            g_birkin_g4_death_shadow_color = 0x80808000;
            actor->g4_flags |= 0x1000;
            actor->grapple_flag |= 2;
            actor->be_flag |= 2;
            p = &actor->parts[0]; p->be_flag |= 0x400; p->scale_x = 0x1000; p->scale_y = 0x1000; p->scale_z = 0x1000;
            p = &actor->parts[9]; p->be_flag |= 0x400; p->scale_x = 0x1000; p->scale_y = 0x1000; p->scale_z = 0x1000;
            p = &actor->parts[5]; p->be_flag |= 0x400; p->scale_x = 0x1000; p->scale_y = 0x1000; p->scale_z = 0x1000;
            p = &actor->parts[6]; p->be_flag |= 0x400; p->scale_x = 0x1000; p->scale_y = 0x1000; p->scale_z = 0x1000;
            p = &actor->parts[7]; p->be_flag |= 0x400; p->scale_x = 0x1000; p->scale_y = 0x1000; p->scale_z = 0x1000;
            p = &actor->parts[1]; p->be_flag |= 0x400; p->scale_x = 0x1000; p->scale_y = 0x1000; p->scale_z = 0x1000;
            p = &actor->parts[2]; p->be_flag |= 0x400; p->scale_x = 0x1000; p->scale_y = 0x1000; p->scale_z = 0x1000;
            p = &actor->parts[3]; p->be_flag |= 0x400; p->scale_x = 0x1000; p->scale_y = 0x1000; p->scale_z = 0x1000;
        }
    case BIRKIN_G4_DEATH_COLLAPSE_ANIM:
        if ((u32)(actor->anim.b.b1 - 0xB) < 0x4FU) {
            Part *p = actor->parts;
            sv1.vx = 0x39D - ((actor_rand_u8() & 0xFF) * 2);
            sv1.vy = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
            sv1.vz = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x13E8), (actor_rand_u8() & 0xFF) * 0x10, p[10].world_mtx, &sv1);
            sv1.vx = 0x39D - ((actor_rand_u8() & 0xFF) * 2);
            sv1.vy = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
            sv1.vz = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0xC18), (actor_rand_u8() & 0xFF) * 0x10, p[10].world_mtx, &sv1);
        }
        {
            u32 f = actor->anim.b.b1;
            if (f >= 0x5B && !(f & 3)) {
                Part *p = actor->parts;
                sv1.vx = 0x39D - ((actor_rand_u8() & 0xFF) * 2);
                sv1.vy = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
                sv1.vz = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1000), (actor_rand_u8() & 0xFF) * 0x10, p[10].world_mtx, &sv1);
                sv1.vx = 0x39D - ((actor_rand_u8() & 0xFF) * 2);
                sv1.vy = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
                sv1.vz = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x830), (actor_rand_u8() & 0xFF) * 0x10, p[10].world_mtx, &sv1);
                f = actor->anim.b.b1;
            }
            if ((u32)(f - 6) < 0x1DU || (u32)(f - 0x3D) < 0x1DU) {
            Part *p = actor->parts;
            sv1.vx = 0x12C;
            sv1.vy = 0x19E - (actor_rand_u8() & 0xFF);
            sv1.vz = 0x40 - (actor_rand_u8() & 0xFF);
            esp_spawn_basic((((actor_rand_u8() & 1) + 0x10) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x17D0), (actor_rand_u8() & 0xFF) * 0x10, p[26].world_mtx, &sv1);
        }
        }
        if (actor->anim.b.b1 >= 6 && !(actor->anim.b.b1 & 3)) {
            Part *p = actor->parts;
            sv1.vx = 0xC8;
            sv1.vy = 0x19E - (actor_rand_u8() & 0xFF);
            sv1.vz = 0x40 - (actor_rand_u8() & 0xFF);
            esp_spawn_basic((((actor_rand_u8() & 1) + 0x10) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1000), (actor_rand_u8() & 0xFF) * 0x10, p[26].world_mtx, &sv1);
        }
        if (actor->anim.b.b1 == 0x32) {
            p = &actor->parts[10];
            p->be_flag |= 0x80;
            p->stain_rate = 0x30;
            p->stain_color = 0x202020;
        }
        if (skelanim_step_euler_keyframe(actor, skel_data, anim_data, 0x200) != 0) {
            actor->routine.b.b2 = 2;
            actor->head_scale = 0x1000;
            actor->shake_idx = 0;
            actor->shake_timer = (actor_rand_u8() & 0x1F) + 0xA;
            actor->anim.w = 0x1C000700;
            actor->target_yaw = 0;
        }
        if (actor->anim.b.b1 >= 0x3D) {
            p = &actor->parts[10];
            p->morph_weights->morph_blend += 4;
            actor->head_scale -= 4;
            if (actor->head_scale < 0x800) {
                actor->head_scale = 0x800;
            }
            if (p->morph_weights->morph_blend >= 0x801) {
                p->morph_weights->morph_blend = 0x800;
            }
            morph_anim_eval_part_and_bones(actor, p);
            morph_anim_eval_bones_only(actor, p);
        }
        break;
    case BIRKIN_G4_DEATH_MUTATE_MELT:
        {
            g_birkin_g4_death_shadow_color += 0x00010100;
            g_birkin_g4_death_shadow_color -= 0x01000000;
            if ((g_birkin_g4_death_shadow_color & 0xFF0000) > 0xBF0000U) {
                g_birkin_g4_death_shadow_color = (g_birkin_g4_death_shadow_color & 0xFF0000FF) | 0xBFBF00;
            }
            if ((g_birkin_g4_death_shadow_color & 0xFF000000) <= 0x0FFFFFFFU) {
                g_birkin_g4_death_shadow_color = (g_birkin_g4_death_shadow_color & 0xFFFFFF) | 0x10000000;
            }
            shadow_set_slot_color(actor->shadow_slot, g_birkin_g4_death_shadow_color);
            p = &actor->parts[0];
            if (p->scale_x >= 0x81) {
                p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &actor->parts[9]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &actor->parts[5]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &actor->parts[6]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &actor->parts[7]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &actor->parts[1]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &actor->parts[2]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &actor->parts[3]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
            }
            if (!(actor->target_yaw & 7)) {
                Part *p2 = actor->parts;
                sv1.vx = 0x39D - ((actor_rand_u8() & 0xFF) * 2);
                sv1.vy = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
                sv1.vz = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1000), (actor_rand_u8() & 0xFF) * 0x10, p2[10].world_mtx, &sv1);
                sv1.vx = 0x145 - ((actor_rand_u8() & 0xFF) * 2);
                sv1.vy = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
                sv1.vz = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1000), (actor_rand_u8() & 0xFF) * 0x10, p2[10].world_mtx, &sv1);
            }
            if (actor->target_yaw < 0x1E && !(actor->target_yaw & 3)) {
                Part *p2 = actor->parts;
                sv1.vx = 0xC8;
                sv1.vy = 0x16C - (actor_rand_u8() & 0xFF);
                sv1.vz = 0x40 - (actor_rand_u8() & 0xFF);
                esp_spawn_basic((((actor_rand_u8() & 1) + 0x10) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1000), (actor_rand_u8() & 0xFF) * 0x10, p2[26].world_mtx, &sv1);
            }
            actor->target_yaw++;
            skelanim_step_euler_keyframe(actor, skel_data, anim_data, 0x200);
            p = &actor->parts[10];
            p->morph_weights->morph_blend += 2;
            if (actor->head_scale < 0x1000) {
                actor->head_scale += 0x10;
            }
            if (actor->shake_timer == 0) {
                p->morph_weights->morph_blend += tbl.a[actor->shake_idx] * 2;
                if (++actor->shake_idx >= 8) {
                    actor->shake_idx = 0;
                    actor->shake_timer = (actor_rand_u8() & 0x1F) + 0xA;
                }
            } else {
                actor->shake_timer--;
            }
            if (p->morph_weights->morph_blend >= 0x13E9) {
                actor->routine.b.b2 = 3;
                actor->g4_flags |= 0x800;
                birkin_g4_set_eye_target(0, 5, 0);
                birkin_g4_set_eye_target(1, 0, 4);
                birkin_g4_set_eye_target(2, 7, -7);
            }
            morph_anim_eval_part_and_bones(actor, p);
            morph_anim_eval_bones_only(actor, p);
        }
        break;
    case BIRKIN_G4_DEATH_DONE:
        actor->anim.b.b1 = 1;
        break;
    }
}

void birkin_g4_attack_dispatch(BirkinG4SubStateHdr *actor) {
    (&k_birkin_g4_attack_pl_hit_tbl)[actor->sub_state]();
}

void birkin_g4_attack_noop(void) {

}

void birkin_g4_corpse_noop(void) {

}

void birkin_g4_player_hit_dispatch(BirkinG4SubStateHdr *actor) {
    (&k_birkin_g4_attack_pl_hit_tbl)[actor->sub_state]();
}

void birkin_g4_player_hit_maul(BirkinG4MaulActor *player, s32 skel_data, s32 anim_data) {

    BirkinG4MaulVec3s vec;

    switch (player->st.b.r_no_2) {
    case BIRKIN_G4_MAUL_HIT_INIT:
        player->anim.w = 0x01000700;
        player->st.b.r_no_2 = 1;
        ((BirkinG4MaulGameView *)g_game_state)->game_flags |= 0x40;
        player->grapple_flag = 1;
        player->invuln_flags |= 0x80;
    case BIRKIN_G4_MAUL_HIT_GRAB_ALIGN:
        player->pos_x += (player->target_x - player->pos_x) >> 1;
        player->pos_z += (player->target_z - player->pos_z) >> 1;
        actor_turn_toward_yaw(player, player->target_yaw, 0x100);
        skelanim_step_euler_keyframe(player, skel_data, anim_data, 0x200);
        if (player->anim.b.b1 == 8) {
            player->st.b.r_no_2 = 2;
            player->rot_y = player->target_yaw;
            sndmgr_queue_sfx_3d(0x04010001, &player->pos_x);
        }
        break;
    case BIRKIN_G4_MAUL_HIT_CHOMP:
        ((BirkinG4MaulGameView *)g_game_state)->pl_rot_y += 0x800;
        actor_apply_grapple_offset(player, skel_data, anim_data, 0);
        ((BirkinG4MaulGameView *)g_game_state)->pl_rot_y -= 0x800;
        if (skelanim_step_euler_keyframe(player, skel_data, anim_data, 0x200)) {
            player->st.b.r_no_2 = 3;
        }
        break;
    case BIRKIN_G4_MAUL_HIT_THROW_START:
        player->anim.w = 0x02000000;
        player->st.b.r_no_2 = 4;
        player->rot_y += 0x12C;
        player->be_flag &= ~8;
    case BIRKIN_G4_MAUL_HIT_THROW_SLIDE:
        if (player->anim.b.b1 < 10) {
            u8 *p;
            vec.vx = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            vec.vy = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            vec.vz = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            p = player->parts;
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) << 1) + 0x830), player->rot_y, p + 0x38, &vec);
        }
        actor_extract_anim_root_delta(player, skel_data, anim_data, 0);
        player->move_speed += player->move_speed >> 1;
        player->st.b.r_no_2 += skelanim_step_euler_keyframe(player, skel_data, anim_data, 0x400);
        actor_apply_local_vel_xz(player, 0x800);
        if (player->anim.b.b1 == 3) {
            sndmgr_queue_sfx_3d(0x04020001, &player->pos_x);
        }
        if (*player->anim_event_flags & 0x10000) {
            sndmgr_play_footstep_sfx(2, 0, player);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(6, 0xFA, 0);
        }
        break;
    case BIRKIN_G4_MAUL_HIT_RECOVER_START:
        player->st.b.r_no_2 = 6;
        player->anim.w = 0x06000700;
    case BIRKIN_G4_MAUL_HIT_RECOVER_ANIM:
        if (skelanim_step_euler_keyframe(player, player->alt_anim_table, player->alt_anim_data, 0x10200)) {
            player->st.w = 0x01000000;
            player->grapple_flag = 0;
            player->invuln_flags &= 0x7F;
            ((BirkinG4MaulGameView *)g_game_state)->game_flags &= ~0x40;
        }
        break;
    }
}

void birkin_g4_player_hit_unused_noop(void) {

}

void birkin_g4_player_dead_dispatch(BirkinG4SubStateHdr *actor) {
    (&k_birkin_g4_pl_dead_tbl)[actor->sub_state]();
}

void birkin_g4_player_dead_slash(BirkinG4PlayerDeadActor *player, s32 skel_data, s32 anim_data) {

    BirkinG4SlashVec3s sv;
    BirkinG4ModelPart *p;

    switch (player->state.bytes.phase) {
    case BIRKIN_G4_DEAD_SLASH_INIT:
        player->anim.word = 0x700;
        player->state.bytes.phase = 1;
        ((BirkinG4SlashGameView *)g_game_state)->s18000.game_flags |= 0x40;
        player->grapple_flag = 1;
        player->invuln_flags |= 0x80;
        if (player->state.bytes.sub_state == 0) {
            BirkinG4ModelPart *p3;
            p = &player->parts[8];
            sv.vx = p->local_tx.h.lo;
            sv.vy = p->local_ty.h.lo;
            sv.vz = p->local_tz.h.lo;
            p = player->parts;
            esp_spawn_basic(0x1F40, player->yaw.s, p->world_mtx, &sv);
            esp_spawn_basic(0x21F40, player->yaw.s, p->world_mtx, &sv);
            esp_spawn_basic(0x21F40, (s16)(player->yaw.s + 0x800), p->world_mtx, &sv);
            p->stain_rate = 0x40;
            p->stain_color = 0x30;
            p->flags |= 0x80;
            p3 = &((BirkinG4SlashGameView *)g_game_state)->s18000.player_actor->parts[0x12 - player->state.bytes.sub_state * 5];
            p = &player->parts[8];
            p->flags |= 0x4000;
            p->parent_mtx = p3->world_mtx;
            p->parent_part = p3;
            p->local_tx.w = 0;
            p->local_ty.w = 0x258;
            p->local_tz.w = 0x12C - player->state.bytes.sub_state * 0x258;
        } else {
            BirkinG4ModelPart *base = player->parts;
            void *p0 = base[1].world_mtx;
            sv.vx = 0;
            sv.vy = -0x12C;
            sv.vz = 0;
            p = &base[1];
            esp_spawn_basic(0x1F40, player->yaw.s, p0, &sv);
            esp_spawn_basic(0x21F40, player->yaw.s, p0, NULL);
            esp_spawn_basic(0x21F40, (s16)(player->yaw.s + 0x800), p0, NULL);
            base[1].flags |= 0x80;
            p->stain_rate = 0x40;
            p->stain_color = 0x30;
            esp_spawn_basic(0x1F40, player->yaw.s, player->parts[8].world_mtx, NULL);
            esp_spawn_basic(0x1F40, player->yaw.s, player->parts[9].world_mtx, NULL);
            esp_spawn_basic(0x1F40, player->yaw.s, player->parts[12].world_mtx, NULL);
        }
        pad_rumble_add_small(2, 0);
        pad_rumble_add_small(6, 0xA);
        pad_rumble_add_small(0xA, 0x17);
        pad_rumble_add_small(6, 0x28);
        pad_rumble_add_large(0x1E, 0xFA, 0);
        pad_rumble_add_ramp(0x78, 0xFA, 0, 0x1E);
        pad_rumble_add_small(3, 0x48);
        pad_rumble_add_large(8, 0xFA, 0x48);
        /* fallthrough */
    case BIRKIN_G4_DEAD_SLASH_ANIM:
        if (player->state.bytes.sub_state == 0) {
            if (player->anim.bytes.frame < 0x3C && (player->anim.bytes.frame & 1)) {
                BirkinG4ModelPart *base = player->parts;
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x7D0), 0, base[8].world_mtx, NULL);
                sv.vx = 0;
                sv.vy = -0x258;
                sv.vz = 0;
                p = player->parts;
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x7D0), player->yaw.s, p->world_mtx, &sv);
            }
        } else {
            if (player->anim.bytes.frame < 0x3C && (player->anim.bytes.frame & 1)) {
                BirkinG4ModelPart *base = player->parts;
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0xFA0), player->yaw.s, base[1].world_mtx, NULL);
            }
        }
        actor_extract_anim_root_delta(player, skel_data, anim_data, 0);
        if (skelanim_step_euler_keyframe(player, skel_data, anim_data, 0x200) != 0) {
            player->state.bytes.phase = 2;
        }
        actor_apply_local_vel_xz(player, 0);
        break;
    case BIRKIN_G4_DEAD_SLASH_DONE:
        break;
    }
}

void birkin_g4_player_dead_maul(BirkinG4PlayerDeadActor *player, s32 skel_data, s32 anim_data) {

    BirkinG4DeadMaulVec3s sv;
    BirkinG4ModelPart *p;

    switch (player->state.bytes.phase) {
    case BIRKIN_G4_DEAD_MAUL_INIT:
        player->anim.word = 0x01000700;
        player->state.bytes.phase = 1;
        ((BirkinG4DeadMaulGameView *)g_game_state)->s18000.game_flags |= 0x40;
        player->grapple_flag = 1;
        player->invuln_flags |= 0x80;
        sndmgr_queue_sfx_3d(0x04010001, &player->pos_x);
        player->flags |= 2;
        pad_rumble_add_large(0x1E, 0x78, 5);
        /* fallthrough */
    case BIRKIN_G4_DEAD_MAUL_GRAB_ALIGN:
        player->pos_x += (player->target_x - player->pos_x) >> 1;
        player->pos_z += (player->target_z - player->pos_z) >> 1;
        actor_turn_toward_yaw(player, player->target_yaw.s, 0x100);
        skelanim_step_euler_keyframe(player, skel_data, anim_data, 0x200);
        if (player->anim.bytes.frame == 8) {
            player->state.bytes.phase = 2;
            player->yaw.u = player->target_yaw.u;
            sndmgr_queue_sfx_3d(0x04010001, &player->pos_x);
        }
        break;
    case BIRKIN_G4_DEAD_MAUL_CHOMP:
        ((BirkinG4DeadMaulGameView *)g_game_state)->s18000.pl_rot_y += 0x800;
        actor_apply_grapple_offset(player, skel_data, anim_data, 0);
        ((BirkinG4DeadMaulGameView *)g_game_state)->s18000.pl_rot_y -= 0x800;
        if (skelanim_step_euler_keyframe(player, skel_data, anim_data, 0x200) != 0) {
            player->state.bytes.phase = 3;
        }
        if (player->anim.bytes.frame == 0x1E) {
            sndmgr_queue_sfx_3d(0x04000001, &player->pos_x);
            p = &player->parts[0];
            p->stain_rate = 0x30;
            p->stain_color = 0x202020;
            p->flags |= 0x80;
            p = &player->parts[1];
            p->flags |= 0x80;
            p->stain_rate = 0x30;
            p->stain_color = 0x202020;
            p = &player->parts[2];
            p->flags |= 0x80;
            p->stain_rate = 0x30;
            p->stain_color = 0x202020;
            p = &player->parts[5];
            p->flags |= 0x80;
            p->stain_rate = 0x30;
            p->stain_color = 0x202020;
            p = &player->parts[8];
            p->flags |= 0x80;
            p->stain_rate = 0x30;
            p->stain_color = 0x202020;
            p = &player->parts[9];
            p->flags |= 0x80;
            p->stain_rate = 0x30;
            p->stain_color = 0x202020;
            p = &player->parts[12];
            p->flags |= 0x80;
            p->stain_rate = 0x30;
            p->stain_color = 0x202020;
        }
        break;
    case BIRKIN_G4_DEAD_MAUL_THROW_START:
        player->anim.word = 0x02000000;
        player->state.bytes.phase = 4;
        player->yaw.u += 0x64;
        player->flags &= ~8;
        /* fallthrough */
    case BIRKIN_G4_DEAD_MAUL_THROW_SLIDE:
        if (player->anim.bytes.frame < 0xA) {
            sv.vx = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
            sv.vy = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
            sv.vz = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
            p = player->parts;
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 2) + 0x830), player->yaw.s, p->world_mtx, &sv);
        }
        if (player->anim.bytes.frame == 3) {
            sndmgr_queue_sfx_3d(0x04020001, &player->pos_x);
        }
        if (*player->anim_event_flags & 0x10000) {
            sndmgr_play_footstep_sfx(2, 0, player);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(6, 0xFA, 0);
        }
        actor_extract_anim_root_delta(player, skel_data, anim_data, 0);
        skelanim_step_euler_keyframe(player, skel_data, anim_data, 0x400);
        actor_apply_local_vel_xz(player, 0x800);
        if (player->anim.bytes.frame == 0x23) {
            player->state.bytes.phase = 5;
            player->anim.word = 0x02550F00;
            pad_rumble_add_small(5, 0);
            pad_rumble_add_large(5, 0x78, 0);
            pad_rumble_add_ramp(0x3C, 0xFA, 0, 5);
        }
        break;
    case BIRKIN_G4_DEAD_MAUL_SETTLE:
        player->state.bytes.phase += skelanim_step_euler_keyframe(player, player->alt_anim_table, player->alt_anim_data, 0x100);
        break;
    case BIRKIN_G4_DEAD_MAUL_DONE:
        break;
    }
}

s32 birkin_g4_calc_wall_kick_yaw(BirkinG4YawActor *actor, s16 wall_axis) {
    s32 a = (~wall_axis & 1) << 10;
    u32 h = actor->rot_y;
    s32 b = a;

    if (((u32)actor << 1) & 1U) {
        a = 1;
        b = 2;
        actor->rot_z = h;
        actor->rot_pad = h;
        h = 3;
    }
    if (((u32)actor << 2) & 1U) {
        return h;
    }
    a = a - h;
    a = a + 0x400;
    a = a & 0xFFF;
    a = (u32)a < 0x800U;
    if (a) {
        return b;
    }
    return b | 0x800;
}

void birkin_g4_get_right_claw_mtx(BirkinG4ClawActor *actor, void *out_mtx) {

    BirkinG4ClawPart *parts;
    MATRIX *root_mtx;

    root_mtx = &actor->root_mtx;
    gte_rot_matrix_yxz(actor->rot_vec, root_mtx);
    parts = actor->parts;
    gte_comp_matrix_asm(root_mtx, &parts[0].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[9].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[10].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[15].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[16].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[17].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[18].mat, out_mtx);
}

void birkin_g4_get_left_claw_mtx(BirkinG4ClawActor *actor, void *out_mtx) {

    BirkinG4ClawPart *parts;
    MATRIX *root_mtx;

    root_mtx = &actor->root_mtx;
    gte_rot_matrix_yxz(actor->rot_vec, root_mtx);
    parts = actor->parts;
    gte_comp_matrix_asm(root_mtx, &parts[0].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[9].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[10].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[11].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[12].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[13].mat, out_mtx);
}

void birkin_g4_align_claw_root(BirkinG4ClawActor *actor, s32 calc_dist, s32 is_left) {

    MATRIX mat;
    BirkinG4ClawPart *p;

    p = actor->parts;
    gte_rot_matrix_yxz(actor->rot_vec, &actor->root_mtx);
    gte_comp_matrix_asm(&actor->root_mtx, &p[0].mat, &mat);
    gte_comp_matrix_asm(&mat, &p[9].mat, &mat);
    gte_comp_matrix_asm(&mat, &p[10].mat, &mat);
    if (is_left == 0) {
        p = &p[19];
        gte_comp_matrix_asm(&mat, &p[-4].mat, &mat);
    } else {
        p = &p[14];
    }
    gte_comp_matrix_asm(&mat, &p[-3].mat, &mat);
    gte_comp_matrix_asm(&mat, &p[-2].mat, &mat);
    gte_comp_matrix_asm(&mat, &p[-1].mat, &mat);
    gte_comp_matrix_asm(&mat, &p[0].mat, &mat);
    if (calc_dist == 0) {
        actor->root_mtx.t[0] -= (mat.t[0] - p->world_x);
        actor->root_mtx.t[2] -= (mat.t[2] - p->world_z);
    } else {
        s32 dx = mat.t[0] - p->world_x;
        s32 dz = mat.t[2] - p->world_z;
        actor->move_speed = gte_sqrt_u32(dx * dx + dz * dz);
    }
}

void birkin_g4_jaw_dispatch(BirkinG4JawIdleActor *actor, void *jaw_part) {

    if (actor->status_flags & 1) {
        (&k_birkin_g4_jaw_state_tbl)[actor->jaw_state]();
        morph_anim_eval_part_and_bones(actor, jaw_part);
    }
}

void birkin_g4_jaw_idle_breathe(BirkinG4JawIdleActor *actor, BirkinG4RoarJawPart *jaw_part) {
    u8 substate;
    PartSub *weights_a;
    PartSub *weights_b;

    substate = actor->jaw_substate;
    switch (substate) {
    case BIRKIN_G4_JAW_IDLE_INIT:
        actor->jaw_phase = 0U;
        actor->jaw_substate = 1U;
        actor->jaw_speed = 0x78;

    case BIRKIN_G4_JAW_IDLE_PULSE_C:
        if (actor->jaw_phase == 0x3F) {
            actor->jaw_substate = 2U;
        }
        weights_a = jaw_part->morph_weights;
        weights_a->jaw_weight_a >>= 1;
        weights_b = jaw_part->morph_weights;
        weights_b->jaw_weight_b >>= 1;
        jaw_part->morph_weights->jaw_weight_c = (s16) (k_birkin_g4_jaw_pulse_curve[actor->jaw_phase] * 0x10);
        break;
    case BIRKIN_G4_JAW_IDLE_PULSE_A:
        if (actor->jaw_phase == 0x3F) {
            actor->jaw_substate = 3U;
        }
        jaw_part->morph_weights->jaw_weight_a = (s16) (k_birkin_g4_jaw_pulse_curve[actor->jaw_phase] * 0x10);
        break;
    case BIRKIN_G4_JAW_IDLE_PULSE_B:
        if (actor->jaw_phase == 0x3F) {
            actor->jaw_substate = 1U;
        }
        jaw_part->morph_weights->jaw_weight_b = (s16) (k_birkin_g4_jaw_pulse_curve[actor->jaw_phase] * 0x10);
        break;
    }
    actor->jaw_phase = (u8) ((actor->jaw_phase + 1) & 0x3F);
}

void birkin_g4_jaw_roar_chomp(EnemyWork *actor, BirkinG4RoarJawPart *jaw_part) {

    s32 pad[2];

    switch (actor->jaw_substate) {
    case BIRKIN_G4_JAW_ROAR_INIT:
        actor->jaw_substate = 1;
        actor->jaw_speed = 0;
    case BIRKIN_G4_JAW_ROAR_WIDEN:
        jaw_part->morph_weights->jaw_weight_a += actor->jaw_speed;
        jaw_part->morph_weights->jaw_weight_b += actor->jaw_speed / 4;
        actor->jaw_speed += 4;
        jaw_part->morph_weights->jaw_weight_c >>= 1;
        if (jaw_part->morph_weights->jaw_weight_b > 0x400) {
            jaw_part->morph_weights->jaw_weight_b = 0x400;
        }
        if (jaw_part->morph_weights->jaw_weight_a > 0xC00) {
            jaw_part->morph_weights->jaw_weight_a = 0xC00;
            actor->jaw_substate = 2;
        }
        break;
    case BIRKIN_G4_JAW_ROAR_OPEN_FULL:
        jaw_part->morph_weights->jaw_weight_a -= actor->jaw_speed;
        jaw_part->morph_weights->jaw_weight_b += actor->jaw_speed;
        actor->jaw_speed += 8;
        if (jaw_part->morph_weights->jaw_weight_b > 0x1000) {
            jaw_part->morph_weights->jaw_weight_b = 0x1000;
            actor->jaw_substate = 3;
            actor->jaw_speed = 0;
            actor->jaw_repeat_cnt = 0xA;
            {
                u32 a = actor_rand_u8();
                u32 b = actor_rand_u8();
                u32 c = actor_rand_u8();
                a &= 0xFF; a <<= 1; a += 0x400;
                b &= 0xFF; b += a;
                c &= 0xFF; c += b;
                actor->jaw_target = c;
            }
        }
        break;
    case BIRKIN_G4_JAW_ROAR_CHOMP_CLOSE:
        jaw_part->morph_weights->jaw_weight_a >>= 1;
        jaw_part->morph_weights->jaw_weight_b -= actor->jaw_speed;
        jaw_part->morph_weights->jaw_weight_c += actor->jaw_speed;
        actor->jaw_speed += 0x20;
        if (actor->jaw_speed > 0x100) {
            actor->jaw_speed = 0x100;
        }
        if (jaw_part->morph_weights->jaw_weight_c > actor->jaw_target) {
            jaw_part->morph_weights->jaw_weight_c = actor->jaw_target;
            jaw_part->morph_weights->jaw_weight_b = 0x1000 - actor->jaw_target;
            actor->jaw_substate = 4;
            actor->jaw_speed = 0;
            actor->jaw_target -= (actor_rand_u8() & 0xFF) + 0x264;
            if (--actor->jaw_repeat_cnt == -1) {
                actor->jaw_substate = 5;
            }
        }
        break;
    case BIRKIN_G4_JAW_ROAR_CHOMP_OPEN:
        jaw_part->morph_weights->jaw_weight_b += actor->jaw_speed;
        jaw_part->morph_weights->jaw_weight_c -= actor->jaw_speed;
        actor->jaw_speed += 8;
        if (actor->jaw_speed > 0x40) {
            actor->jaw_speed = 0x40;
        }
        if (jaw_part->morph_weights->jaw_weight_c < actor->jaw_target) {
            jaw_part->morph_weights->jaw_weight_b = 0x1000 - actor->jaw_target;
            jaw_part->morph_weights->jaw_weight_c = actor->jaw_target;
            actor->jaw_substate = 3;
            actor->jaw_speed = 0;
            actor->jaw_target += (actor_rand_u8() & 0xFF) + 0x2C8;
        }
        break;
    case BIRKIN_G4_JAW_ROAR_RELAX:
        jaw_part->morph_weights->jaw_weight_b -= 0x20;
        jaw_part->morph_weights->jaw_weight_c -= 0x20;
        if (jaw_part->morph_weights->jaw_weight_c < 0) {
            jaw_part->morph_weights->jaw_weight_c = 0;
        }
        if (jaw_part->morph_weights->jaw_weight_b < 0) {
            jaw_part->morph_weights->jaw_weight_b = 0;
        }
        if (jaw_part->morph_weights->jaw_weight_b == 0 && jaw_part->morph_weights->jaw_weight_c == 0) {
            actor->jaw_state = 0;
            actor->jaw_substate = 0;
        }
        break;
    }
}

void birkin_g4_jaw_open_slow(BirkinG4JawSlowOpenActor *actor, Work2 *jaw_part) {

    s32 pad[2];
    s32 r;
    u8 idx;

    switch (actor->jaw_substate) {
    case BIRKIN_G4_JAW_SLOW_OPEN_INIT:
        actor->jaw_substate = 1;
        actor->jaw_speed = 0;
        r = actor_rand_u8();
        idx = (((r & 0xFF) >> (actor_rand_u8() & 3)) & 1) + 5;
        actor->jaw_bone_a = idx;
        actor->jaw_bone_b = 11 - idx;
        actor->jaw_target = k_birkin_g4_jaw_open_amp_tbl[actor_rand_u8() & 0x1F] + 0x800;
    case BIRKIN_G4_JAW_SLOW_OPEN_MOVE:
        jaw_part->morph_weights[actor->jaw_bone_a].weight += actor->jaw_speed;
        actor->jaw_speed++;
        jaw_part->morph_weights[actor->jaw_bone_b].weight += actor->jaw_speed / 3;
        if (jaw_part->morph_weights[actor->jaw_bone_b].weight > 0x1000 - actor->jaw_target) {
            jaw_part->morph_weights[actor->jaw_bone_b].weight = 0x1000 - actor->jaw_target;
        }
        jaw_part->morph_weights[4].weight >>= 1;
        if (jaw_part->morph_weights[actor->jaw_bone_a].weight > actor->jaw_target) {
            jaw_part->morph_weights[actor->jaw_bone_a].weight = actor->jaw_target;
            actor->jaw_state = 6;
            actor->jaw_substate = 0;
        }
        break;
    }
}

void birkin_g4_jaw_snap_shut(BirkinG4JawSlowOpenActor *actor, Work2 *jaw_part) {
    s32 pad[2];

    switch (actor->jaw_substate) {
    case BIRKIN_G4_JAW_SNAP_INIT:
        actor->jaw_substate = 1;
        actor->jaw_speed = 8;
    case BIRKIN_G4_JAW_SNAP_CLAMP:
        jaw_part->morph_weights[actor->jaw_bone_a].weight -= actor->jaw_speed;
        jaw_part->morph_weights[actor->jaw_bone_b].weight -= actor->jaw_speed;
        if (jaw_part->morph_weights[actor->jaw_bone_b].weight < 0) {
            jaw_part->morph_weights[actor->jaw_bone_b].weight = 0;
        }
        actor->jaw_speed *= 2;
        jaw_part->morph_weights[4].weight >>= 1;
        if (jaw_part->morph_weights[actor->jaw_bone_a].weight < -0x338) {
            jaw_part->morph_weights[actor->jaw_bone_a].weight = -0x338;
        }
        if (jaw_part->morph_weights[actor->jaw_bone_a].weight == -0x338 &&
            jaw_part->morph_weights[actor->jaw_bone_b].weight == 0) {
            actor->jaw_substate = 2;
            actor->jaw_speed = 0;
        }
        break;
    case BIRKIN_G4_JAW_SNAP_REBOUND:
        jaw_part->morph_weights[actor->jaw_bone_a].weight += actor->jaw_speed;
        actor->jaw_speed += 1;
        if (jaw_part->morph_weights[actor->jaw_bone_a].weight > 0) {
            jaw_part->morph_weights[actor->jaw_bone_a].weight = 0;
            actor->jaw_substate = 3;
        }
        break;
    case BIRKIN_G4_JAW_SNAP_DONE:
        actor->jaw_state = 0;
        actor->jaw_substate = 0;
        break;
    }
}

void birkin_g4_jaw_open_fast(BirkinG4JawFastOpenActor *actor, BirkinG4JawSubPart *jaw_part) {

    s32 pad[2];
    u8 r;
    u8 idx;

    switch (actor->jaw_substate) {
    case BIRKIN_G4_JAW_FAST_OPEN_INIT:
        actor->jaw_substate = 1;
        actor->jaw_speed = 0;
        r = actor_rand_u8();
        idx = ((r >> (actor_rand_u8() & 3)) & 1) + 5;
        actor->jaw_bone_a = idx;
        actor->jaw_bone_b = 11 - idx;
        actor->jaw_target = k_birkin_g4_jaw_open_amp_tbl[actor_rand_u8() & 0x1F] + 0x800;
    case BIRKIN_G4_JAW_FAST_OPEN_MOVE:
        jaw_part->morph_weights[actor->jaw_bone_a].x += actor->jaw_speed;
        actor->jaw_speed += 8;
        jaw_part->morph_weights[actor->jaw_bone_b].x += actor->jaw_speed / 3;
        if (jaw_part->morph_weights[actor->jaw_bone_b].x > 0x1000 - actor->jaw_target) {
            jaw_part->morph_weights[actor->jaw_bone_b].x = 0x1000 - actor->jaw_target;
        }
        jaw_part->morph_weights[4].x >>= 1;
        if (jaw_part->morph_weights[actor->jaw_bone_a].x > actor->jaw_target) {
            jaw_part->morph_weights[actor->jaw_bone_a].x = actor->jaw_target;
            actor->jaw_state = 6;
            actor->jaw_substate = 0;
        }
        break;
    }
}

void birkin_g4_jaw_close(BirkinG4JawCloseActor *actor, BirkinG4JawSubPart *jaw_part) {
    s32 pad[2];

    switch (actor->jaw_substate) {
    case BIRKIN_G4_JAW_CLOSE_INIT:
        actor->jaw_substate = 1;
        actor->jaw_speed = 0;
    case BIRKIN_G4_JAW_CLOSE_MOVE:
        jaw_part->morph_weights[actor->jaw_bone_a].x -= actor->jaw_speed;
        jaw_part->morph_weights[actor->jaw_bone_b].x -= actor->jaw_speed;
        if (jaw_part->morph_weights[actor->jaw_bone_b].x < 0) {
            jaw_part->morph_weights[actor->jaw_bone_b].x = 0;
        }
        if (jaw_part->morph_weights[actor->jaw_bone_a].x < 0) {
            jaw_part->morph_weights[actor->jaw_bone_a].x = 0;
        }
        actor->jaw_speed += 2;
        jaw_part->morph_weights[4].x >>= 1;
        if (jaw_part->morph_weights[actor->jaw_bone_a].x == 0 && jaw_part->morph_weights[actor->jaw_bone_b].x == 0) {
            actor->jaw_state = 0;
            actor->jaw_substate = 0;
        }
        break;
    }
}

void birkin_g4_jaw_gnash_loop(BirkinG4JawGnashActor *actor, BirkinG4GnashJawPart *jaw_part) {

    switch (actor->jaw_substate) {
    case BIRKIN_G4_JAW_GNASH_INIT:
        actor->jaw_cycle_cnt = 0;
        actor->jaw_substate = 1;
        actor->jaw_speed = 0;
        actor->jaw_repeat_cnt = 0x78;
        actor->jaw_target = ((actor_rand_u8() & 0xFF) >> 1) + 0x80;
        actor->jaw_decel_flag = 0;
    case BIRKIN_G4_JAW_GNASH_SWING_POS:
        jaw_part->morph_weights[4].val >>= 1;
        jaw_part->morph_weights[actor->jaw_bone_a].val -= actor->jaw_speed;
        jaw_part->morph_weights[actor->jaw_bone_b].val += actor->jaw_speed;
        if (actor->jaw_decel_flag != 0) {
            actor->jaw_speed -= 8;
            if (actor->jaw_speed < 0) {
                actor->jaw_substate = 2;
                actor->jaw_speed = 0;
                {
                    s32 r = ((actor_rand_u8() & 0xFF) >> 1) + 0x138;
                    s16 val = jaw_part->morph_weights[actor->jaw_bone_b].val;
                    actor->jaw_decel_flag = 0;
                    actor->jaw_target = val - r;
                }
                break;
            }
        } else {
            actor->jaw_speed += 4;
            if (actor->jaw_speed > 0x100) {
                actor->jaw_speed = 0x100;
            }
        }
        if (jaw_part->morph_weights[actor->jaw_bone_b].val > actor->jaw_target && actor->jaw_decel_flag == 0) {
            actor->jaw_decel_flag = 1;
        }
        break;
    case BIRKIN_G4_JAW_GNASH_SWING_NEG:
        jaw_part->morph_weights[actor->jaw_bone_a].val += actor->jaw_speed;
        jaw_part->morph_weights[actor->jaw_bone_b].val -= actor->jaw_speed;
        if (actor->jaw_decel_flag != 0) {
            actor->jaw_speed -= 4;
            if (actor->jaw_speed < 0) {
                actor->jaw_substate = 1;
                actor->jaw_speed = 0;
                {
                    s32 r = ((actor_rand_u8() & 0xFF) >> 1) + 0x178;
                    s16 val = jaw_part->morph_weights[actor->jaw_bone_b].val;
                    actor->jaw_decel_flag = 0;
                    actor->jaw_target = val + r;
                }
                break;
            }
        } else {
            actor->jaw_speed += 2;
            if (actor->jaw_speed > 0x100) {
                actor->jaw_speed = 0x100;
            }
        }
        if (jaw_part->morph_weights[actor->jaw_bone_b].val < actor->jaw_target && actor->jaw_decel_flag == 0) {
            actor->jaw_decel_flag = 1;
        }
        break;
    }
    actor->jaw_cycle_cnt = (actor->jaw_cycle_cnt + 1) & 0x3F;
}

void birkin_g4_update_head_aim(BirkinG4HeadAimActor *actor) {

    BirkinG4HeadAimVec3s vec;
    u16 ang;
    s32 v;
    s32 i;
    s32 sum;
    BirkinG4ModelPart *base;

    actor->aim_target = &g_player_actor;
    ik_calc_head_yaw_offset(actor, actor->rot_y, &ang);
    v = ang & 0xFFF;
    ang = v;
    if (v >= 0x801) {
        ang = v - 0xFFF;
    }
    i = 0;
    sum = 0;
    if (actor->status_flags & 1) {
        s32 *p1 = k_birkin_g4_head_aim_weights;
        BirkinG4WeightElem *p0 = actor->parts[10].aim_weights;
        do {
            sum += ((*p1 << 4) * p0[3].val) >> 16;
            p1++;
            i++;
            p0++;
        } while (i < 4);
        if (sum < -0x2C8) {
            sum = -0x2C8;
        }
        if (sum > 0) {
            sum = 0;
        }
    }
    base = actor->parts;
    i = (s32)&base[26];
    vec.x = ((BirkinG4ModelPart *)i)->rot_x;
    vec.y = ((BirkinG4ModelPart *)i)->rot_y + ang;
    vec.z = ((BirkinG4ModelPart *)i)->rot_z + sum;
    gte_rot_matrix_yxz(&vec, base[26].local_mtx);
}

void birkin_g4_set_launch_vel(BirkinG4LaunchActor *actor, s16 yaw, void *local_vel) {

    BirkinG4LaunchVec3s sv;
    BirkinG4LaunchMtx mat;

    sv.vy = yaw;
    sv.vx = 0;
    sv.vz = 0;
    gte_rot_matrix_yxz(&sv, &mat);
    gte_apply_matrix_sv_asm(&mat, local_vel, actor->vel);
}

s32 birkin_g4_init_morph(BirkinG4EyeActor *actor, s32 buf_addr) {
    return skin_alloc_joint_blend_bufs(actor, &actor->parts[26], &g_birkin_g4_skin_joint_0, buf_addr);
}

void birkin_g4_step_morph(BirkinG4EyeActor *actor) {
    BirkinG4EyePart *head_part;

    head_part = &actor->parts[26];
    skin_blend_joint_vertices(actor, head_part, &g_birkin_g4_skin_joint_0);
    skin_submit_scaled_part_dl(actor, head_part);
}

void birkin_g4_set_eye_target(u8 eye_idx, s32 target_x, s32 target_y) {

    BirkinG4EyeUvState *eye;

    eye = &g_birkin_g4_eye_uv_states[eye_idx];
    eye->target_x = target_x;
    eye->target_y = target_y;
}

void birkin_g4_update_eye_uv(BirkinG4EyeActor *actor, u8 eye_idx) {

    BirkinG4EyeUvState *e = &g_birkin_g4_eye_uv_states[eye_idx];
    s16 old0 = e->accel_x;
    s16 old1 = e->accel_y;
    BirkinG4EyePart *part = &actor->parts[e->part_idx];

    if (e->uv_x > e->target_x) {
        e->accel_x = -1;
    }
    if (e->uv_x < e->target_x) {
        e->accel_x = 1;
    }
    if (e->uv_y > e->target_y) {
        e->accel_y = -1;
    }
    if (e->uv_y < e->target_y) {
        e->accel_y = 1;
    }

    if (-e->accel_x == old0) {
        e->vel_x.w = (e->vel_x.w * 2) / 3;
    }
    if (-e->accel_y == old1) {
        e->vel_y.w = (e->vel_y.w * 2) / 3;
    }

    if (e->uv_x == e->target_x) {
        s32 v = e->vel_x.w;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            e->uv_x = e->target_x;
            e->accel_x = 0;
            e->vel_x.w = 0;
        }
    }
    if (e->uv_y == e->target_y) {
        s32 v = e->vel_y.w;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            e->uv_y = e->target_y;
            e->accel_y = 0;
            e->vel_y.w = 0;
        }
    }

    if (e->uv_x == e->target_x && (e->uv_x >= e->max_x || e->uv_x <= e->min_x)) {
        e->vel_x.w = 0;
        e->accel_x = 0;
    }
    if (e->uv_y == e->target_y && (e->uv_y >= e->max_y || e->uv_y <= e->min_y)) {
        e->vel_y.w = 0;
        e->accel_y = 0;
    }

    {
        s8 tmp0 = e->uv_x;
        old0 = tmp0;
        old1 = e->uv_y;
        e->vel_x.w += e->accel_x;
        e->uv_x = tmp0 + e->vel_x.b.lo;
        e->vel_y.w += e->accel_y;
        e->uv_y += e->vel_y.b.lo;
    }

    if (e->uv_x > e->max_x) {
        e->uv_x = e->max_x;
    }
    if (e->uv_x < e->min_x) {
        e->uv_x = e->min_x;
    }
    if (e->uv_y > e->max_y) {
        e->uv_y = e->max_y;
    }
    if (e->uv_y < e->min_y) {
        e->uv_y = e->min_y;
    }

    { s16 d0 = e->uv_x - old0; s16 d1 = e->uv_y - old1; actor_scroll_part_tex_uv(part, d1, d0, g_em_eyeball_tex_slot); }
}

s32 birkin_g4_calc_leap_target(BirkinG4LeapActor *actor, BirkinG4LeapVec3s *out_pos, s16 offset_dist, u16 check_col) {

    BirkinG4LeapVec3s sv;
    MATRIX m;
    VECTOR v;
    s16 i;
    s32 dx, dz;

    sv.vy = actor_atan2_xz(((GState *)g_game_state)->pl_pos_x, ((GState *)g_game_state)->pl_pos_z, actor->pos_x, actor->pos_z);
    sv.vx = 0;
    sv.vz = 0;
    gte_rot_matrix_yxz(&sv, &m);
    sv.vx = offset_dist;
    sv.vy = 0;
    gte_apply_matrix_asm(&m, &sv, &v);
    v.vx += ((GState *)g_game_state)->pl_pos_x;
    v.vz += ((GState *)g_game_state)->pl_pos_z;
    if (check_col != 0) {
        if (sca_check_actor_collision(&v, 0x578, 1, 0x500) != 0) {
            for (i = 0; i < 9; i++) {
                v.vx = ((GState *)g_game_state)->pl_pos_x + k_birkin_g4_leap_probe_ofs_tbl[i].x;
                v.vz = ((GState *)g_game_state)->pl_pos_z + k_birkin_g4_leap_probe_ofs_tbl[i].z;
                if (sca_check_actor_collision(&v, 0x578, 1, 0x500) == 0) {
                    break;
                }
            }
        }
    }
    dx = v.vx - actor->pos_x;
    dz = v.vz - actor->pos_z;
    out_pos->vx = v.vx;
    out_pos->vz = v.vz;
    return gte_sqrt_u32(dx * dx + dz * dz);
}

void birkin_g4_update_jump_nodes(BirkinG4JumpActor *actor) {

    u32 best;
    s32 r;
    s32 x;
    s32 side;
    u8 i;
    u8 base;
    u8 cnt;
    u16 flg;

    best = 0x7FFFFFFF;
    r = actor_rand_u8();
    side = ((r & 0xFF) >> (actor_rand_u8() & 3)) & 1;
    x = actor->pos_x;
    if (x < -0x3A98) {
        side = 0;
    }
    if (x >= -0x2E17) {
        side = 1;
    }
    i = 0;
    base = (side & 0xFF) * 4;
    cnt = 0;
    flg = actor->g4_flags;
    g_birkin_g4_valid_jump_node_cnt = 0;
    if (flg & 0x20) {
        base = ((side & 0xFF) ^ 1) * 4;
    }
    do {
        if (actor_calc_turn_step_xz(actor, k_birkin_g4_crate_jump_nodes[base + i].x, k_birkin_g4_crate_jump_nodes[base + i].z, 0x270) == 0) {
            g_birkin_g4_valid_jump_node_cnt += 1;
            g_birkin_g4_valid_jump_node_ids[cnt] = base + i;
            cnt++;
        }
    } while (++i < 4);
    i = 0;
    base = side * 8;
    g_birkin_g4_nearest_evade_node = 0;
    do {
        s32 dx = g_game_state_hi.pl_pos_x - k_birkin_g4_evade_hop_nodes[base + i].x;
        s32 dz = g_game_state_hi.pl_pos_z - k_birkin_g4_evade_hop_nodes[base + i].z;
        u32 d = gte_sqrt_u32(dx * dx + dz * dz);
        if (d < best) {
            g_birkin_g4_nearest_evade_node = base + i;
            best = d;
        }
    } while (++i < 8);
}
