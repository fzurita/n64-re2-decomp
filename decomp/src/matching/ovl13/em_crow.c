/* Merged Pure-C TU: ovl13/ovl13_mod_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    u8 pad0[0x4];
    u8 routine_0;
    u8 pad5[0x23];
    VECTOR pos;
    u8 pad34[0x100];
    s16 col_ofs_y;
    u8 pad136[0x6E];
    s32 anim_ptr_a;
    u8 pad1A8[0x70];
    s32 anim_ptr_b;
    u8 pad21C[0x53];
    u8 invuln_timer;
    u8 pad270[0x1C];
    u32 dist_to_player;
    u8 pad290[0x36];
    u16 crow_flags;
} CrowUpdateActor;
typedef struct {
    u8 pad0[0x19A60];
    s32 game_status_flg;
    u8 pad19A64[0x44];
    VECTOR pos;
} CrowUpdateGameState;
typedef struct {
    u8 pad[0x182DC];
    s32 (*em_pl_crow_cb)();
} CrowInitGameState;
typedef struct {
    u8 pad[0x19C72];
    s16 player_hp_state;
} CrowAiGameState;
typedef struct {
    u8 pad0[5];
    u8 routine_1;
    u8 pad6[0x1A4];
    u16 attr_flags;
    u8 pad1AC[0x10F];
    u8 roam_zone_id;
    u8 roam_timer;
    s8 alert_timer;
    u8 pad2BE[8];
    u16 crow_flags;
} CrowAiActor;
typedef void (*CrowThinkFn)(CrowAiActor *);
typedef void (*CrowActionFn)(CrowAiActor *, s32, s32);
typedef struct {
    u8 pad0[0x19A7A];
    u16 player_action_flg;
    u8 pad1[0x19C72 - 0x19A7C];
    s16 player_hp_state;
} CrowPerchGameState;
typedef struct {
    u32 flags;
    union {
        u32 w;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1B4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_cmd;
    u8 pad1EC[0xC8];
    u8 next_step;
    u8 action_timer;
    u8 pad2B6[0xA];
    s16 swoop_target_y;
    s16 saved_pos_z;
    u8 pad2C4[0x2];
    u16 crow_flags;
} CrowPerchActor;
typedef struct {
    u8 pad0[0x6];
    u8 step;
    u8 pad7[0x21];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1AC];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    s32 anim_cmd;
    u8 pad1EC[0xC8];
    u8 next_step;
    u8 action_timer;
    u8 pad2B6[3];
    s8 wall_hit_cnt;
    u8 pad2BA[0xC];
    u16 crow_flags;
} CrowTakeoffUpActor;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 pad19AAC;
    s32 player_pos_z;
} CrowTakeoffUpGameState;
typedef struct {
    u32 flags;
    u8 pad04[2];
    u8 step;
    u8 pad07[0x1A3];
    u16 attr_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    s32 anim_cmd;
    u8 pad1EC[0x83];
    u8 invuln_timer;
    u8 pad270[0x44];
    u8 next_step;
    u8 action_timer;
    u8 turn_step;
    u8 pad2B7[2];
    s8 wall_hit_cnt;
    u8 pad2BA[0xC];
    u16 crow_flags;
} CrowTakeoffDropActor;
typedef struct {
    u8 pad00[0x19AA8];
    s32 player_pos_x;
    s32 pad19AAC;
    s32 player_pos_z;
} CrowTakeoffDropGameState;
typedef struct {
    u8 pad0[0x19C72];
    s16 player_hp_state;
    u8 pad1[0x19CDE - 0x19C74];
    s16 player_ground_y;
} CrowFlyGameState;
typedef struct {
    u8 pad00[0x2C];
    s32 pos_y;
    u8 pad30[0x1C4];
    s16 phase_timer;
    u8 pad1F6[0xC7];
    s8 alert_timer;
} CrowClimbActor;
typedef struct {
    u8 pad00[0x19C72];
    s16 player_hp_state;
    u8 pad19C74[0x6A];
    s16 player_ground_y;
} CrowClimbGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad00[4];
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
    u8 pad34[0x1AC];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    s32 anim_cmd;
    u8 pad1EC[8];
    s16 phase_timer;
    u8 pad1F6[0x68];
    s16 ground_y;
    s16 target_x;
    s16 target_z;
    u8 pad264[0x50];
    u8 next_step;
    u8 action_timer;
    u8 pad2B6[3];
    s8 wall_hit_cnt;
    u8 pad2BA[3];
    s8 alert_timer;
} CrowLandActor;
typedef struct {
    u8 pad00[0x19C72];
    s16 player_hp_state;
} CrowLandGameState;
typedef struct {
    u8 pad[0x19AA8];
    s32 player_pos_x;
    s32 pad2;
    s32 player_pos_z;
} CrowSwoopCheckGameState;
typedef struct {
    u8 pad0[0x6];
    u8 step;
    u8 pad7[0x6];
    u8 col_slot;
    u8 padE[0x1E];
    s32 pos_y;
    u8 pad30[0x1B0];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    s32 anim_cmd;
    u8 pad1EC[0xC8];
    u8 next_step;
    u8 action_timer;
    s8 turn_step;
    u8 pad2B7[4];
    s8 roam_zone_id;
    s8 roam_timer;
    u8 pad2BD[3];
    s16 swoop_target_y;
} CrowSwoopShoveActor;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 pad19AAC;
    s32 player_pos_z;
    u8 pad19AB4[0x22A];
    u16 player_ground_y;
} CrowSwoopShoveGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} CrowImpactVec3s;
typedef struct {
    u8 pad00[6];
    u8 step;
    u8 pad07[0x23];
    u16 pos_x_lo;
    s32 pos_y;
    u16 pos_z_hi;
    u16 pos_z_lo;
    u8 pad34[0x1AC];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_cmd;
    u8 pad1EC[8];
    s16 phase_timer;
    u8 pad1F6[0x68];
    s16 ground_y;
    s16 target_x;
    s16 target_z;
    u8 pad264[0x51];
    u8 action_timer;
    u8 pad2B6[4];
    s8 player_bump_cnt;
    u8 pad2BB[5];
    s16 swoop_target_y;
} CrowSwoopImpactActor;
typedef struct {
    u8 pad[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} CrowPeckCheckGameState;
typedef struct {
    u8 pad00[6];
    u8 step;
    u8 pad07[0x25];
    s32 pos_y;
    u8 pad30[0x34];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x176];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 vel_pad;
    s32 anim_cmd;
    u8 pad1EC[0xA0];
    u32 dist_to_player;
    u8 pad290[0x24];
    s8 next_step;
    u8 action_timer;
    s8 turn_step;
    u8 pad2B7[9];
    s16 swoop_target_y;
    u8 pad2C2[4];
    u16 crow_flags;
} CrowSwoopPeckActor;
typedef struct {
    u8 pad00[0x19A5C];
    s32 event_flags;
    u8 pad19A60[0x48];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
    u8 pad19AB4[0x19CDE - 0x19AB4];
    s16 player_ground_y;
} CrowSwoopPeckGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} CrowPeckVec3s;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A86];
        s8 player_routine_2;
        u8 pad1A87[0x21];
        s32 player_pos_x;
        s32 player_pos_y;
        s32 player_pos_z;
        u8 pad1AB4[0x1BE];
        s16 player_hp_state;
        u8 pad1C74[0x30];
        s32 player_grapple_anim_a;
        s32 player_grapple_anim_b;
        u8 pad1CAC[0x24];
        void *player_grabber_actor;
    } player_block;
} CrowPeckGameState;
typedef struct {
    u8 pad00[6];
    u8 step;
    u8 pad07[0x23];
    u16 pos_x_lo;
    s32 pos_y;
    u8 pad30[2];
    u16 pos_z_lo;
    u8 pad34[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x176];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    s32 anim_cmd;
    u8 pad1EC[0x38];
    s32 grapple_anim_a;
    s32 grapple_anim_b;
    u8 pad22C[0x88];
    u8 peck_state[4];
    u8 pad2B8[3];
    s8 roam_zone_id;
    s8 roam_timer;
    u8 pad2BD[3];
    s16 swoop_target_y;
    u8 pad2C2[4];
    u16 crow_flags;
} CrowPeckAttackActor;
typedef struct {
    u8 phase_idx;
    u8 feather_cnt_a;
    u8 feather_cnt_b;
    u8 pad03[2];
    s8 wall_cnt;
    u8 pad06[6];
    s16 fall_vel_y;
    s16 knock_yaw;
    s16 roll_vel;
} CrowDamageSubState;
typedef struct {
    u8 pad0[6];
    u8 step;
    u8 pad07[0x21];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x176];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    union {
        u32 word;
        struct {
            u8 id;
            u8 frame;
            u8 blend;
            u8 flag;
        } b;
    } anim_cmd;
    u8 pad1EC[6];
    s16 hp;
    s16 phase_timer;
    u8 pad1F6[0x68];
    s16 ground_y;
    s16 target_x;
    s16 target_z;
    u8 pad264[0x50];
    CrowDamageSubState sub;
} CrowDamageFallActor;
typedef struct {
    u8 pad0[0x18288];
    CrowDamageFallActor *player_actor;
    u8 pad1828C[0x181C];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} CrowDamageFallGameState;
typedef struct {
    s16 x, y, z;
} CrowVec3s;
typedef struct {
    u8 pad00[0x178];
} CrowBodyPartSlot;
typedef struct {
    u8 pad00[0x2A];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
    u8 pad34[0x1AE];
    s16 vel_y;
    u8 pad1E4[0x50];
    CrowBodyPartSlot *parts;
} CrowGibBurstActor;
typedef struct {
    u8 pad00[0x19AAA];
    s16 player_pos_x_lo;
    u8 pad19AAC[6];
    s16 player_pos_z_lo;
} CrowGibBurstGameState;
typedef struct {
    u8 pad[0x21962];
    u8 gore_config_flg;
} CrowDetachGibGameState;
typedef struct {
    u8 pad[0x21962];
    u8 gore_config_flg;
} CrowScatterGibGameState;
typedef struct {
    u32 flags;
    u8 pad04[2];
    u8 step;
    u8 pad07[0x21];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x142];
    u32 move_flags;
    u8 pad1B0[0x30];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_cmd;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0x6A];
    s16 ground_y;
    u8 pad260[0x55];
    u8 action_timer;
} CrowSpiralFallActor;
typedef struct {
    u8 pad00[0x19AE6];
    u16 player_rot_y;
} CrowBlastThrowGameState;
typedef struct {
    u8 pad00[6];
    u8 step;
    u8 pad07[0x25];
    s32 pos_y;
    u8 pad30[0x36];
    u16 rot_y;
    u8 pad68[0x144];
    u32 move_flags;
    u8 pad1B0[0x30];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    s32 anim_cmd;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0x6A];
    s16 ground_y;
    u8 pad260[0x55];
    u8 action_timer;
} CrowBlastThrowActor;
typedef struct {
    u8 pad[0x19A7A];
    u16 player_action_flg;
} CrowEventWaitGameState;
typedef struct {
    u8 pad00[0xE];
    s8 flags;
} CrowShadowSlot;
typedef struct {
    u32 flags;
    u8 pad04[2];
    u8 step;
    u8 pad07[0x25];
    s32 pos_y;
    u8 pad30[0x34];
    s16 rot_x;
    s16 pad66;
    s16 rot_z;
    u8 pad6A[0x178];
    s16 vel_y;
    u8 pad1E4[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_cmd;
    u8 pad1EC[8];
    union {
        s16 h;
        struct {
            u8 b0, b1;
        } b;
    } phase_timer;
    s16 sub_timer;
    u8 pad1F8[0x10];
    CrowShadowSlot *shadow_slot;
    u8 pad20C[0x52];
    s16 ground_y;
    u8 pad260[0xF];
    u8 invuln_timer;
    u8 pad270[0x45];
    u8 action_timer;
    u8 turn_step;
} CrowDeadFlutterActor;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x8];
    MATRIX local_mtx;
    u8 pad28[0x10];
    MATRIX world_mtx;
    u8 pad58[0x120];
} CrowPartMtx;
typedef struct {
    u8 pad0[0x14];
    MATRIX actor_mtx;
    u8 pad34[0x30];
    s16 rot_x;
    u8 pad66[0x1CE];
    CrowPartMtx *parts;
} CrowPerchSyncActor;
typedef struct {
    u8 pad00[0xD];
    u8 col_slot;
    u8 pad0E[0x1D2];
    s16 vel_x;
    u8 pad1E2[0xAA];
    u32 dist_to_player;
    u8 pad290[0x28];
    u8 attack_cooldown;
    u8 pad2B9;
    u8 player_bump_cnt;
    s8 roam_zone_id;
    s8 roam_timer;
    u8 pad2BD[7];
    union {
        u32 w;
        struct {
            u16 h0;
            u16 h2;
        } h;
    } flock_word;
} CrowAttackTriggerActor;
typedef struct {
    u8 pad00[0x19A78];
    u16 flock_attack_lock;
    u8 pad19A7A[0x19AA8 - 0x19A7A];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
    u8 pad19AB4[0x19C72 - 0x19AB4];
    s16 player_hp_state;
} CrowAttackTriggerGameState;
typedef struct {
    u8 pad[0x19A78];
    u16 flock_attack_lock;
} CrowReleaseLockGameState;
typedef struct {
    u8 pad0[0x1828C];
    s32 *enemy_ptr_end;
} CrowAlertFlockGameState;
typedef struct {
    s16 x, y, z, pad;
} CrowBloodVec3s;
typedef struct {
    u8 pad0[0x2A];
    u16 pos_x_lo;
    u8 pad2C[2];
    u16 pos_y_lo;
    u8 pad30[2];
    u16 pos_z_lo;
} CrowBloodFxActor;
typedef struct {
    s16 x, y, z, pad;
} CrowFeatherVec3s;
typedef struct {
    u8 pad0[0x2A];
    u16 pos_x_lo;
    u8 pad2C[2];
    u16 pos_y_lo;
    u8 pad30[2];
    u16 pos_z_lo;
} CrowFeatherFxActor;
typedef struct {
    u8 pad0[0x19A84];
    s8 player_routine_0;
    s8 player_routine_1;
    s8 player_routine_2;
    s8 player_routine_3;
    u8 pad1[0x1EA];
    s16 player_hp_state;
} CrowPlayerPeckedGameState;

extern s32 g_player_pos;
extern CrowThinkFn k_crow_flock_think_tbl[];
extern CrowActionFn k_crow_flock_action_tbl[];
extern CrowThinkFn k_crow_solo_think_tbl[];
extern CrowActionFn k_crow_solo_action_tbl[];
extern s32 k_gte_identity_mtx;
extern s32 k_crow_damage_state_tbl;
extern s32 k_crow_event_state_tbl;
extern s32 k_crow_dead_state_tbl;
extern s32 g_enemy_ptr_list[];
extern s32 k_crow_pl_pecked_state_tbl;

extern void col_resolve_actor_all(CrowUpdateActor *);
extern void col_check_actor_bg(CrowUpdateActor *, s32);
extern s32 sca_raycast_los(VECTOR *, VECTOR *, s32, s32);
extern s32 shadow_alloc_slot();
extern s32 sca_query_floor_ceil_y();
extern u32 actor_same_facing_hemi(CrowSwoopImpactActor *, CrowSwoopImpactActor *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern s32 actor_check_struggle_input(void);
extern s32 pl_apply_damage(s32, s32);
extern s32 shadow_set_slot_color();
extern void gte_rot_matrix_yxz(void *, MATRIX *);
extern void gte_comp_matrix_asm(MATRIX *, void *, MATRIX *);
extern s32 sca_get_box_edge_dir();
void crow_update_shadow_scale(void *arg0);
void crow_detach_part_gib(void *arg0, s32 arg1);
void crow_scatter_part_gib(void *arg0, s32 arg1);
void crow_sync_perch_pos(CrowPerchSyncActor *arg0);
void crow_set_state(void *arg0, s8 arg1, s8 arg2);
void crow_set_substate(void *arg0, s8 arg1);
void crow_check_wall_avoid(void *arg0);
void crow_check_attack_trigger(CrowAttackTriggerActor *arg0);
void crow_check_scatter_flag(void *arg0);
void crow_check_player_dead_land(s32 arg0);
void crow_release_attack_lock(void *arg0);
void crow_alert_flock(s32 arg0);
void crow_spawn_blood_fx(CrowBloodFxActor *arg0);
void crow_spawn_feathers_fx(CrowFeatherFxActor *arg0, s32 arg1);
void crow_set_collision_radius(void *arg0, s16 arg1);
void crow_pl_pecked_dispatch(void *arg0);

void crow_update(CrowUpdateActor *arg0) {
    extern CrowUpdateGameState g_game_state;
    extern void (*k_crow_main_state_tbl[])(CrowUpdateActor *, s32, s32);

    VECTOR sp10;
    VECTOR sp20;

    if (g_game_state.game_status_flg & 0x20000000) {
        return;
    }
    if (arg0->invuln_timer & 0x7F) {
        arg0->invuln_timer--;
    }
    sp10.vx = arg0->pos.vx;
    sp10.vy = arg0->pos.vy;
    sp10.vz = arg0->pos.vz;
    sp20.vx = g_game_state.pos.vx;
    sp20.vy = g_game_state.pos.vy;
    sp20.vz = g_game_state.pos.vz;
    if (sca_raycast_los(&sp10, &sp20, 0x8400, 0) != 0) {
        arg0->crow_flags &= ~2;
    } else {
        arg0->crow_flags |= 2;
    }
    if (arg0->dist_to_player < 0x384U) {
        arg0->col_ofs_y = -0x15E;
    } else {
        arg0->col_ofs_y = 0;
    }
    k_crow_main_state_tbl[arg0->routine_0](arg0, arg0->anim_ptr_a, arg0->anim_ptr_b);
    crow_update_shadow_scale(arg0);
    crow_release_attack_lock(arg0);
    col_resolve_actor_all(arg0);
    col_check_actor_bg(arg0, 0x400);
}

void crow_update_shadow_scale(void *arg0) {
    s32 temp_a1;
    s32 temp_lo;

    if ((*(u8 *)((s8 *)(arg0) + (4))) != 7) {
        temp_a1 = (*(s16 *)((s8 *)(arg0) + (0x25E))) - (*(s32 *)((s8 *)(arg0) + (0x2C)));
        if ((temp_a1 - 0xFA) > 0) {
            temp_lo = 0x57E40 / (s32) ((s32) (temp_a1 + 0x60E) >> 1);
            (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x208)))) + (4))) = (s32) (temp_lo | (temp_lo << 0x10));
            return;
        }
        (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x208)))) + (4))) = 0x01900190;
    }
}

void crow_init(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();
    extern CrowInitGameState g_game_state;
    extern void (*k_crow_main_state_tbl[])(s32, s32, s32);

    s32 temp_s0;
    void *temp_v0;

    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    (*(s16 *)((s8 *)(arg0) + (0x26C))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x268))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x264))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1F2))) = 0xA;
    (*(s32 *)((s8 *)(arg0) + (0x2B4))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2B8))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2BC))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2C0))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2C4))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2C8))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2CC))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2D0))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x270))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x272))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x274))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x276))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    (*(s8 *)((s8 *)(arg0) + (0x25D))) = 8;
    (*(s8 *)((s8 *)(arg0) + (0x25C))) = 0;
    temp_v0 = (void *)((*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2F0);
    (*(s16 *)((s8 *)(temp_v0) + (0x134))) = 0x60;
    (*(s16 *)((s8 *)(temp_v0) + (0x136))) = 0x60;
    (*(s16 *)((s8 *)(temp_v0) + (0x138))) = 0x200;
    (*(s16 *)((s8 *)(temp_v0) + (0x130))) = 0;
    (*(s16 *)((s8 *)(temp_v0) + (0x132))) = 0;
    (*(s16 *)((s8 *)(temp_v0) + (0x13A))) = 0x138;
    (*(s32 *)((s8 *)(arg0) + (0x284))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x134))) = -0x15E;
    (*(s16 *)((s8 *)(arg0) + (0x130))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x132))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x212;
    crow_set_collision_radius(arg0, 0x15E);
    temp_s0 = arg0 + 0x28;
    (*(s16 *)((s8 *)(arg0) + (0x28A))) = 0x12C;
    (*(s16 *)((s8 *)(arg0) + (0x25E))) = sca_query_floor_ceil_y(temp_s0, 0xFA, 0x400, 0);
    shadow_alloc_slot(arg0 + 0x208, 0, 0xC800C8, 0, temp_s0);
    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x08000000);
    if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x4000) {
        (*(u8 *)((s8 *)(arg0) + (4))) = 4;
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
        (*(s8 *)((s8 *)(arg0) + (5))) = (s8) ((*(u8 *)((s8 *)(arg0) + (0x1AB))) & 0xF);
        (*(u16 *)((s8 *)(arg0) + (0x2C6))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C6))) | 1);
        k_crow_main_state_tbl[(*(u8 *)((s8 *)(arg0) + (4)))](arg0, arg1, arg2);
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x40) {
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0x80;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 8);
    }
    g_game_state.em_pl_crow_cb = crow_pl_pecked_dispatch;
}

void crow_ai_dispatch(CrowAiActor *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void blk_path_update_enemy_route(void *, void *, u32, s32);
    extern u8 blk_path_pick_random_zone(void);
    extern CrowAiGameState g_game_state;

    s32 flag = 0;

    if (arg0->roam_timer == 0) {
        if ((actor_rand_u8() & 0x1F) == 0) {
            arg0->roam_timer = actor_rand_u8() & 0x7F;
            arg0->roam_zone_id = blk_path_pick_random_zone();
        }
    }
    if (g_game_state.player_hp_state < 0) {
        if (arg0->alert_timer != 0) {
            if (arg0->roam_timer != 0) {
                flag = 1;
            }
            arg0->alert_timer--;
        }
    } else if (!(arg0->crow_flags & 0x40) && arg0->roam_timer != 0) {
        flag = 1;
    }
    if (flag != 0) {
        blk_path_update_enemy_route(arg0, &g_player_pos, arg0->roam_zone_id, 1);
        if (--arg0->roam_timer == 0xFF) {
            arg0->roam_zone_id = 0;
        }
    } else {
        blk_path_update_enemy_route(arg0, &g_player_pos, 0, 0);
    }
    if (arg0->attr_flags & 0x80) {
        k_crow_solo_think_tbl[arg0->routine_1](arg0);
        k_crow_solo_action_tbl[arg0->routine_1](arg0, arg1, arg2);
    } else {
        k_crow_flock_think_tbl[arg0->routine_1](arg0);
        k_crow_flock_action_tbl[arg0->routine_1](arg0, arg1, arg2);
    }
}

void crow_perch_check(void *arg0) {
    extern CrowPerchGameState g_game_state;

    s32 var_a1;
    u16 temp_v0;
    u32 temp_a2;

    var_a1 = 0;
    if ((g_game_state.player_hp_state >= 0) || (*(s8 *)((s8 *)arg0 + 0x2BD) > 0) || (*(u32 *)((s8 *)arg0 + 0x28C) >= 0x708U)) {
        temp_a2 = *(u32 *)((s8 *)arg0 + 0x28C);
        if (temp_a2 < 0x709U) {
            var_a1 = 1;
        }
        if ((g_game_state.player_action_flg & 4) && (temp_a2 < 0x1519U)) {
            var_a1 = 1;
        }
        if (g_game_state.player_action_flg & 1) {
            var_a1 = 1;
        }
        if (*(u16 *)((s8 *)arg0 + 0x2C6) & 1) {
            temp_v0 = *(u16 *)((s8 *)arg0 + 0x1F4) - 1;
            *(u16 *)((s8 *)arg0 + 0x1F4) = temp_v0;
            if ((s16)temp_v0 == -1) {
                var_a1 = 1;
            }
        }
        if (var_a1 != 0) {
            crow_set_substate(arg0, 1);
        }
    }
}

enum CrowTwoStep {
    CROW_STEP_INIT = 0,
    CROW_STEP_RUN  = 1
};

enum CrowPerchStep {
    CROW_PERCH_WAIT_INIT      = 0,
    CROW_PERCH_CAW_INIT       = 1,
    CROW_PERCH_LOOK_FWD_INIT  = 2,
    CROW_PERCH_LOOK_REV_INIT  = 3,
    CROW_PERCH_LOOK_HOLD_INIT = 4,
    CROW_PERCH_RUFFLE_INIT    = 5,
    CROW_PERCH_HOP_INIT       = 6,
    CROW_PERCH_IDLE_TIMER     = 7,
    CROW_PERCH_PLAY_ANIM      = 8,
    CROW_PERCH_PLAY_ANIM_REV  = 9,
    CROW_PERCH_CAW_DELAY      = 10,
    CROW_PERCH_LOOK_OPEN      = 11,
    CROW_PERCH_LOOK_PAUSE     = 12,
    CROW_PERCH_HOP_OUT        = 13,
    CROW_PERCH_HOP_RETURN     = 14
};

enum CrowTakeoffUpStep {
    CROW_TAKEOFF_UP_INIT        = 0,
    CROW_TAKEOFF_UP_BOOST_1     = 1,
    CROW_TAKEOFF_UP_BOOST_2     = 2,
    CROW_TAKEOFF_UP_BOOST_3     = 3,
    CROW_TAKEOFF_UP_CLIMB_FINAL = 4,
    CROW_TAKEOFF_UP_STEP        = 5
};

enum CrowTakeoffDropStep {
    CROW_TAKEOFF_DROP_INIT = 0,
    CROW_TAKEOFF_DROP_DIVE = 1,
    CROW_TAKEOFF_DROP_STEP = 2,
    CROW_TAKEOFF_DROP_DONE = 3
};

enum CrowLandStep {
    CROW_LAND_APPROACH_INIT = 0,
    CROW_LAND_DESCEND       = 1,
    CROW_LAND_FLARE_INIT    = 2,
    CROW_LAND_FLARE_MID     = 3,
    CROW_LAND_TOUCHDOWN     = 4,
    CROW_LAND_FLARE_STEP    = 5,
    CROW_LAND_SETTLE_TURN   = 6
};

enum CrowStunStep {
    CROW_STUN_INIT        = 0,
    CROW_STUN_AIR_ANIM    = 1,
    CROW_STUN_FALL        = 2,
    CROW_STUN_GROUND_DAZE = 3,
    CROW_STUN_RECOVER     = 4
};

enum CrowPeckAttackStep {
    CROW_PECK_ATTACH_INIT = 0,
    CROW_PECK_STRIKE      = 1,
    CROW_PECK_HOLD        = 2,
    CROW_PECK_RISE        = 3,
    CROW_PECK_DIP         = 4,
    CROW_PECK_RELEASE     = 5
};

enum CrowDamageFallStep {
    CROW_DMG_FALL_INIT        = 0,
    CROW_DMG_FALL_AIR_ANIM    = 1,
    CROW_DMG_FALL_DROP        = 2,
    CROW_DMG_FALL_GROUND_DAZE = 3,
    CROW_DMG_FALL_RECOVER     = 4,
    CROW_DMG_FALL_DIE         = 5
};

enum CrowSpiralFallStep {
    CROW_SPIRAL_INIT     = 0,
    CROW_SPIRAL_AIR_ANIM = 1,
    CROW_SPIRAL_DROP     = 2,
    CROW_SPIRAL_SLIDE    = 3,
    CROW_SPIRAL_SETTLE   = 4,
    CROW_SPIRAL_DONE     = 5
};

enum CrowBlastThrowStep {
    CROW_BLAST_INIT        = 0,
    CROW_BLAST_LAUNCH_ANIM = 1,
    CROW_BLAST_FLY         = 2,
    CROW_BLAST_SLIDE       = 3,
    CROW_BLAST_WALL_DROP   = 4
};

enum CrowEventWaitStep {
    CROW_EV_WAIT_SILENT_INIT = 0,
    CROW_EV_WAIT_SILENT_POLL = 1,
    CROW_EV_WAIT_NOISE_INIT  = 2,
    CROW_EV_WAIT_NOISE_POLL  = 3
};

enum CrowEventWindowStep {
    CROW_EV_WINDOW_WAIT     = 0,
    CROW_EV_WINDOW_ENTRY    = 1,
    CROW_EV_WINDOW_FLY_ROOM = 2
};

enum CrowEventFlyInStep {
    CROW_EV_FLYIN_HIDE  = 0,
    CROW_EV_FLYIN_WAIT  = 1,
    CROW_EV_FLYIN_GLIDE = 2
};

enum CrowCorpseBleedStep {
    CROW_CORPSE_BLEED_INIT   = 0,
    CROW_CORPSE_BLEED_WAIT   = 1,
    CROW_CORPSE_BLEED_TWITCH = 2
};

enum CrowDeadFlutterStep {
    CROW_FLUTTER_INIT   = 0,
    CROW_FLUTTER_WAIT   = 1,
    CROW_FLUTTER_FLAP   = 2,
    CROW_FLUTTER_FALL   = 3,
    CROW_FLUTTER_SETTLE = 4,
    CROW_FLUTTER_DONE   = 5
};

enum CrowDeadPoolStep {
    CROW_POOL_INIT = 0,
    CROW_POOL_GROW = 1,
    CROW_POOL_DONE = 2
};

enum CrowPlayerPeckedStep {
    CROW_PL_PECKED_INIT         = 0,
    CROW_PL_PECKED_ENTER        = 1,
    CROW_PL_PECKED_LOOP         = 2,
    CROW_PL_PECKED_RELEASE_INIT = 3,
    CROW_PL_PECKED_RECOVER      = 4,
    CROW_PL_PECKED_DONE         = 5
};

void crow_perch_update(CrowPerchActor *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, CrowPerchActor *);
    extern s32 skelanim_step_euler_keyframe(CrowPerchActor *, s32, s32, s32);

    switch (arg0->routine.b.r2) {
    case CROW_PERCH_WAIT_INIT:
        arg0->action_timer = (actor_rand_u8() & 0xFF) % 100U;
        arg0->routine.b.r2 = 7;
        break;
    case CROW_PERCH_CAW_INIT:
        arg0->anim_cmd.w = (((u8)((actor_rand_u8() & 0xFF) % 5U)) << 16) + 0x700;
        arg0->action_timer = 5;
        arg0->routine.b.r2 = 10;
        break;
    case CROW_PERCH_LOOK_FWD_INIT:
        arg0->anim_cmd.w = 0x01000700;
        arg0->routine.b.r2 = 8;
        break;
    case CROW_PERCH_LOOK_REV_INIT:
        arg0->anim_cmd.w = 0x01000700;
        arg0->routine.b.r2 = 9;
        break;
    case CROW_PERCH_LOOK_HOLD_INIT:
        arg0->anim_cmd.w = 0x01000700;
        arg0->routine.b.r2 = 11;
        break;
    case CROW_PERCH_RUFFLE_INIT:
        arg0->anim_cmd.w = (((u8)((actor_rand_u8() & 0xFF) % 7U)) << 16) + 0x02000700;
        arg0->routine.b.r2 = 8;
        break;
    case CROW_PERCH_HOP_INIT:
        arg0->anim_cmd.w = 0x0A000700;
        arg0->action_timer = ((actor_rand_u8() & 0xFF) % 5U) + 15;
        arg0->routine.b.r2 = 13;
        arg0->swoop_target_y = arg0->pos_x;
        arg0->saved_pos_z = arg0->pos_z;
        break;
    case CROW_PERCH_IDLE_TIMER:
        if (arg0->action_timer == 0) {
            arg0->next_step = (actor_rand_u8() & 0xFF) % 7U;
            if (arg0->next_step == 6) {
                if (!(actor_rand_u8() & 0xF)) {
                    arg0->routine.b.r2 = 6;
                } else {
                    arg0->routine.b.r2 = 0;
                }
            } else {
                arg0->routine.b.r2 = arg0->next_step;
            }
        }
        arg0->action_timer--;
        break;
    case CROW_PERCH_PLAY_ANIM_REV:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10200)) {
            arg0->routine.b.r2 = 0;
        }
        break;
    case CROW_PERCH_CAW_DELAY:
        if (--arg0->action_timer == 0xFF && !(arg0->crow_flags & 0x20) && (actor_rand_u8() & 1)) {
            sndmgr_queue_actor_sfx(6, arg0);
        }
    case CROW_PERCH_PLAY_ANIM:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200)) {
            arg0->routine.b.r2 = 0;
        }
        break;
    case CROW_PERCH_LOOK_OPEN:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200)) {
            arg0->routine.b.r2 = 12;
            arg0->action_timer = (actor_rand_u8() & 0xFF) % 100U;
        }
        break;
    case CROW_PERCH_LOOK_PAUSE:
        if (arg0->action_timer == 0) {
            arg0->routine.b.r2 = 3;
        }
        arg0->action_timer--;
        break;
    case CROW_PERCH_HOP_OUT:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10200);
        crow_sync_perch_pos(arg0);
        if (arg0->anim_cmd.b.b1 == arg0->action_timer) {
            arg0->routine.b.r2 = 14;
            arg0->anim_cmd.w = ((0x27 - arg0->action_timer) << 16) + 0x0A000700;
        }
        break;
    case CROW_PERCH_HOP_RETURN:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200)) {
            arg0->routine.b.r2 = 0;
            arg0->pos_x = arg0->swoop_target_y;
            arg0->pos_z = arg0->saved_pos_z;
        } else {
            crow_sync_perch_pos(arg0);
        }
        break;
    }
}

void crow_takeoff_delay_check(void) {

}

void crow_takeoff_delay_update(void *arg0) {
    extern s32 actor_rand_u8();

    u8 temp_v0;
    switch (*(u8 *)((s8 *)(arg0) + (6))) {
    case CROW_STEP_INIT:
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = (u8) (actor_rand_u8() & 7);
    case CROW_STEP_RUN:
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = temp_v0;
        if (temp_v0 == 0xFF) {
            if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x40) {
                crow_set_substate(arg0, 3);
            } else {
                crow_set_substate(arg0, 2);
            }
        }
        break;
    }
}

void crow_takeoff_up_check(void) {

}

void crow_takeoff_up_update(CrowTakeoffUpActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_yz(CrowTakeoffUpActor *, s32, s32);
    extern void actor_turn_toward_xz(CrowTakeoffUpActor *, s32, s32, s32);
    extern s32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, CrowTakeoffUpActor *);
    extern s32 skelanim_step_euler_keyframe(CrowTakeoffUpActor *, s32, s32, s32);
    extern CrowTakeoffUpGameState g_game_state;

    s32 pad[2];
    s32 r;

    switch (arg0->step) {
    case CROW_TAKEOFF_UP_INIT:
        r = actor_rand_u8() & 7;
        if (actor_rand_u8() & 1) {
            sndmgr_queue_actor_sfx(1, arg0);
        }
        if (!(actor_rand_u8() & 7)) {
            crow_spawn_feathers_fx(arg0, 1);
        }
        arg0->anim_cmd = (r << 16) + 0x07000700;
        arg0->wall_hit_cnt = 0;
        arg0->vel_x = (actor_rand_u8() & 0x1F) + 0x64;
        arg0->vel_y = -10;
        arg0->action_timer = 9 - r;
        arg0->next_step = 1;
        arg0->step = 5;
        arg0->crow_flags |= 1;
        goto case_5;
    case CROW_TAKEOFF_UP_BOOST_1:
        arg0->vel_y = -0x50;
        arg0->action_timer = 6;
        arg0->next_step = 2;
        arg0->step = 5;
        goto case_5;
    case CROW_TAKEOFF_UP_BOOST_2:
        if (actor_rand_u8() & 1) {
            sndmgr_queue_actor_sfx(1, arg0);
        }
        arg0->vel_y = -0x3C;
        arg0->action_timer = 4;
        arg0->next_step = 3;
        arg0->step = 5;
        goto case_5;
    case CROW_TAKEOFF_UP_BOOST_3:
        arg0->vel_y = -0x64;
        arg0->action_timer = 9;
        arg0->next_step = 4;
        arg0->step = 5;
        goto case_5;
    case CROW_TAKEOFF_UP_CLIMB_FINAL:
        if (!(actor_rand_u8() & 7)) {
            crow_spawn_feathers_fx(arg0, 1);
        }
        arg0->vel_y = -0x50;
        arg0->action_timer = 0xFF;
        arg0->step = 5;
    case CROW_TAKEOFF_UP_STEP:
    case_5:
        if (--arg0->action_timer == 0) {
            arg0->step = arg0->next_step;
        }
        if (actor_rand_u8() & 1) {
            s32 ax = arg0->pos_x;
            s32 x = g_game_state.player_pos_x - ax;
            s32 az = arg0->pos_z;
            actor_turn_toward_xz(arg0, x, g_game_state.player_pos_z - az, 0x20);
        } else {
            actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x20);
        }
        actor_apply_local_vel_yz(arg0, 0, 0);
        if (arg0->vel_x < 0x12C) {
            arg0->vel_x++;
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            crow_set_substate(arg0, 4);
        }
        break;
    }
}

void crow_takeoff_drop_check(void) {

}

void crow_takeoff_drop_update(CrowTakeoffDropActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_yz(CrowTakeoffDropActor *, s32, s32);
    extern void actor_turn_toward_xz(CrowTakeoffDropActor *, s32, s32, u8);
    extern s32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, CrowTakeoffDropActor *);
    extern s32 skelanim_step_euler_keyframe(CrowTakeoffDropActor *, s32, s32, s32);
    extern CrowTakeoffDropGameState g_game_state;

    switch (arg0->step) {
    case CROW_TAKEOFF_DROP_INIT:
        arg0->attr_flags &= ~0x40;
        if (actor_rand_u8() & 1) {
            sndmgr_queue_actor_sfx(1, arg0);
        }
        arg0->anim_cmd = ((actor_rand_u8() & 7) << 16) + 0x06000700;
        arg0->wall_hit_cnt = 0;
        arg0->vel_x = (actor_rand_u8() & 7) + 0x3C;
        arg0->action_timer = 0xC;
        arg0->vel_y = 0;
        arg0->turn_step = 0;
        arg0->next_step = 1;
        arg0->step = 2;
        arg0->crow_flags |= 1;
        goto case_2;
    case CROW_TAKEOFF_DROP_DIVE:
        arg0->flags &= ~8;
        arg0->invuln_timer &= ~0x80;
        arg0->vel_x = (actor_rand_u8() & 7) | 0x50;
        arg0->vel_y = 0x50;
        arg0->action_timer = 0xFF;
        arg0->turn_step = 0x20;
        arg0->step = 2;
    case CROW_TAKEOFF_DROP_STEP:
    case_2:
        actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, arg0->turn_step);
        actor_apply_local_vel_yz(arg0, 0, 0);
        if (arg0->vel_x < 0x12C) {
            arg0->vel_x++;
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->step = 3;
        }
        if (--arg0->action_timer == 0xFF) {
            arg0->step = arg0->next_step;
        }
        break;
    case CROW_TAKEOFF_DROP_DONE:
        crow_set_substate(arg0, 4);
        break;
    }
}

void crow_fly_level_check(void *arg0) {
    extern s32 actor_rand_u8();
    extern CrowFlyGameState g_game_state;

    if (*(u32 *)((u8 *)arg0 + 0x28C) >= 0x1C21U) {
        if (actor_rand_u8() & 1) {
            crow_set_substate(arg0, 7);
        } else {
            crow_set_substate(arg0, 8);
        }
    }
    if (!(actor_rand_u8() & 0xF)) {
        *(s16 *)((u8 *)arg0 + 0x1F4) = actor_rand_u8() & 0x3F;
        if (g_game_state.player_ground_y - 0xE10 < *(s32 *)((u8 *)arg0 + 0x2C)) {
            crow_set_substate(arg0, 5);
        } else {
            crow_set_substate(arg0, 6);
        }
    }
    crow_check_wall_avoid(arg0);
    if (g_game_state.player_hp_state < 0 && *(s8 *)((u8 *)arg0 + 0x2BD) <= 0) {
        crow_check_player_dead_land(arg0);
    } else {
        crow_check_attack_trigger(arg0);
        crow_check_scatter_flag(arg0);
    }
}

void crow_fly_level_update(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_yz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    s32 pad[2];

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case CROW_STEP_INIT:
        if (actor_rand_u8() & 1) {
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0x03000700;
            *(u8 *)((u8 *)arg0 + 0x2B4) = 2;
        } else {
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0x04000700;
            if (!(actor_rand_u8() & 7)) {
                crow_spawn_feathers_fx(arg0, 1);
            }
            *(u8 *)((u8 *)arg0 + 0x2B4) = 3;
        }
        *(u8 *)((u8 *)arg0 + 0x2B5) = actor_rand_u8() & 0x1F;
        *(s16 *)((u8 *)arg0 + 0x1E2) = 0;
        *(u8 *)((u8 *)arg0 + 6) = 1;
    case CROW_STEP_RUN:
        actor_turn_toward_xz(arg0, *(s16 *)((u8 *)arg0 + 0x260), *(s16 *)((u8 *)arg0 + 0x262), 0x20);
        actor_apply_local_vel_yz(arg0, 0, 0);
        if (*(s16 *)((u8 *)arg0 + 0x1E0) < 0x12C) {
            *(s16 *)((u8 *)arg0 + 0x1E0) += *(u8 *)((u8 *)arg0 + 0x2B4);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (--(*(u8 *)((u8 *)arg0 + 0x2B5)) == 0xFF) {
            *(u8 *)((u8 *)arg0 + 6) = 0;
        }
        break;
    }
}

void crow_fly_climb_check(CrowClimbActor *arg0) {
    extern CrowClimbGameState g_game_state;

    if (arg0->pos_y < g_game_state.player_ground_y - 0x12C0) {
        crow_set_substate(arg0, 4);
    }
    if (--arg0->phase_timer == -1) {
        crow_set_substate(arg0, 4);
    }
    crow_check_wall_avoid(arg0);
    if (g_game_state.player_hp_state < 0 && arg0->alert_timer <= 0) {
        crow_check_player_dead_land(arg0);
        return;
    }
    crow_check_attack_trigger(arg0);
    crow_check_scatter_flag(arg0);
}

void crow_fly_climb_update(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_yz();
    extern s32 actor_turn_toward_xz();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case CROW_STEP_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000700;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = -0x28;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;

    case CROW_STEP_RUN:
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = temp_v0;
        if (temp_v0 == 0xFF) {
            (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 9U;
        }
        actor_turn_toward_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x20);
        actor_apply_local_vel_yz(arg0, 0, 0);
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) < 0x12C) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x1E0))) + 2);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        return;
    }
}

void crow_fly_descend_check(void *arg0) {
    extern CrowFlyGameState g_game_state;

    if (g_game_state.player_ground_y - 0x708 < *(s32 *)((u8 *)arg0 + 0x2C)) {
        crow_set_substate(arg0, 4);
    }
    if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == -1) {
        crow_set_substate(arg0, 4);
    }
    crow_check_wall_avoid(arg0);
    if (g_game_state.player_hp_state < 0 && *(s8 *)((u8 *)arg0 + 0x2BD) <= 0) {
        crow_check_player_dead_land(arg0);
    } else {
        crow_check_attack_trigger(arg0);
        crow_check_scatter_flag(arg0);
    }
}

void crow_fly_descend_update(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_yz();
    extern s32 actor_turn_toward_xz();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case CROW_STEP_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03000700;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0x28;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;

    case CROW_STEP_RUN:
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = temp_v0;
        if (temp_v0 == 0xFF) {
            (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0xFU;
        }
        actor_turn_toward_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x20);
        actor_apply_local_vel_yz(arg0, 0, 0);
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) < 0x12C) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x1E0))) + 1);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        return;
    }
}

void crow_land_check(void) {

}

void crow_land_update(CrowLandActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_yz(CrowLandActor *, s32, s32);
    extern void actor_turn_toward_xz(CrowLandActor *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, CrowLandActor *);
    extern s32 skelanim_step_euler_keyframe(CrowLandActor *, s32, s32, s32);
    extern CrowLandGameState g_game_state;

    SVECTOR sv;

    switch (arg0->routine.b.b2) {
    case CROW_LAND_APPROACH_INIT:
        arg0->anim_cmd = 0x03000700;
        arg0->vel_x = 0x32;
        arg0->vel_y = 0x78;
        arg0->wall_hit_cnt = 0;
        arg0->action_timer = 0;
        arg0->routine.b.b2 = 1;
    case CROW_LAND_DESCEND:
        if (--arg0->action_timer == 0xFF) {
            if (actor_rand_u8() & 1) {
                sndmgr_queue_actor_sfx(1, arg0);
            }
            arg0->action_timer = 0xF;
        }
        sv.vx = arg0->pos_x;
        sv.vy = arg0->pos_y;
        sv.vz = arg0->pos_z;
        actor_apply_local_vel_yz(arg0, 0, 0);
        {
            s32 y = arg0->ground_y - 0xFA;
            if (arg0->pos_y - y >= -0x12B) {
                arg0->routine.b.b2 = 2;
            }
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case CROW_LAND_FLARE_INIT:
        arg0->anim_cmd = 0x0A000700;
        if (actor_rand_u8() & 1) {
            sndmgr_queue_actor_sfx(1, arg0);
        }
        arg0->vel_x = 0x32;
        arg0->vel_y = 0xF;
        arg0->action_timer = 0xF;
        arg0->next_step = 3;
        arg0->routine.b.b2 = 5;
        goto lbl_5;
    case CROW_LAND_FLARE_MID:
        if (actor_rand_u8() & 1) {
            sndmgr_queue_actor_sfx(1, arg0);
        }
        arg0->action_timer = 5;
        arg0->next_step = 4;
        arg0->routine.b.b2 = 5;
        goto lbl_5;
    case CROW_LAND_TOUCHDOWN:
        arg0->vel_x = 0xA;
        arg0->action_timer = 0xFF;
        arg0->vel_y = 0;
        arg0->routine.b.b2 = 5;
        arg0->pos_y = arg0->ground_y - 0xFA;
    case CROW_LAND_FLARE_STEP:
    lbl_5:
        if (--arg0->action_timer == 0) {
            arg0->routine.b.b2 = arg0->next_step;
        }
        sv.vx = arg0->pos_x;
        sv.vy = arg0->pos_y;
        sv.vz = arg0->pos_z;
        actor_apply_local_vel_yz(arg0, 0, 0);
        if (arg0->pos_y > arg0->ground_y - 0xFA) {
            arg0->pos_y = arg0->ground_y - 0xFA;
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->vel_x = 0xA;
            arg0->routine.b.b2 = 6;
            arg0->anim_cmd = 0x08000700;
        }
        break;
    case CROW_LAND_SETTLE_TURN:
        actor_turn_toward_xz(arg0, arg0->target_x, arg0->target_z, 0x60);
        actor_apply_local_vel_yz(arg0, 0, 0);
        arg0->pos_y = arg0->ground_y - 0xFA;
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            if (g_game_state.player_hp_state < 0 && arg0->alert_timer <= 0) {
                crow_set_substate(arg0, 0);
            } else {
                arg0->phase_timer = (actor_rand_u8() & 0xFF) * 2;
                crow_set_substate(arg0, 2);
            }
        }
        break;
    }
}

void crow_circle_check(void *arg0) {

    crow_check_scatter_flag(arg0);
}

void crow_circle_update(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_yz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_calc_turn_step_xz();
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    s32 pad[2];
    s32 var_s1;
    s8 temp_v0;
    s8 temp_v0_2;
    u8 *var_s2;

    switch ((*(u8 *)((s8 *)(arg0) + (6)))) {
    case CROW_STEP_INIT:
        if (!(actor_rand_u8() & 7)) {
            crow_spawn_feathers_fx(arg0, 1);
        }
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000700;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = (u8) (actor_rand_u8() & 0x3F);
        (*(u8 *)((s8 *)(arg0) + (0x2B6))) = 0U;
        (*(s8 *)((s8 *)(arg0) + (0x2B9))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    case CROW_STEP_RUN:
        var_s2 = (u8 *)arg0 + 0x2B4;
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2B6))) - 1;
        var_s2[2] = temp_v0;
        if ((temp_v0 & 0xFF) == 0xFF) {
            (*(u8 *)((s8 *)(arg0) + (0x2B6))) = 0xEU;
        }
        actor_turn_toward_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x60);
        var_s1 = 0;
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + (s8) (*(u8 *)((s8 *)(arg0) + (0x2B4))));
        actor_apply_local_vel_yz(arg0, 0, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if ((actor_calc_turn_step_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x60) == 0) || (temp_v0_2 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1, var_s2[1] = temp_v0_2, ((temp_v0_2 & 0xFF) == 0xFF))) {
            var_s1 = 1;
        }
        if (var_s1 != 0) {
            crow_set_substate(arg0, 4);
        }
        break;
    }
}

void crow_recover_perch_check(void) {

}

void crow_recover_perch_update(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_turn_toward_xz();
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case CROW_STEP_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08000700;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;

    case CROW_STEP_RUN:
        actor_turn_toward_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x60);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) (actor_rand_u8() & 0xF);
            crow_set_substate(arg0, 0);
        }
        return;
    }
}

void crow_wall_stun_check(void) {

}

void crow_wall_stun_update(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    SVECTOR sp10;
    s32 tmp;

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case CROW_STUN_INIT:
        sndmgr_queue_actor_sfx(3, arg0);
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x09000700;
        *(s16 *)((s8 *)arg0 + 0x1E2) = 0;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0;
        *(s16 *)((s8 *)arg0 + 0x2C0) = 0;
        *(s8 *)((s8 *)arg0 + 0x2B9) = 0;
        *(u8 *)((s8 *)arg0 + 6) = 1;
    case CROW_STUN_AIR_ANIM:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            *(u8 *)((s8 *)arg0 + 6) = 2;
        }
    case CROW_STUN_FALL:
        *(s16 *)((s8 *)arg0 + 0x2C0) += 0x14;
        *(s32 *)((s8 *)arg0 + 0x2C) += *(s16 *)((s8 *)arg0 + 0x2C0);
        sp10.vx = *(s16 *)((s8 *)arg0 + 0x2A);
        sp10.vy = *(s16 *)((s8 *)arg0 + 0x2E);
        sp10.vz = *(s16 *)((s8 *)arg0 + 0x32);
        tmp = *(s16 *)((s8 *)arg0 + 0x25E) - 0xFA;
        if (tmp < *(s32 *)((s8 *)arg0 + 0x2C)) {
            sndmgr_queue_actor_sfx(5, arg0);
            *(s32 *)((s8 *)arg0 + 0x2C) = tmp;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0x0B000700;
            *(u8 *)((s8 *)arg0 + 0x2B5) = actor_rand_u8() & 0xF;
            *(s16 *)((s8 *)arg0 + 0x68) = 0;
            *(u8 *)((s8 *)arg0 + 6) = 3;
        }
        break;
    case CROW_STUN_GROUND_DAZE:
        if (--(*(u8 *)((s8 *)arg0 + 0x2B5)) == 0xFF) {
            *(u8 *)((s8 *)arg0 + 6) = 4;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        *(u8 *)((s8 *)arg0 + 0x1E9) -= 1;
        break;
    case CROW_STUN_RECOVER:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            crow_set_state(arg0, 1, 9);
        }
        break;
    }
}

void crow_swoop_shove_check(void *arg0) {
    extern s32 actor_calc_turn_step_xz();
    extern CrowSwoopCheckGameState g_game_state;

    if ((actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x60) != 0) || !((*(u16 *)((s8 *)(arg0) + (0x2C6))) & 2)) {
        crow_set_substate(arg0, 4);
    }
    crow_check_scatter_flag(arg0);
}

void crow_swoop_shove_update(CrowSwoopShoveActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_yz(CrowSwoopShoveActor *, s32, s32);
    extern void actor_turn_toward_xz(CrowSwoopShoveActor *, s32, s32, s32);
    extern s32 actor_rand_u8(void);
    extern s32 blk_path_pick_random_zone(void);
    extern void sndmgr_queue_actor_sfx(s32, CrowSwoopShoveActor *);
    extern s32 skelanim_step_euler_keyframe(CrowSwoopShoveActor *, s32, s32, s32);
    extern CrowSwoopShoveGameState g_game_state;

    switch (arg0->step) {
    case CROW_STEP_INIT:
        arg0->anim_cmd = 0x04000700;
        {
            s16 t = g_game_state.player_ground_y - 0xA8C;
            s32 d = t - arg0->pos_y;
            do { arg0->swoop_target_y = t; } while (0);
            if (d < 0) {
                arg0->next_step = 0;
            } else {
                arg0->next_step = 1;
            }
        }
        arg0->vel_y = 0;
        arg0->action_timer = 0;
        arg0->step = 1;
    case CROW_STEP_RUN:
        if (--arg0->action_timer == 0xFF) {
            sndmgr_queue_actor_sfx(1, arg0);
            arg0->turn_step = 0xE;
        }
        actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x60);
        if (arg0->vel_x < 0x12C) {
            arg0->vel_x += 5;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (arg0->next_step == 0) {
            if (arg0->pos_y > arg0->swoop_target_y) {
                arg0->pos_y -= 0x28;
            }
        } else {
            if (arg0->pos_y < arg0->swoop_target_y) {
                arg0->pos_y += 0x28;
            }
        }
        if (arg0->col_slot == 0) {
            s32 c0 = arg0->swoop_target_y;
            if (c0 - arg0->pos_y > -0x168 && c0 - arg0->pos_y < 0x168) {
                if (arg0->vel_x >= 0xE7) {
                    crow_set_substate(arg0, 0xC);
                    return;
                }
                arg0->roam_timer = actor_rand_u8() & 0x7F;
                arg0->roam_zone_id = blk_path_pick_random_zone();
                crow_set_substate(arg0, 8);
                return;
            }
            if ((((u32)arg0) << 1) & 1U) {
                c0 = arg0->swoop_target_y;
                arg0->swoop_target_y = c0;
            }
        } else {
            actor_apply_local_vel_yz(arg0, 0, 0);
        }
        break;
    }
}

void crow_swoop_impact_check(void *arg0) {

    crow_check_scatter_flag(arg0);
}

void crow_swoop_impact_update(CrowSwoopImpactActor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_calc_turn_step_xz(CrowSwoopImpactActor *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, CrowSwoopImpactActor *);
    extern s32 skelanim_step_euler_keyframe(CrowSwoopImpactActor *, s32, s32, s32);
    extern CrowSwoopImpactActor g_player_actor;

    CrowImpactVec3s sv;
    s32 y;

    switch (arg0->step) {
    case CROW_STUN_INIT:
        if ((u8)actor_same_facing_hemi(arg0, &g_player_actor) != 0) {
            crow_set_state(&g_player_actor, 2, 1);
        } else {
            crow_set_state(&g_player_actor, 2, 0);
        }
        pad_rumble_add_small(4, 0);
        pad_rumble_add_large(0xA, 0x96, 0);
        sndmgr_queue_actor_sfx(4, arg0);
        arg0->anim_cmd.w = 0x09000700;
        arg0->vel_y = 0;
        arg0->vel_x = 0;
        arg0->player_bump_cnt = 0;
        arg0->swoop_target_y = 0;
        arg0->step = 1;
    case CROW_STUN_AIR_ANIM:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->step = 2;
        }
    case CROW_STUN_FALL:
        arg0->swoop_target_y += 0x14;
        arg0->pos_y += arg0->swoop_target_y;
        sv.vx = arg0->pos_x_lo;
        sv.vy = (u16)(arg0->pos_y & 0xFFFF);
        sv.vz = arg0->pos_z_lo;
        y = arg0->ground_y - 0xFA;
        if (y < arg0->pos_y) {
            sndmgr_queue_actor_sfx(5, arg0);
            arg0->pos_y = y;
            arg0->anim_cmd.w = 0x0B000700;
            arg0->action_timer = actor_rand_u8() & 0xF;
            arg0->step = 3;
        }
        break;
    case CROW_STUN_GROUND_DAZE:
        if (--arg0->action_timer == 0xFF) {
            arg0->step = 4;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        arg0->anim_cmd.b.b1--;
        break;
    case CROW_STUN_RECOVER:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            if (actor_calc_turn_step_xz(arg0, arg0->target_x, arg0->target_z, 0x400) == 0) {
                crow_set_substate(arg0, 9);
            } else {
                arg0->phase_timer = actor_rand_u8() & 0xF;
                crow_set_substate(arg0, 0);
            }
        }
        break;
    }
}

void crow_swoop_peck_check(void *arg0) {
    extern s32 actor_calc_turn_step_xz();
    extern CrowPeckCheckGameState g_game_state;

    if ((actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0xC0) != 0) || !((*(u16 *)((s8 *)(arg0) + (0x2C6))) & 2)) {
        crow_set_collision_radius(arg0, 0x15E);
        crow_set_substate(arg0, 4);
    }
    crow_check_scatter_flag(arg0);
}

void crow_swoop_peck_update(CrowSwoopPeckActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_yz(CrowSwoopPeckActor *, s32, s32);
    extern void actor_turn_toward_xz(CrowSwoopPeckActor *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, CrowSwoopPeckActor *);
    extern void skelanim_step_euler_keyframe(CrowSwoopPeckActor *, s32, s32, s32);
    extern CrowSwoopPeckGameState g_game_state;

    s32 d;

    switch (arg0->step) {
    case CROW_STEP_INIT:
        arg0->anim_cmd = 0x04000700;
        arg0->swoop_target_y = g_game_state.player_ground_y - ((g_game_state.event_flags >= 0) ? 0xB40 : 0xA8C);
        if (arg0->swoop_target_y - arg0->pos_y < 0) {
            arg0->next_step = 0;
        } else {
            arg0->next_step = 1;
        }
        arg0->vel_x = 0;
        arg0->vel_y = 0;
        arg0->vel_z = 0;
        arg0->rot_x = 0;
        arg0->rot_z = 0;
        arg0->action_timer = 0;
        arg0->step = 1;
    case CROW_STEP_RUN:
        if (--arg0->action_timer == 0xFF) {
            sndmgr_queue_actor_sfx(1, arg0);
            arg0->turn_step = 0xE;
        }
        if (arg0->crow_flags & 4) {
            actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x60);
            if (arg0->vel_x < 0x12C) {
                arg0->vel_x += 4;
            }
        } else {
            actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x180);
            if (arg0->vel_x < 0x12C) {
                arg0->vel_x += 0xC;
            }
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        d = arg0->swoop_target_y - arg0->pos_y;
        if (d < -0x3C || d > 0x3C) {
            if (d < -0x3C) {
                arg0->pos_y -= 0x3C;
            } else if (d > 0x3C) {
                arg0->pos_y += 0x3C;
            }
        }
        if (arg0->dist_to_player < 0x384U) {
            crow_set_collision_radius(arg0, 0x64);
        }
        if (arg0->dist_to_player < 0x28AU) {
            d = arg0->swoop_target_y;
            if (d - arg0->pos_y > -100 && d - arg0->pos_y < 100) {
                crow_set_substate(arg0, 0xE);
            }
        } else {
            actor_apply_local_vel_yz(arg0, 0, 0);
        }
        break;
    }
}

void crow_peck_attack_check(void *arg0) {

    crow_check_scatter_flag(arg0);
}

void crow_peck_attack_update(CrowPeckAttackActor *arg0, s32 arg1, s32 arg2) {
    extern void esp_spawn_basic(u32, s32, void *, CrowPeckVec3s *);

    extern void actor_turn_toward_xz(CrowPeckAttackActor *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern s32 blk_path_pick_random_zone(void);
    extern void sndmgr_queue_actor_sfx(s32, CrowPeckAttackActor *);
    extern void skelanim_step_euler_keyframe(CrowPeckAttackActor *, s32, s32, s32);
    extern CrowPeckGameState g_game_state;
    extern s32 g_player_actor;

    CrowPeckVec3s pos;
    s32 r;

    if (g_game_state.player_block.player_hp_state <= 0) {
        arg0->peck_state[0] = 0;
    } else {
        arg0->peck_state[0] = 1;
    }

    switch (arg0->step) {
    case CROW_PECK_ATTACH_INIT:
        if (g_game_state.player_block.player_hp_state < 0) {
            goto case_5;
        }
        arg0->vel_x = 0;
        arg0->vel_y = 0;
        arg0->vel_z = 0;
        arg0->rot_x = 0;
        arg0->rot_z = 0;
        if (arg0->crow_flags & 4) {
            crow_alert_flock(8);
            crow_alert_flock(0x40);
            crow_set_state(&g_player_actor, 5, 0);
            g_game_state.player_block.player_grabber_actor = arg0;
            g_game_state.player_block.player_grapple_anim_a = arg0->grapple_anim_a;
            g_game_state.player_block.player_grapple_anim_b = arg0->grapple_anim_b;
        }
        arg0->pos_y = arg0->swoop_target_y;
        actor_turn_toward_xz(arg0, g_game_state.player_block.player_pos_x, g_game_state.player_block.player_pos_z, 0x800);
        arg0->anim_cmd = 0x05000700;
        arg0->peck_state[1] = 0x64;
        arg0->vel_x = 0x12C;
        arg0->peck_state[2] = 0;
        arg0->step = 1;
    case CROW_PECK_STRIKE:
        if (arg0->crow_flags & 4) {
            pad_rumble_add_small(6, 0);
            pad_rumble_add_large(4, 0x96, 1);
            pos.vx = arg0->pos_x_lo;
            pos.vy = *(u16 *)((u8 *)arg0 + 0x2E) + 0x1F4;
            pos.vz = arg0->pos_z_lo;
            esp_spawn_basic(0x11000, arg0->rot_y, &k_gte_identity_mtx, &pos);
            if (!(actor_rand_u8() & 3)) {
                crow_spawn_feathers_fx(arg0, 1);
            }
            sndmgr_queue_actor_sfx(2, arg0);
            r = pl_apply_damage(5, arg0->peck_state[0]);
            if (r == 1) {
                goto case_5;
            }
            if (r == 2) {
                crow_alert_flock(0x80);
                goto case_5;
            }
        } else {
            if (!(actor_rand_u8() & 7)) {
                crow_spawn_feathers_fx(arg0, 1);
            }
        }
        arg0->peck_state[3] = 4;
        arg0->step = 2;
    case CROW_PECK_HOLD:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        {
            s32 n = actor_check_struggle_input();
            arg0->peck_state[1]--;
            arg0->peck_state[1] -= n * 3;
        }
        if ((s8)arg0->peck_state[1] < 0) {
            goto case_5;
        }
        {
            u8 *p = arg0->peck_state;
            if ((p[3] = arg0->peck_state[3] - 1) == 0xFF) {
                arg0->swoop_target_y = 0x96;
                arg0->peck_state[3] = p[2] = (actor_rand_u8() & 7) + 2;
                arg0->step = 3;
            }
        }
        break;
    case CROW_PECK_RISE:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        {
            s32 n = actor_check_struggle_input();
            arg0->peck_state[1]--;
            arg0->peck_state[1] -= n * 3;
        }
        if ((s8)arg0->peck_state[1] < 0) {
            goto case_5;
        }
        arg0->pos_y -= arg0->swoop_target_y;
        arg0->swoop_target_y -= 0xF;
        if (--arg0->peck_state[2] == 0xFF) {
            arg0->step = 4;
        }
        break;
    case CROW_PECK_DIP:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        {
            s32 n = actor_check_struggle_input();
            arg0->peck_state[1]--;
            arg0->peck_state[1] -= n * 3;
        }
        if ((s8)arg0->peck_state[1] < 0) {
            goto case_5;
        }
        arg0->swoop_target_y += 0xF;
        arg0->pos_y += arg0->swoop_target_y;
        if (--arg0->peck_state[3] == 0xFF) {
            arg0->anim_cmd = 0x05000700;
            arg0->step = 1;
            arg0->peck_state[2] = 7;
        }
        break;
    case CROW_PECK_RELEASE:
    case_5:
        arg0->roam_timer = actor_rand_u8() & 0x7F;
        arg0->roam_zone_id = blk_path_pick_random_zone();
        crow_set_substate(arg0, 4);
        if (arg0->crow_flags & 4) {
            crow_set_collision_radius(arg0, 0x15E);
            crow_alert_flock(0x10);
            g_game_state.player_block.player_routine_2 = 3;
        }
        break;
    }
}

s32 crow_damage_dispatch(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 blk_path_update_enemy_route();

    blk_path_update_enemy_route(arg0, (s32) &g_player_pos, 0, 0);
    return ((s32 (*)(s32, s32, s32)) (&k_crow_damage_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void crow_damage_fall(CrowDamageFallActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s16);
    extern s32 actor_atan2_xz(s16, s16, s16, s16);
    extern s32 actor_calc_turn_step_xz(void *, s16, s16, s32);
    extern u32 actor_rand_u8(void);
    extern void actor_set_defeated_flag(void *);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern CrowDamageFallGameState g_game_state;

    CrowVec3s sv;
    s32 tmp;

    switch (arg0->step) {
    case CROW_DMG_FALL_INIT:
        sndmgr_queue_actor_sfx(3, arg0);
        arg0->anim_cmd.word = 0x09000700;
        arg0->vel_y = 0;
        arg0->vel_x = 0;
        arg0->sub.wall_cnt = 0;
        arg0->sub.fall_vel_y = 0;
        tmp = (s16)actor_atan2_xz(g_game_state.player_pos_x, g_game_state.player_pos_z, arg0->pos_x, arg0->pos_z);
        arg0->sub.knock_yaw = tmp - arg0->rot_y;
        g_game_state.player_actor->vel_x = 0x64;
        if (actor_rand_u8() & 1) {
            arg0->sub.roll_vel = 0xC8;
        } else {
            arg0->sub.roll_vel = -0xC8;
        }
        crow_spawn_blood_fx(arg0);
        crow_spawn_feathers_fx(arg0, (actor_rand_u8() & 1) | 2);
        arg0->sub.feather_cnt_a = 3;
        arg0->sub.feather_cnt_b = 3;
        arg0->step = 1;
    case CROW_DMG_FALL_AIR_ANIM:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->step = 2;
        }
    case CROW_DMG_FALL_DROP:
        {
            u8 *p = (u8 *)arg0 + 0x2B4;
            s8 t;
            t = arg0->sub.feather_cnt_a - 1;
            p[1] = t;
            if ((t & 0xFF) == 0xFF) {
                crow_spawn_feathers_fx(arg0, 1);
            }
            t = arg0->sub.feather_cnt_b - 1;
            p[2] = t;
            if ((t & 0xFF) == 0xFF) {
                crow_spawn_feathers_fx(arg0, 1);
            }
        }
        arg0->sub.fall_vel_y += 0x14;
        arg0->pos_y += arg0->sub.fall_vel_y;
        actor_apply_local_vel_xz(g_game_state.player_actor, arg0->sub.knock_yaw);
        if (arg0->sub.roll_vel < 0) {
            if (arg0->rot_z >= -0x7FF) {
                arg0->rot_z += arg0->sub.roll_vel;
            }
        } else {
            if (arg0->rot_z < 0x800) {
                arg0->rot_z += arg0->sub.roll_vel;
            }
        }
        sv.x = arg0->pos_x;
        sv.y = arg0->pos_y;
        sv.z = arg0->pos_z;
        tmp = arg0->ground_y - 0xFA;
        if (tmp < arg0->pos_y) {
            sndmgr_queue_actor_sfx(5, arg0);
            arg0->pos_y = tmp;
            arg0->anim_cmd.word = 0x0B000700;
            arg0->sub.feather_cnt_a = actor_rand_u8() & 0xF;
            arg0->rot_z = 0;
            if (arg0->hp < 0) {
                arg0->sub.feather_cnt_a = 0xB;
                actor_set_defeated_flag(arg0);
                arg0->step = 5;
            } else {
                arg0->step = 3;
            }
        }
        break;
    case CROW_DMG_FALL_GROUND_DAZE:
        if (--arg0->sub.feather_cnt_a == 0xFF) {
            arg0->step = 4;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        arg0->anim_cmd.b.frame--;
        break;
    case CROW_DMG_FALL_RECOVER:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            if (actor_calc_turn_step_xz(arg0, arg0->target_x, arg0->target_z, 0x400) != 0) {
                crow_set_state(arg0, 1, 9);
            } else {
                arg0->phase_timer = actor_rand_u8() & 0xF;
                crow_set_state(arg0, 1, 0);
            }
        }
        break;
    case CROW_DMG_FALL_DIE:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (--arg0->sub.feather_cnt_a == 0xFF) {
            crow_set_state(arg0, 7, 0);
        }
        break;
    }
}

void crow_die_gib_burst(CrowGibBurstActor *arg0) {
    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern u8 actor_rand_u8(void);
    extern void actor_set_defeated_flag(CrowGibBurstActor *);
    extern CrowGibBurstGameState g_game_state;

    s32 pad[2];
    s32 ang;
    u32 r;

    arg0->vel_y = 0;
    ang = actor_atan2_xz(g_game_state.player_pos_x_lo, g_game_state.player_pos_z_lo, arg0->pos_x_lo, arg0->pos_z_lo);
    r = actor_rand_u8();
    crow_detach_part_gib(&arg0->parts[0], ang);
    if (r & 1) {
        crow_detach_part_gib(&arg0->parts[1], ang);
        crow_detach_part_gib(&arg0->parts[2], ang);
    } else {
        crow_scatter_part_gib(&arg0->parts[1], ang);
        crow_scatter_part_gib(&arg0->parts[2], ang);
    }
    if (r & 2) {
        crow_detach_part_gib(&arg0->parts[3], ang);
        crow_detach_part_gib(&arg0->parts[4], ang);
        crow_detach_part_gib(&arg0->parts[5], ang);
    } else {
        crow_scatter_part_gib(&arg0->parts[3], ang);
        crow_scatter_part_gib(&arg0->parts[4], ang);
        crow_scatter_part_gib(&arg0->parts[5], ang);
    }
    if (r & 4) {
        crow_detach_part_gib(&arg0->parts[6], ang);
        crow_detach_part_gib(&arg0->parts[7], ang);
        crow_detach_part_gib(&arg0->parts[8], ang);
    } else {
        crow_scatter_part_gib(&arg0->parts[6], ang);
        crow_scatter_part_gib(&arg0->parts[7], ang);
        crow_scatter_part_gib(&arg0->parts[8], ang);
    }
    crow_detach_part_gib(&arg0->parts[9], ang);
    crow_detach_part_gib(&arg0->parts[10], ang);
    if (r & 8) {
        crow_detach_part_gib(&arg0->parts[11], ang);
    } else {
        crow_scatter_part_gib(&arg0->parts[11], ang);
    }
    if (r & 0x10) {
        crow_detach_part_gib(&arg0->parts[12], ang);
    } else {
        crow_scatter_part_gib(&arg0->parts[12], ang);
    }
    crow_spawn_blood_fx(arg0);
    crow_spawn_blood_fx(arg0);
    crow_spawn_blood_fx(arg0);
    crow_spawn_feathers_fx(arg0, (actor_rand_u8() & 3) | 8);
    actor_set_defeated_flag(arg0);
    crow_set_state(arg0, 7, 1);
}

void crow_detach_part_gib(void *arg0, s32 arg1) {
    extern CrowDetachGibGameState g_game_state;

    if (g_game_state.gore_config_flg & 8) {
        (*(s32 *)(arg0)) |= 0x4A;
    } else {
        (*(s32 *)(arg0)) = 0;
    }
    (*(s16 *)((s8 *)(arg0) + (0x134))) = 0x320;
    (*(s16 *)((s8 *)(arg0) + (0x136))) = 0xA;
    (*(s16 *)((s8 *)(arg0) + (0x130))) = (s16) arg1;
    (*(s16 *)((s8 *)(arg0) + (0x138))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x132))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x13C))) = -0x64;
    (*(s32 *)((s8 *)(arg0) + (0x60))) = 0x101040;
}

void crow_scatter_part_gib(void *arg0, s32 arg1) {
    extern s32 actor_rand_u8();
    extern CrowScatterGibGameState g_game_state;

    if (g_game_state.gore_config_flg & 8) {
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x1062);
    } else {
        (*(s32 *)(arg0)) = 0;
    }
    (*(s16 *)((s8 *)(arg0) + (0x28))) = (s16) (arg1 + ((actor_rand_u8() & 0xFF) * 4));
    (*(s16 *)((s8 *)(arg0) + (0x11E))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x2C))) = (s16) ((actor_rand_u8() & 0x7F) + 0x64);
    (*(s16 *)((s8 *)(arg0) + (0x2A))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x111))) = 0x14;
    (*(s16 *)((s8 *)(arg0) + (0x2E))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x30))) = (s16) ((actor_rand_u8() & 0xFF) * 0x10);
    (*(s16 *)((s8 *)(arg0) + (0x32))) = 0;
}

void crow_die_spiral_fall(CrowSpiralFallActor *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void actor_set_defeated_flag(CrowSpiralFallActor *);
    extern void sndmgr_queue_actor_sfx(s32, CrowSpiralFallActor *);
    extern s32 skelanim_step_euler_keyframe(CrowSpiralFallActor *, s32, s32, s32);

    s32 pad[2];
    s32 y;

    switch (arg0->step) {
    case CROW_SPIRAL_INIT:
        actor_set_defeated_flag(arg0);
        sndmgr_queue_actor_sfx(3, arg0);
        crow_set_collision_radius(arg0, 0x64);
        arg0->hp = -1;
        crow_spawn_blood_fx(arg0);
        crow_spawn_feathers_fx(arg0, (actor_rand_u8() & 3) + 3);
        arg0->anim_cmd.w = 0x09000700;
        arg0->step = 1;
        arg0->vel_x >>= 1;
        arg0->vel_z >>= 1;
    case CROW_SPIRAL_AIR_ANIM:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->step = 2;
        }
    case CROW_SPIRAL_DROP:
        arg0->pos_x += arg0->vel_x;
        arg0->pos_y += arg0->vel_y;
        arg0->pos_z += arg0->vel_z;
        arg0->vel_y += 0x14;
        y = arg0->ground_y - 0xFA;
        if (y < arg0->pos_y) {
            arg0->action_timer = 8;
            arg0->pos_y = y;
            arg0->rot_z = 0;
            arg0->step = 3;
        }
        if (arg0->move_flags & 1) {
            if (arg0->flags & 0x4000) {
                arg0->rot_x = ((actor_rand_u8() & 1) << 11) + 0x400;
                arg0->rot_y = (actor_rand_u8() & 0xFF) * 0x10;
                arg0->rot_z = 0;
            } else {
                arg0->rot_z = ((actor_rand_u8() & 1) << 11) + 0x400;
                arg0->rot_x = (actor_rand_u8() & 0xFF) * 0x10;
                arg0->rot_y = 0;
            }
            arg0->anim_cmd.w = 0x04000000;
            arg0->anim_cmd.b.b1 = 3;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
            crow_set_state(arg0, 7, 2);
        }
        break;
    case CROW_SPIRAL_SLIDE:
        arg0->pos_x += arg0->vel_x;
        arg0->pos_z += arg0->vel_z;
        arg0->vel_x >>= 1;
        arg0->vel_z >>= 1;
        if (--arg0->action_timer == 0xFF) {
            arg0->anim_cmd.w = 0x0B000700;
            arg0->action_timer = 0xB;
            arg0->step = 4;
        }
        break;
    case CROW_SPIRAL_SETTLE:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (--arg0->action_timer == 0xFF) {
            crow_set_state(arg0, 7, 0);
        }
        break;
    case CROW_SPIRAL_DONE:
        break;
    }
}

void crow_die_blast_throw(CrowBlastThrowActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(CrowBlastThrowActor *, s32);
    extern u32 actor_rand_u8(void);
    extern void actor_set_defeated_flag(CrowBlastThrowActor *);
    extern void sndmgr_queue_actor_sfx(s32, CrowBlastThrowActor *);
    extern s32 skelanim_step_euler_keyframe(CrowBlastThrowActor *, s32, s32, s32);
    extern CrowBlastThrowGameState g_game_state;

    s32 pad[2];
    s32 y;

    switch (arg0->step) {
    case CROW_BLAST_INIT:
        actor_set_defeated_flag(arg0);
        sndmgr_queue_actor_sfx(3, arg0);
        crow_set_collision_radius(arg0, 0xA);
        arg0->hp = -1;
        crow_spawn_blood_fx(arg0);
        crow_spawn_feathers_fx(arg0, (actor_rand_u8() & 3) + 5);
        {
            u16 ang = g_game_state.player_rot_y;
            arg0->vel_x = 0x258;
            arg0->anim_cmd = 0x09000700;
            arg0->step = 1;
            arg0->rot_y = ang;
        }
    case CROW_BLAST_LAUNCH_ANIM:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->step = 2;
        }
    case CROW_BLAST_FLY:
        actor_apply_local_vel_xz(arg0, 0);
        arg0->pos_y += arg0->vel_y;
        arg0->vel_y += 0x14;
        y = arg0->ground_y - 0xFA;
        if (y < arg0->pos_y) {
            sndmgr_queue_actor_sfx(5, arg0);
            arg0->action_timer = 0x10;
            arg0->pos_y = y;
            arg0->vel_y = 0;
            arg0->step = 3;
        }
        if (arg0->move_flags & 1) {
            sndmgr_queue_actor_sfx(3, arg0);
            crow_spawn_blood_fx(arg0);
            arg0->vel_x = 0x14;
            arg0->vel_y = 0;
            arg0->step = 4;
            arg0->rot_y += 0x800;
        }
        break;
    case CROW_BLAST_SLIDE:
        actor_apply_local_vel_xz(arg0, 0);
        arg0->vel_x >>= 1;
        if (--arg0->action_timer == 0xFF) {
            crow_set_state(arg0, 7, 3);
        }
        break;
    case CROW_BLAST_WALL_DROP:
        arg0->pos_y += arg0->vel_y;
        arg0->vel_y += 0x14;
        actor_apply_local_vel_xz(arg0, 0);
        y = arg0->ground_y - 0xFA;
        if (y < arg0->pos_y) {
            crow_set_collision_radius(arg0, 0x15E);
            sndmgr_queue_actor_sfx(5, arg0);
            arg0->pos_y = y;
            arg0->vel_y = 0;
            crow_set_state(arg0, 7, 3);
        }
        break;
    }
}

void crow_unused_stub(void) {

}

s32 crow_event_dispatch(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 blk_path_update_enemy_route();

    blk_path_update_enemy_route(arg0, (s32) &g_player_pos, 0, 0);
    return ((s32 (*)(s32, s32, s32)) (&k_crow_event_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void crow_event_wait_trigger(void *arg0, s32 arg1, s32 arg2) {
    extern CrowEventWaitGameState g_game_state;

    crow_perch_update(arg0, arg1, arg2);
    switch ((*(u8 *)((s8 *)(arg0) + (7)))) {
    case CROW_EV_WAIT_SILENT_INIT:
        (*(u16 *)((s8 *)(arg0) + (0x2C6))) |= 0x20;
        (*(u8 *)((s8 *)(arg0) + (7)))++;
    case CROW_EV_WAIT_SILENT_POLL:
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 1) {
            (*(u16 *)((s8 *)(arg0) + (0x270))) = 0U;
            crow_set_state(arg0, 1, 1);
        }
        break;
    case CROW_EV_WAIT_NOISE_INIT:
        (*(u16 *)((s8 *)(arg0) + (0x2C6))) &= 0xFFDF;
        (*(u8 *)((s8 *)(arg0) + (7)))++;
    case CROW_EV_WAIT_NOISE_POLL:
        if (((*(u16 *)((s8 *)(arg0) + (0x270))) & 1) || (g_game_state.player_action_flg & 1)) {
            (*(u16 *)((s8 *)(arg0) + (0x270))) = 0U;
            crow_set_state(arg0, 1, 1);
        }
        break;
    }
}

void crow_event_window_crash(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_yz();
    extern s32 actor_turn_toward_xz();

    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v0;
    u8 temp_v0_2;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case CROW_EV_WINDOW_WAIT:
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 2) {
            (*(u16 *)((s8 *)(arg0) + (0x270))) = 0U;
            crow_set_collision_radius(arg0, 0x32);
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000700;
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x12C;
            (*(s16 *)((s8 *)(arg0) + (0x1E2))) = -0x14;
            (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 3U;
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
            sndmgr_queue_actor_sfx(1, arg0);
            return;
        }
        return;
    case CROW_EV_WINDOW_ENTRY:
        actor_turn_toward_xz(arg0, -0x30D4, -0x3234, 0x60);
        actor_apply_local_vel_yz(arg0, 0, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = temp_v0;
        if (temp_v0 == 0xFF) {
            sndmgr_queue_actor_sfx(1, arg0);
            (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0x3CU;
            (*(s8 *)((s8 *)(arg0) + (0x2B6))) = 5;
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            return;
        }
        break;
    case CROW_EV_WINDOW_FLY_ROOM:
        actor_turn_toward_xz(arg0, -0xF4F, -0x3000, 0x60);
        actor_apply_local_vel_yz(arg0, 0, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        temp_v0_2 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = temp_v0_2;
        if (temp_v0_2 == 0xFF) {
            (*(u8 *)((s8 *)(arg0) + (0x2BC))) = 0xFF;
            (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 0;
            crow_set_collision_radius(arg0, 0x15E);
            crow_set_state(arg0, 1, 4);
        }
        break;
    }
}

void crow_event_fly_in(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_yz();

    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;
    u8 temp_v1_2;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case CROW_EV_FLYIN_HIDE:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x80008);
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) | 0x4000);
    case CROW_EV_FLYIN_WAIT:
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 4) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000700;
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) = 0x12CU;
            (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 6U;
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            (*(u16 *)((s8 *)(arg0) + (0x270))) = 0U;
            (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
            (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & 0xFFF7FFFF);
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
            return;
        }
        return;
    case CROW_EV_FLYIN_GLIDE:
        actor_apply_local_vel_yz(arg0, 0, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E0))) - 0xA);
        temp_v1_2 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = temp_v1_2;
        if (temp_v1_2 == 0xFF) {
            (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~8);
            crow_set_state(arg0, 1, 4);
        }
        break;
    }
}

void crow_dead_dispatch(void *arg0) {
    ((s32 (*)()) (&k_crow_dead_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void crow_dead_corpse_bleed(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern s32 g_game_state;

    s32 var_v1;
    u8 temp_v0_2;
    s32 temp_v0_3;
    u8 temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case CROW_CORPSE_BLEED_INIT:
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0x80;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0B000700;
        (*(s32 *)(arg0)) |= 2;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = (actor_rand_u8() & 0x1F) + 0x19;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (*(u8 *)((s8 *)(arg0) + (0x2B5)));
        shadow_set_slot_color((*(s32 **)((s8 *)(arg0) + (0x208))), g_game_state);
        (*(u16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x208)))) + (4))) = 0x190U;
        (*(u16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x208)))) + (6))) = 0x190U;
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 0x3C;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;

    case CROW_CORPSE_BLEED_WAIT:
        temp_v0_2 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = temp_v0_2;
        if (temp_v0_2 == 0xFF) {
            if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) >= 0x5B) {
                (*(u8 *)((s8 *)(arg0) + (0x1E9))) = 0xBU;
                (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 6;
            } else {
                if (actor_rand_u8() & 1) {
                    (*(u8 *)((s8 *)(arg0) + (0x1E9))) = 0U;
                    (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0xC;
                } else {
                    (*(u8 *)((s8 *)(arg0) + (0x1E9))) = 0xBU;
                    (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 7;
                }
            }
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        if ((*(s16 *)((s8 *)(arg0) + (0x1F6))) != 0) {
            temp_v1_2 = (*(s32 **)((s8 *)(arg0) + (0x208)));
            (*(s16 *)((s8 *)(arg0) + (0x1F6))) -= 1;
            (*(u16 *)((s8 *)(temp_v1_2) + (4))) += 0xA;
            temp_v1_3 = (*(s32 **)((s8 *)(arg0) + (0x208)));
            (*(u16 *)((s8 *)(temp_v1_3) + (6))) += 0xA;
            return;
        }
        return;
    case CROW_CORPSE_BLEED_TWITCH:
        var_v1 = 1;
        if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) >= 0x5B) {
            temp_v0_3 = (*(u8 *)((s8 *)(arg0) + (0x2B6))) + 1;
            (*(u8 *)((s8 *)(arg0) + (0x2B6))) = temp_v0_3;
            var_v1 = ((temp_v0_3 & var_v1) == 0);
        }
        if (var_v1 != 0) {
            if (((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0) && (actor_rand_u8() & 1)) {
                if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) < 0x5A) {
                    sndmgr_queue_actor_sfx(3, arg0);
                }
            }
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
            (*(u8 *)((s8 *)(arg0) + (0x2B5))) -= 1;
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x2B5))) == 0) {
            s32 r = (actor_rand_u8() & 0xF) + 0xA;
            (*(s16 *)((s8 *)(arg0) + (0x1F4))) += r;
            if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) >= 0x97) {
                (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
                return;
            }
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
            (*(u8 *)((s8 *)(arg0) + (0x2B5))) = (*(u8 *)((s8 *)(arg0) + (0x1F5)));
        }
        break;
    }
}

void crow_dead_gibbed(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0x80;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 2);
        (*(s8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x208)))) + (0xE))) = 0;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    }
}

void crow_dead_flutter(CrowDeadFlutterActor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, CrowDeadFlutterActor *);
    extern void skelanim_step_euler_keyframe(CrowDeadFlutterActor *, s32, s32, s32);

    s32 y;

    switch (arg0->step) {
    case CROW_FLUTTER_INIT:
        arg0->invuln_timer = 0x80;
        arg0->step = 1;
        arg0->flags |= 2;
        arg0->action_timer = (actor_rand_u8() & 0x1F) + 0x19;
        arg0->phase_timer.h = arg0->action_timer;
        arg0->shadow_slot->flags = 0;
        arg0->sub_timer = 0x3C;
        arg0->step = 1;
    case CROW_FLUTTER_WAIT:
        if (--arg0->action_timer == 0xFF) {
            arg0->anim_cmd.w = 0x04000700;
            if (arg0->phase_timer.h >= 0x79) {
                arg0->action_timer = ((actor_rand_u8() & 1) * 5) + 10;
            } else {
                arg0->action_timer = ((actor_rand_u8() & 7) * 5) + 5;
            }
            arg0->step = 2;
        }
        break;
    case CROW_FLUTTER_FLAP:
        y = 1;
        if (arg0->phase_timer.h >= 0x65) {
            if (++arg0->turn_step & 1) {
                y = 0;
            }
        }
        if (y != 0) {
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
            if (arg0->phase_timer.h < 0x64) {
                arg0->anim_cmd.b.b1++;
            }
            arg0->action_timer--;
        }
        if (arg0->action_timer == 0) {
            s32 r = (actor_rand_u8() & 0xF) + 10;
            arg0->phase_timer.h += r;
            if (arg0->phase_timer.h >= 0x97) {
                arg0->vel_y = 0;
                arg0->step = 3;
            } else {
                arg0->step = 1;
                arg0->action_timer = arg0->phase_timer.b.b1;
            }
        }
        break;
    case CROW_FLUTTER_FALL:
        arg0->pos_y += arg0->vel_y;
        arg0->vel_y += 0x14;
        y = arg0->ground_y - 0xFA;
        if (y < arg0->pos_y) {
            crow_set_collision_radius(arg0, 0x15E);
            sndmgr_queue_actor_sfx(5, arg0);
            arg0->anim_cmd.w = 0x0B000700;
            arg0->action_timer = 0xB;
            arg0->rot_z = 0;
            arg0->rot_x = 0;
            arg0->pos_y = y;
            arg0->step = 4;
        }
        break;
    case CROW_FLUTTER_SETTLE:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (--arg0->action_timer == 0xFF) {
            arg0->step = 5;
        }
        break;
    case CROW_FLUTTER_DONE:
        break;
    }
}

void crow_dead_pool_only(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();
    extern s32 g_game_state;

    switch ((*(u8 *)((s8 *)(arg0) + (6)))) {
    case CROW_POOL_INIT:
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0x80;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0B000700;
        (*(s32 *)(arg0)) |= 2;
        shadow_set_slot_color((*(s32 *)((s8 *)(arg0) + (0x208))), g_game_state);
        (*(u16 *)((s8 *)((*(s32 *)((s8 *)(arg0) + (0x208)))) + (4))) = 0x190U;
        (*(u16 *)((s8 *)((*(s32 *)((s8 *)(arg0) + (0x208)))) + (6))) = 0x190U;
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 0x3C;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0xBU;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    case CROW_POOL_GROW:
        if ((*(u8 *)((s8 *)(arg0) + (0x2B5))) != 0) {
            (*(u8 *)((s8 *)(arg0) + (0x2B5)))--;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        }
        if ((*(s16 *)((s8 *)(arg0) + (0x1F6))) != 0) {
            (*(s16 *)((s8 *)(arg0) + (0x1F6)))--;
            (*(u16 *)((s8 *)((*(s32 *)((s8 *)(arg0) + (0x208)))) + (4))) += 0xA;
            (*(u16 *)((s8 *)((*(s32 *)((s8 *)(arg0) + (0x208)))) + (6))) += 0xA;
        } else {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        break;
    case CROW_POOL_DONE:
        break;
    }
}

void crow_sync_perch_pos(CrowPerchSyncActor *arg0) {
    MATRIX mat;
    MATRIX *m = &arg0->actor_mtx;
    CrowPartMtx *parts = arg0->parts;

    gte_rot_matrix_yxz(&arg0->rot_x, m);
    gte_comp_matrix_asm(m, &parts[0].local_mtx, &mat);
    gte_comp_matrix_asm(&mat, &parts[11].local_mtx, &mat);
    arg0->actor_mtx.t[0] -= mat.t[0] - parts[11].world_mtx.t[0];
    arg0->actor_mtx.t[2] -= mat.t[2] - parts[11].world_mtx.t[2];
}

void crow_set_state(void *arg0, s8 arg1, s8 arg2) {
    (*(s8 *)((s8 *)(arg0) + (4))) = arg1;
    (*(s8 *)((s8 *)(arg0) + (5))) = arg2;
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
}

void crow_set_substate(void *arg0, s8 arg1) {
    (*(s8 *)((s8 *)(arg0) + (5))) = arg1;
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
}

void crow_check_wall_avoid(void *arg0) {
    extern s32 actor_rand_u8();

    SVECTOR sv;
    s32 temp_v1;
    s32 temp_v1_2;
    u32 temp_s1;

    temp_s1 = (*(u16 *)((s8 *)(arg0) + (0x66))) & 0xFFF;
    if ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2B9))) == 0) {
            if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) >= 0xE7) {
                sv.vx = (*(s16 *)((s8 *)(arg0) + (0x2A)));
                sv.vy = (*(s16 *)((s8 *)(arg0) + (0x2E)));
                sv.vz = (*(s16 *)((s8 *)(arg0) + (0x32)));
                temp_v1 = sca_get_box_edge_dir(&sv, (*(s32 *)((s8 *)(arg0) + (0x1B0)))) & 0xFFFF;
                if (temp_v1 == 2) {
                    if ((u32) (temp_s1 - 0x80) >= 0xF01U) {
                        crow_set_substate(arg0, 0xA);
                    }
                } else {
                    temp_v1_2 = temp_v1 << 0xA;
                    if (((u32) ((temp_v1_2 + 0x780) & 0xFFF) < temp_s1) && (temp_s1 < (u32) ((temp_v1_2 + 0x880) & 0xFFF))) {
                        crow_set_substate(arg0, 0xA);
                    }
                }
            }
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x2B9))) >= 0xBU) {
            if ((actor_rand_u8() & 0x7F) == 0) {
                crow_set_substate(arg0, 7);
            } else {
                crow_set_substate(arg0, 8);
            }
        }
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) >= 0x65) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) -= 4;
        }
        (*(u8 *)((s8 *)(arg0) + (0x2B9))) += 1;
        return;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2B9))) = 0U;
}

void crow_check_attack_trigger(CrowAttackTriggerActor *arg0) {
    extern s32 actor_calc_turn_step_xz(CrowAttackTriggerActor *, s32, s32, s32);

    extern u32 actor_rand_u8(void);
    extern s8 blk_path_pick_random_zone(void);
    extern CrowAttackTriggerGameState g_game_state;

    if (g_game_state.player_hp_state < 0) {
        return;
    }
    if ((arg0->flock_word.w & 0xA) == 0xA) {
        crow_set_substate(arg0, 0xD);
        arg0->attack_cooldown = 0;
        arg0->flock_word.h.h2 &= ~0x48;
        return;
    }
    if (arg0->attack_cooldown != 0) {
        arg0->attack_cooldown--;
        return;
    }
    if (arg0->dist_to_player > 0x384U && arg0->dist_to_player < 0x1C20U &&
        !(g_game_state.flock_attack_lock & 1) && (arg0->flock_word.h.h2 & 2) &&
        actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x100) == 0) {
        g_game_state.flock_attack_lock |= 1;
        arg0->flock_word.h.h2 |= 4;
        if (!(actor_rand_u8() & 0xF)) {
            crow_set_substate(arg0, 0xB);
        } else {
            crow_set_substate(arg0, 0xD);
        }
        return;
    }
    if (arg0->col_slot == 0) {
        if (arg0->player_bump_cnt == 0) {
            if (arg0->vel_x >= 0xE7 && !(g_game_state.flock_attack_lock & 1) &&
                actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x100) == 0) {
                crow_set_substate(arg0, 0xC);
            }
        }
        if (arg0->player_bump_cnt >= 0xBU) {
            crow_set_substate(arg0, 8);
            arg0->roam_timer = actor_rand_u8() & 0x7F;
            arg0->roam_zone_id = blk_path_pick_random_zone();
        }
        if (arg0->vel_x >= 0x65) {
            arg0->vel_x -= 4;
        }
        arg0->player_bump_cnt++;
    } else {
        arg0->player_bump_cnt = 0;
    }
}

void crow_check_scatter_flag(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 blk_path_pick_random_zone();

    if ((*(u16 *)((s8 *)(arg0) + (0x2C6))) & 0x10) {
        crow_set_collision_radius(arg0, 0x15E);
        (*(s8 *)((s8 *)(arg0) + (0x2BC))) = (s8) (actor_rand_u8() & 0x9D);
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = blk_path_pick_random_zone();
        (*(s8 *)((s8 *)(arg0) + (0x2B8))) = 0x1E;
        crow_set_substate(arg0, 4);
        (*(u16 *)((s8 *)(arg0) + (0x2C6))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C6))) & 0xFFA7);
    }
}

void crow_check_player_dead_land(s32 arg0) {
    if ((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x708U) {
        crow_set_substate(arg0, 7);
    }
}

void crow_release_attack_lock(void *arg0) {
    extern CrowReleaseLockGameState g_game_state;

    if ((*(u16 *)((u8 *)arg0 + 0x2C6) & 4) && (u32)(*(u8 *)((u8 *)arg0 + 5) - 0xB) >= 4U) {
        g_game_state.flock_attack_lock &= ~1;
        *(u16 *)((u8 *)arg0 + 0x2C6) &= ~4;
    }
    if (*(u16 *)((u8 *)arg0 + 0x2C6) & 0x80) {
        *(u16 *)((u8 *)arg0 + 0x2C6) &= ~0x80;
        *(s8 *)((u8 *)arg0 + 0x2BD) = 0x78;
    }
}

void crow_alert_flock(s32 arg0) {
    extern CrowAlertFlockGameState g_game_state;

    s32 *var_a0;
    s32 temp_v1;
    u16 temp_a1;

    for (var_a0 = g_enemy_ptr_list; var_a0 != g_game_state.enemy_ptr_end; var_a0++) {
        temp_v1 = *var_a0;
        if ((*(u8 *)((s8 *)(temp_v1) + (8))) == 0x21) {
            temp_a1 = (*(u16 *)((s8 *)(temp_v1) + (0x2C6)));
            if (!(temp_a1 & 4)) {
                (*(u16 *)((s8 *)(temp_v1) + (0x2C6))) = (u16) (temp_a1 | arg0);
                (*(s8 *)((s8 *)(temp_v1) + (0x2BC))) = 0;
                (*(s8 *)((s8 *)(temp_v1) + (0x2BB))) = 0;
            }
        }
    }
}

void crow_spawn_blood_fx(CrowBloodFxActor *arg0) {
    extern s32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, CrowBloodVec3s *);

    CrowBloodVec3s vec;

    vec.x = arg0->pos_x_lo + (s8)actor_rand_u8();
    vec.y = arg0->pos_y_lo + (s8)actor_rand_u8();
    vec.z = arg0->pos_z_lo + (s8)actor_rand_u8();
    esp_spawn_basic(0x12800, (actor_rand_u8() & 0xFF) * 0x10, &k_gte_identity_mtx, &vec);
}

void crow_spawn_dust_fx(void *arg0) {
    extern s32 esp_spawn_basic();

    u16 sp[3];

    sp[0] = (*(u16 *)((s8 *)(arg0) + (0x2A)));
    sp[1] = (*(u16 *)((s8 *)(arg0) + (0x2E)));
    sp[2] = (*(u16 *)((s8 *)(arg0) + (0x32)));
    esp_spawn_basic(0x50C00, (*(s16 *)((s8 *)(arg0) + (0x66))), &k_gte_identity_mtx, sp);
}

void crow_spawn_feathers_fx(CrowFeatherFxActor *arg0, s32 arg1) {
    extern s32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, CrowFeatherVec3s *);

    CrowFeatherVec3s vec;
    s32 n = arg1 - 1;

    if (arg1 != 0) {
        do {
            n--;
            vec.x = arg0->pos_x_lo + ((s8)actor_rand_u8() << 2);
            vec.y = arg0->pos_y_lo + ((s8)actor_rand_u8() << 2);
            vec.z = arg0->pos_z_lo + ((s8)actor_rand_u8() << 2);
            esp_spawn_basic(0x0C000800, (actor_rand_u8() & 0xFF) * 0x10, &k_gte_identity_mtx, &vec);
        } while (n != -1);
    }
}

void crow_set_collision_radius(void *arg0, s16 arg1) {
    (*(s16 *)((s8 *)(arg0) + (0x136))) = arg1;
    (*(s16 *)((s8 *)(arg0) + (0x138))) = arg1;
    (*(s16 *)((s8 *)(arg0) + (0x12C))) = arg1;
    (*(s16 *)((s8 *)(arg0) + (0x12E))) = arg1;
}

void crow_pl_pecked_dispatch(void *arg0) {
    ((s32 (*)()) (&k_crow_pl_pecked_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void crow_pl_pecked_update(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 g_player_actor;

    extern s32 skelanim_step_euler_keyframe();
    extern CrowPlayerPeckedGameState g_game_state;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case CROW_PL_PECKED_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x700;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    case CROW_PL_PECKED_ENTER:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000700;
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        break;
    case CROW_PL_PECKED_LOOP:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case CROW_PL_PECKED_RELEASE_INIT:
        if (g_game_state.player_hp_state < 0) {
            g_game_state.player_routine_0 = 3;
            g_game_state.player_routine_1 = 0;
            g_game_state.player_routine_2 = 0;
            g_game_state.player_routine_3 = 0;
            return;
        }
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000700;
        (*(u8 *)((s8 *)(arg0) + (6))) = 4U;
    case CROW_PL_PECKED_RECOVER:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000700;
            crow_set_state((s32) &g_player_actor, 1, 0);
        }
        break;
    case CROW_PL_PECKED_DONE:
        break;
    }
}

void crow_noop_a(void) {

}

void crow_noop_b(void) {

}
