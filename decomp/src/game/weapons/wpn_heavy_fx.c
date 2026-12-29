/* game/weapons/wpn_heavy_fx.c (17 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define WPN_ID_MASK                   0xFFF
#define WPN_RTN_SUB_NEXT              0x100
#define WPN_GRENADE_MUZZLE_X          0x78
#define WPN_GRENADE_MUZZLE_Y          0x4B0
#define WPN_GRENADE_END_FRAME         10
#define WPN_GRENADE_ALT_ANIM_STATE    12
#define WPN_GRENADE_RUMBLE_AMP        150
#define WPN_GRENADE_RUMBLE_DUR        17
#define WPN_GRENADE_PUFF_MID_VX_LO    120
#define WPN_GRENADE_PUFF_FAR_VX_LO    240
#define WPN_GRENADE_PUFF_NEAR_VX_HI   250
#define WPN_GRENADE_PUFF_MID_VX_HI    200
#define WPN_GRENADE_PUFF_FAR_VX_HI    150
#define WPN_GRENADE_PUFF_NEAR_DELAY   10
#define WPN_GRENADE_PUFF_NEAR_VY      600
#define WPN_GRENADE_PUFF_MID_DELAY    20
#define WPN_GRENADE_PUFF_MID_VY       400
#define WPN_GRENADE_PUFF_MID_VZ       100
#define WPN_GRENADE_PUFF_FAR_DELAY    40
#define WPN_GRENADE_PUFF_FAR_VY       250
#define WPN_GRENADE_PUFF_FAR_VZ       50

#define WPN_ANIM_EVT_SFX_FLAG         0x100000
#define WPN_ANIM_EVT_SFX_ID_MASK      0xF0000
#define WPN_ANIM_EVT_EJECT_FLAG       0x200000
#define WPN_ANIM_EVT_RELOAD_FLAG      0x400000
#define WPN_SFX_BASE_ID               0x01000001
#define WPN_SFX_FLAME_LOOP            0x010B0001
#define WPN_FLAME_LOOP_FRAME          0xB

#define WPN_ESP_MUZZLE_FLASH_LG       0x01002000
#define WPN_ESP_MUZZLE_FLASH_MD       0x01001000
#define WPN_ESP_MUZZLE_FLASH_SMG      0x01011000
#define WPN_ESP_COLT_FLASH_B          0x01041000
#define WPN_ESP_COLT_FLASH_C          0x01061000
#define WPN_ESP_COLT_SPARK            0x01073000
#define WPN_ESP_GATLING_SPARK         0x01075000
#define WPN_ESP_GRENADE_PUFF          0x020C0A00
#define WPN_ESP_GRENADE_FLAME_PUFF    0x020C1000
#define WPN_ESP_GRENADE_GLOW          0x03081200
#define WPN_ESP_COLT_SMOKE_A          0x030A0C00
#define WPN_ESP_COLT_SMOKE_B          0x030C1000
#define WPN_ESP_SMG_SHELL             0x02010900
#define WPN_ESP_GATLING_SHELL         0x02010A00
#define WPN_ESP_GATLING_SMOKE_A       0x030C0A00
#define WPN_ESP_GATLING_SMOKE_B       0x030C1200
#define WPN_ESP_FLAME_JET             0x031D1200
#define WPN_ESP_ROCKET_EXHAUST        0x020D1000
#define WPN_ESP_ROCKET_SMOKE_A        0x030A1A00
#define WPN_ESP_ROCKET_SMOKE_B        0x030A1500
#define WPN_ESP_COLT_RELOAD_SHELL     0x02070800
#define WPN_ESP_WATER_SPLASH_BASE     0x60C
#define WPN_ESP_WATER_SPLASH_TYPE     0x1A000000

#define WPN_COLT_MUZZLE_X             0x82
#define WPN_COLT_MUZZLE_Y1            0x2DA
#define WPN_COLT_MUZZLE_Y2            0x118
#define WPN_COLT_MUZZLE_Y3            0x33E
#define WPN_COLT_MUZZLE_Y4            0x38E
#define WPN_SMG_SHELL_ANGLE_OFS       0x4B0
#define WPN_SMG_MUZZLE_X              70
#define WPN_SMG_MUZZLE_Y              1000
#define WPN_SMG_MUZZLE_Z_HUNK         100
#define WPN_SMG_MUZZLE_Z_STD          60
#define WPN_SMG_SHELL_X               170
#define WPN_SMG_SHELL_Y               280
#define WPN_SMG_SHELL_Z               80
#define WPN_FLAME_MUZZLE_X            0x96
#define WPN_ROCKET_MUZZLE_Y           0x44C
#define WPN_ROCKET_BACKBLAST_X        0x12C
#define WPN_ROCKET_BACKBLAST_Y        0x384
#define WPN_GATLING_SHELL_ANGLE_BASE  0xA00
#define WPN_GATLING_MUZZLE_X          200
#define WPN_GATLING_MUZZLE_Y          1230
#define WPN_GATLING_MUZZLE_ROT_Y      200
#define WPN_GATLING_SPARK_X           150
#define WPN_GATLING_SPARK_Y           1490
#define WPN_GATLING_SMOKE_Y           400
#define WPN_GATLING_SHELL_Y           130
#define WPN_GATLING_SHELL_Z           20
#define WPN_GATLING_SHELL_ANGLE_MOD   10
#define WPN_GATLING_SHELL_ANGLE_STEP  20
#define WPN_WATER_SPLASH_OFS_Y        200
#define WPN_WATER_SPLASH_MARGIN_Y     300

#define WPN_ANIM_LOWER_AIM            0x09010F00
#define WPN_ANIM_RELOAD               0x10000700
#define WPN_ANIM_SWITCH_TARGET        0x09030F00
#define WPN_LOWER_AIM_TURN_STEP       0x40
#define WPN_ANIM_RATE_LOWER_AIM       0x10100
#define WPN_ANIM_RATE_RELOAD          0x200
#define WPN_ACT_FLG_AIM_CLEAR         0x12
#define WPN_GAME_FLG_AIM_CLEAR        0x80
#define WPN_COLT_SHELL_OFS_X          0x64
#define WPN_COLT_SHELL_OFS_Y          0xDC
#define WPN_SWITCH_TIMER_INIT_U       0xCU
#define WPN_SWITCH_TURN_STEP          0xD8
#define WPN_SWITCH_ALIGN_TOL          0x10
#define WPN_TARGET_LOS_RADIUS         0x80
#define WPN_TARGET_IGNORE_MASK        0xC000
#define WPN_HOMING_IGNORE_MASK        0xE000

#define WPN_BOWGUN_BOLT_X             0xC8
#define WPN_BOWGUN_BOLT_Y             0x390
#define WPN_BOWGUN_BOLT_SPREAD_Z      0x64
#define WPN_BOWGUN_REUSE_FLAG         0x40
#define WPN_BOWGUN_DEAD_PTR_100       0x100
#define WPN_BOWGUN_DEAD_PTR_104       0x104
#define WPN_BOWGUN_DEAD_PTR_108       0x108
#define WPN_BOWGUN_DEAD_PTR_10C       0x10C
#define WPN_BOWGUN_DEAD_PTR_200       0x200
#define WPN_BOWGUN_DEAD_PTR_204       0x204

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x19C70];
    u16 pl_status_flags;
} WpnFxStatusGameView;
typedef struct {
    u8 pad0[8];
    s8 esp_delay;
    u8 pad09[3];
    s16 esp_vel_x;
    s16 esp_vel_y;
    s16 esp_vel_z;
    u8 pad12[0x6A];
} WpnEspSlot;
typedef struct {
    u8 pad0[0x1C];
    u8 sfx_pos[0x1C];
    u8 world_mtx[0xE4];
    s16 bolt_slot_idx;
} WpnMuzzlePart;
typedef struct {
    u8 pad0[0x1028];
    WpnMuzzlePart sub;
} WpnSmgPartsBuf;
typedef struct {
    u8 pad0[6];
    u16 routine_sub;
    u8 pad08[0x20];
    u8 pos_x[0x3E];
    s16 rot_y;
    u8 pad68[0x142];
    u16 wpn_flags;
    u8 pad1AC[0x34];
    s32 anim_timer;
    s16 anim_frame_lo;
    u8 pad1E6[2];
    u8 anim_state;
    u8 anim_seq_frame;
    u8 pad1EA[0x2A];
    F5_PTR_CELL(u32) anim_event_ptr;
    u8 pad218[0x1C];
    F5_PTR_CELL(WpnSmgPartsBuf) parts_ptr;
} WpnGrenadeExplosiveActor;
typedef struct {
    s16 vx, vy, vz, pad;
} WpnFlameVec3s;
typedef struct {
    u8 pad0[6];
    s16 routine_sub;
    u8 pad8[0x20];
    s32 pos_x[3];
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x142];
    u16 wpn_flags;
    u8 pad1AC[0x34];
    s32 anim_timer;
    s16 anim_frame_lo;
    s16 anim_frame_hi;
    u8 anim_state;
    u8 anim_seq_frame;
    u8 pad1EA[0x2A];
    F5_PTR_CELL(u32) anim_event_ptr;
    u8 pad218[0x1C];
    F5_PTR_CELL(WpnSmgPartsBuf) parts_ptr;
} WpnGrenadeFlameActor;
typedef struct {
    u8 pad0[6];
    s16 routine_sub;
    u8 pad8[0x20];
    u8 pos_x[0x3E];
    s16 rot_y;
    u8 pad68[0x142];
    u16 wpn_flags;
    u8 pad1AC[0x34];
    s32 anim_timer;
    s16 anim_frame_lo;
    u8 pad1E6[2];
    u8 anim_state;
    u8 anim_seq_frame;
    u8 pad1EA[0x2A];
    F5_PTR_CELL(u32) anim_event_ptr;
    u8 pad218[0x1C];
    F5_PTR_CELL(WpnSmgPartsBuf) parts_ptr;
} WpnGrenadeAcidActor;
typedef struct {
    u8 pad0[0x28];
    u8 pos_x[0x1EC];
    F5_PTR_CELL(s32) anim_event_ptr;
} WpnBowgunFxActor;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} WpnColtVec3s;
typedef struct {
    u8 pad0[0x66];
    u16 rot_y;
    u8 pad68[0x181];
    u8 anim_seq_frame;
    u8 pad1EA[0x4A];
    F5_PTR_CELL(WpnSmgPartsBuf) parts_ptr;
} WpnColtActor;
typedef struct {
    s16 vx, vy, vz, pad;
} WpnSmgVec3s;
typedef struct {
    u8 pad0[0x19A88];
    u8 character_id;
    u8 pad19A89[0x5D];
    u16 player_rot_y;
} WpnSmgGameView;
typedef struct {
    u8 pad0[0x1E9];
    u8 anim_seq_frame;
    u8 pad1EA[0x4A];
    F5_PTR_CELL(WpnSmgPartsBuf) parts_ptr;
} WpnSmgActor;
typedef struct {
    u8 pad0[0x19AE6];
    s16 player_rot_y;
} WpnFlameGameView;
typedef struct {
    u8 pad0[0x1E9];
    u8 anim_seq_frame;
    u8 pad1EA[0x4A];
    F5_PTR_CELL(WpnSmgPartsBuf) parts_ptr;
} WpnFlamethrowerActor;
typedef struct {
    s16 x, y, z;
} SVec3;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
    u8 pad68[0x181];
    u8 anim_seq_frame;
    u8 pad1EA[0x4A];
    F5_PTR_CELL(WpnSmgPartsBuf) parts_ptr;
} WpnRocketActor;
typedef struct {
    s16 x, y, z, pad;
} SVEC;
typedef struct {
    u8 pad00[0x1E9];
    u8 anim_seq_frame;
    u8 pad1EA[0x4A];
    F5_PTR_CELL(WpnSmgPartsBuf) parts_ptr;
} WpnGatlingActor;
typedef struct {
    u8 pad00[0x19AE6];
    u16 player_rot_y;
} WpnGatlingGameView;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVEC3;
typedef struct {
    u8 pad0[0x1060];
    u8 muzzle_mtx[0x18];
    s32 part_a_pos_y;
    u8 pad107C[0x14C8 - 0x107C];
    u8 part_b_mtx[0x18];
    s32 part_b_pos_y;
} WpnLowerAimPartsBuf;
typedef struct {
    u8 pad0[4];
    union {
        u32 word;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 pad08[0x66 - 8];
    s16 rot_y;
    u8 pad68[0x1A8 - 0x68];
    s16 water_level_y;
    u8 pad1AA[0x1E8 - 0x1AA];
    u32 anim_state;
    u8 pad1EC[0x234 - 0x1EC];
    F5_PTR_CELL(WpnLowerAimPartsBuf) parts_ptr;
    u8 pad238[0x25C - 0x238];
    u8 action_flags;
} WpnLowerAimActor;
typedef struct {
    u8 pad0[0x18210];
    s8 stick_x;
    u8 pad18211[0x19A5C - 0x18211];
    u32 game_flags;
} WpnLowerAimGameView;
typedef struct {
    u8 pad0[6];
    union {
        u16 sub;
        struct {
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 pad1[0x28 - 8];
    u8 pos_x[0x66 - 0x28];
    s16 rot_y;
    u8 pad2[0x1AA - 0x68];
    u16 wpn_flags;
    u8 pad3[0x1E8 - 0x1AC];
    s32 anim_state;
    u8 pad4[4];
    u16 reload_flags;
    u8 pad5[0x214 - 0x1F2];
    F5_PTR_CELL(s32) anim_event_ptr;
    u8 pad6[0x234 - 0x218];
    F5_PTR_CELL(WpnSmgPartsBuf) parts_ptr;
} WpnReloadActor;
typedef struct WpnSwitchTargetActor WpnSwitchTargetActor;
struct WpnSwitchTargetActor {
    u8 pad0[6];
    union {
        s16 sub;
        struct {
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1B4];
    s32 anim_state;
    u8 pad1EC[0x1B];
    u8 switch_timer;
    u8 pad208[0x48];
    F5_PTR_CELL(WpnSwitchTargetActor) lock_target;
};
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    u8 pad00[0x4C];
    s32 world_x;
    s32 world_y;
    u8 pad54[0x124];
} Part;
typedef struct WpnTargetActor WpnTargetActor;
struct WpnTargetActor {
    s32 be_flag;
    u8 pad04[0x24];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0xEC];
    s32 center_x;
    s32 center_y;
    s32 center_z;
    u8 pad12C[0x7E];
    u16 wpn_flags;
    u8 pad1AC[0x46];
    s16 target_hp;
    u8 pad1F4[0x40];
    F5_PTR_CELL(Part) parts_ptr;
    u8 pad238[0x18];
    F5_PTR_CELL(WpnTargetActor) lock_target;
    u8 pad254[0x9];
    u8 aim_part_idx;
};
typedef struct {
    u8 pad00[0x1828C];
    F5_PTR_CELL(F5_PTR_CELL(WpnTargetActor)) enemy_list_end;
    u8 pad18290[0x19A76 - 0x18290];
    u8 enemy_count;
    u8 pad19A77[0x2C1];
    F5_PTR_CELL(WpnTargetActor) actor_ptrs[1];
} WpnTargetGameView;
typedef struct {
    s32 be_flag;
    u8 pad04[4];
    u16 m[3][3];
    s32 local_pos_x;
    s32 local_pos_y;
    s32 local_pos_z;
    u8 pad28[0x10];
    u8 world_mtx[0x2C];
    F5_PTR_CELL(void) parent_mtx;
    u8 pad68[0xAE];
    u16 bolt_yaw;
    u8 pad118[0x14];
    F5_PTR_CELL(void) owner_part_ptr;
    u8 bolt_state;
    u8 pad131[0x47];
    s32 bolt_active;
    u8 pad17C[0x174];
} WpnBowgunBoltSlot;
typedef struct {
    u8 pad0[0x38];
    u8 muzzle_mtx[0xE4];
    s16 bolt_slot_idx;
} WpnBowgunHeaderPart;
typedef struct {
    u8 pad0[0x1028];
    WpnBowgunHeaderPart weapon_part;
    u8 pad1146[0xC1A];
    WpnBowgunBoltSlot arr[6];
} WpnBowgunSpawnPartsBuf;
typedef struct {
    u8 pad0[0x66];
    u16 rot_y;
    u8 pad68[0x1CC];
    F5_PTR_CELL(WpnBowgunSpawnPartsBuf) parts_ptr;
} WpnBowgunActor;
typedef struct {
    u32 be_flag;
    u8 pad4[4];
    s16 m[3][3];
    u8 pad1A[0x1E];
    u8 world_mtx[0x2C];
    F5_PTR_CELL(void) parent_mtx;
    u8 pad68[0xAE];
    u16 bolt_yaw;
    u8 pad118[0x14];
    F5_PTR_CELL(void) owner_part_ptr;
    u8 bolt_state;
    u8 pad131[0x47];
    u32 bolt_active;
    u8 pad17C[0x174];
} WpnBowgunResetBoltSlot;
typedef struct {
    u8 pad0[0x1028];
    u8 weapon_part_hdr[0x38];
    u8 muzzle_mtx[0xE4];
    s16 bolt_slot_idx;
    u8 pad1146[0xC1A];
    WpnBowgunResetBoltSlot arr[6];
} WpnBowgunPartsBuf;
typedef struct {
    u8 pad0[0x66];
    u16 rot_y;
    u8 pad68[0x1CC];
    F5_PTR_CELL(WpnBowgunPartsBuf) parts_ptr;
} WpnBowgunResetActor;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;
typedef struct {
    u32 be_flag;
    u8 pad04[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x1AA - 0x34];
    u16 wpn_flags;
    u8 pad1AC[0x1F2 - 0x1AC];
    s16 target_hp;
} WpnHomingEnemyActor;
typedef struct {
    u8 pad0[0x18288];
    F5_PTR_CELL(WpnHomingEnemyActor) player_actor;
    F5_PTR_CELL(F5_PTR_CELL(WpnHomingEnemyActor)) enemy_list_end;
    u8 pad18290[0x19A76 - 0x18290];
    u8 enemy_count;
} WpnHomingGameView;

extern u8 g_game_state[];
extern WpnEspSlot g_esp_slot_pool[];
extern u8 g_gameloop_muzzle_flash_flag;
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern F5_PTR_CELL(WpnHomingEnemyActor) g_enemy_ptr_list[];
extern s16 k_gte_identity_rot3x3[3][3];

extern u8 esp_spawn_basic(u32, s32, void *, void *);
extern s32 esp_spawn_with_rot(u32, u16, void *, void *, void *);
extern void wpn_reset_grenade_break_anim(void *);
extern void wpn_trigger_fire_rumble(void *);
extern void sndmgr_queue_sfx_3d(u32, void *);
extern s32 statmenu_has_weapon_ammo(s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern u32 actor_rand_u8(void);
extern void wpn_eject_magazine_part(WpnReloadActor *);
extern void statmenu_reload_equipped_weapon(void);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern s32 sca_raycast_los(s32 *, s32 *, s32, s32);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern s16 actor_atan2_xz(s32, s32, s32, s32);
extern u32 gte_sqrt_u32(s32);
extern s32 wpn_step_angle_toward(s16, s16, s16, s32 *);
void wpn_select_next_target(WpnTargetActor *actor);

void wpn_fx_grenade_explosive(WpnGrenadeExplosiveActor *actor) {
    SVECTOR sv;
    s16 tbl[2][3] = {
        { 0, -WPN_GRENADE_PUFF_MID_VX_LO, -WPN_GRENADE_PUFF_FAR_VX_LO },
        { WPN_GRENADE_PUFF_NEAR_VX_HI, WPN_GRENADE_PUFF_MID_VX_HI, WPN_GRENADE_PUFF_FAR_VX_HI }
    };
    u8 idx;
    u8 mode;
    u8 *part;
    s32 end_frame;
    u32 flags;

    if (actor->anim_seq_frame == 1) {
        part = F5_PTR_GET(actor->parts_ptr, WpnSmgPartsBuf)->sub.world_mtx;
        sv.vx = WPN_GRENADE_MUZZLE_X;
        mode = ((WpnFxStatusGameView *)g_game_state)->pl_status_flags >> 15;
        sv.vy = WPN_GRENADE_MUZZLE_Y;
        sv.vz = 0;
        esp_spawn_basic(WPN_ESP_MUZZLE_FLASH_LG, 0, part, &sv);

        idx = esp_spawn_basic(WPN_ESP_GRENADE_PUFF, actor->rot_y, part, &sv);
        if (idx < INVALID_IDX_U8) {
            s16 v;
            g_esp_slot_pool[idx].esp_delay = -WPN_GRENADE_PUFF_NEAR_DELAY;
            v = tbl[mode][0];
            g_esp_slot_pool[idx].esp_vel_y = WPN_GRENADE_PUFF_NEAR_VY;
            g_esp_slot_pool[idx].esp_vel_z = 0;
            g_esp_slot_pool[idx].esp_vel_x = v;
        }
        idx = esp_spawn_basic(WPN_ESP_GRENADE_PUFF, actor->rot_y, part, &sv);
        if (idx < INVALID_IDX_U8) {
            s16 v;
            g_esp_slot_pool[idx].esp_delay = -WPN_GRENADE_PUFF_MID_DELAY;
            v = tbl[mode][1];
            g_esp_slot_pool[idx].esp_vel_y = WPN_GRENADE_PUFF_MID_VY;
            g_esp_slot_pool[idx].esp_vel_z = WPN_GRENADE_PUFF_MID_VZ;
            g_esp_slot_pool[idx].esp_vel_x = v;
        }
        idx = esp_spawn_basic(WPN_ESP_GRENADE_PUFF, actor->rot_y, part, &sv);
        if (idx < INVALID_IDX_U8) {
            s16 v;
            g_esp_slot_pool[idx].esp_delay = -WPN_GRENADE_PUFF_MID_DELAY;
            v = tbl[mode][1];
            g_esp_slot_pool[idx].esp_vel_y = WPN_GRENADE_PUFF_MID_VY;
            g_esp_slot_pool[idx].esp_vel_z = -WPN_GRENADE_PUFF_MID_VZ;
            g_esp_slot_pool[idx].esp_vel_x = v;
        }
        idx = esp_spawn_basic(WPN_ESP_GRENADE_PUFF, actor->rot_y, part, &sv);
        if (idx < INVALID_IDX_U8) {
            s16 v;
            g_esp_slot_pool[idx].esp_delay = -WPN_GRENADE_PUFF_FAR_DELAY;
            v = tbl[mode][2];
            g_esp_slot_pool[idx].esp_vel_y = WPN_GRENADE_PUFF_FAR_VY;
            g_esp_slot_pool[idx].esp_vel_z = WPN_GRENADE_PUFF_FAR_VZ;
            g_esp_slot_pool[idx].esp_vel_x = v;
        }
        idx = esp_spawn_basic(WPN_ESP_GRENADE_PUFF, actor->rot_y, part, &sv);
        if (idx < INVALID_IDX_U8) {
            s16 v;
            g_esp_slot_pool[idx].esp_delay = -WPN_GRENADE_PUFF_FAR_DELAY;
            v = tbl[mode][2];
            g_esp_slot_pool[idx].esp_vel_y = WPN_GRENADE_PUFF_FAR_VY;
            g_esp_slot_pool[idx].esp_vel_z = -WPN_GRENADE_PUFF_FAR_VZ;
            g_esp_slot_pool[idx].esp_vel_x = v;
        }
    }

    if (actor->anim_seq_frame == 8 && statmenu_has_weapon_ammo(actor->wpn_flags & WPN_ID_MASK) == 0) {
        actor->routine_sub = WPN_RTN_SUB_NEXT;
        actor->anim_timer = 0;
        actor->anim_frame_lo = 0;
    }

    end_frame = WPN_GRENADE_END_FRAME;
    if (actor->anim_state == WPN_GRENADE_ALT_ANIM_STATE) {
        end_frame = 9;
    }
    if (actor->anim_seq_frame == end_frame) {
        wpn_reset_grenade_break_anim(actor);
        pad_rumble_add_small(3, 0);
        pad_rumble_add_large(5, WPN_GRENADE_RUMBLE_AMP, WPN_GRENADE_RUMBLE_DUR);
    }

    flags = *F5_PTR_GET(actor->anim_event_ptr, u32);
    if (flags & WPN_ANIM_EVT_SFX_FLAG) {
        sndmgr_queue_sfx_3d((flags & WPN_ANIM_EVT_SFX_ID_MASK) | WPN_SFX_BASE_ID, actor->pos_x);
    }
}

void wpn_fx_grenade_flame(WpnGrenadeFlameActor *actor) {
    WpnFlameVec3s sv;
    u8 *p;
    u32 flags;

    if (actor->anim_seq_frame == 1) {
        WpnSmgPartsBuf *parts = F5_PTR_GET(actor->parts_ptr, WpnSmgPartsBuf);
        sv.vx = WPN_GRENADE_MUZZLE_X;
        sv.vy = WPN_GRENADE_MUZZLE_Y;
        sv.vz = 0;
        p = parts->sub.world_mtx;
        esp_spawn_basic(WPN_ESP_MUZZLE_FLASH_LG, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_GRENADE_FLAME_PUFF, actor->rot_y, p, &sv);
        esp_spawn_basic(WPN_ESP_GRENADE_GLOW, 0, p, &sv);
    }
    if (actor->anim_seq_frame == 8 && statmenu_has_weapon_ammo(actor->wpn_flags & WPN_ID_MASK) == 0) {
        actor->routine_sub = WPN_RTN_SUB_NEXT;
        actor->anim_timer = 0;
        actor->anim_frame_lo = 0;
    }
    {
        s32 target = WPN_GRENADE_END_FRAME;
        if (actor->anim_state == WPN_GRENADE_ALT_ANIM_STATE) {
            target = 9;
        }
        if (actor->anim_seq_frame == target) {
            wpn_reset_grenade_break_anim(actor);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(5, WPN_GRENADE_RUMBLE_AMP, WPN_GRENADE_RUMBLE_DUR);
        }
    }
    flags = *F5_PTR_GET(actor->anim_event_ptr, u32);
    if (flags & WPN_ANIM_EVT_SFX_FLAG) {
        sndmgr_queue_sfx_3d((flags & WPN_ANIM_EVT_SFX_ID_MASK) | WPN_SFX_BASE_ID, actor->pos_x);
    }
}

void wpn_fx_grenade_acid(WpnGrenadeAcidActor *actor) {
    SVECTOR sv;
    u8 *p;
    s32 target;
    u32 v;

    if (actor->anim_seq_frame == 1) {
        p = F5_PTR_GET(actor->parts_ptr, WpnSmgPartsBuf)->sub.world_mtx;
        sv.vx = WPN_GRENADE_MUZZLE_X;
        sv.vy = WPN_GRENADE_MUZZLE_Y;
        sv.vz = 0;
        esp_spawn_basic(WPN_ESP_MUZZLE_FLASH_LG, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_GRENADE_FLAME_PUFF, actor->rot_y, p, &sv);
        esp_spawn_basic(WPN_ESP_GRENADE_GLOW, 0, p, &sv);
    }
    if (actor->anim_seq_frame == 8 && statmenu_has_weapon_ammo(actor->wpn_flags & WPN_ID_MASK) == 0) {
        actor->routine_sub = WPN_RTN_SUB_NEXT;
        actor->anim_timer = 0;
        actor->anim_frame_lo = 0;
    }
    target = WPN_GRENADE_END_FRAME;
    if (actor->anim_state == WPN_GRENADE_ALT_ANIM_STATE) {
        target = 9;
    }
    if (actor->anim_seq_frame == target) {
        wpn_reset_grenade_break_anim(actor);
        pad_rumble_add_small(3, 0);
        pad_rumble_add_large(5, WPN_GRENADE_RUMBLE_AMP, WPN_GRENADE_RUMBLE_DUR);
    }
    v = *F5_PTR_GET(actor->anim_event_ptr, u32);
    if (v & WPN_ANIM_EVT_SFX_FLAG) {
        sndmgr_queue_sfx_3d((v & WPN_ANIM_EVT_SFX_ID_MASK) | WPN_SFX_BASE_ID, actor->pos_x);
    }
}

void wpn_fx_bowgun(WpnBowgunFxActor *actor) {
    s32 event_flags;

    event_flags = *F5_PTR_GET(actor->anim_event_ptr, s32);
    if (event_flags & WPN_ANIM_EVT_SFX_FLAG) {
        sndmgr_queue_sfx_3d((event_flags & WPN_ANIM_EVT_SFX_ID_MASK) | WPN_SFX_BASE_ID, actor->pos_x);
    }
}

void wpn_fx_colt_saa(WpnColtActor *actor) {
    WpnColtVec3s sv1;
    WpnColtVec3s sv2;
    u8 *p;

    if (actor->anim_seq_frame == 2) {
        p = F5_PTR_GET(actor->parts_ptr, WpnSmgPartsBuf)->sub.world_mtx;
        sv1.vx = WPN_COLT_MUZZLE_X;
        sv1.vy = WPN_COLT_MUZZLE_Y1;
        sv1.vz = 0;
        esp_spawn_basic(WPN_ESP_MUZZLE_FLASH_MD, 0, p, &sv1);
        sv1.vy = WPN_COLT_MUZZLE_Y2;
        esp_spawn_basic(WPN_ESP_COLT_FLASH_B, 0, p, &sv1);
        esp_spawn_basic(WPN_ESP_COLT_FLASH_C, (s16)(actor->rot_y + ANGLE_180), p, &sv1);
        esp_spawn_basic(WPN_ESP_COLT_SMOKE_A, 0, p, &sv1);
        sv1.vy = WPN_COLT_MUZZLE_Y3;
        esp_spawn_basic(WPN_ESP_COLT_SMOKE_B, 0, p, &sv1);
        sv1.vy = WPN_COLT_MUZZLE_Y4;
        sv2.vz = ANGLE_90;
        sv2.vx = 0;
        sv2.vy = 0;
        esp_spawn_with_rot(WPN_ESP_COLT_SPARK, 0, p, &sv1, &sv2);
    }
}

void wpn_fx_sparkshot_noop(void) {

}

void wpn_fx_smg(WpnSmgActor *actor) {
    WpnSmgVec3s sv;
    WpnMuzzlePart *p;

    if ((u8)(actor->anim_seq_frame % 3) == 1) {
        p = &F5_PTR_GET(actor->parts_ptr, WpnSmgPartsBuf)->sub;
        sv.vx = WPN_SMG_MUZZLE_X;
        sv.vy = WPN_SMG_MUZZLE_Y;
        if (((WpnSmgGameView *)g_game_state)->character_id >= PL_CHAR_HUNK) {
            sv.vz = -WPN_SMG_MUZZLE_Z_HUNK;
        } else {
            sv.vz = -WPN_SMG_MUZZLE_Z_STD;
        }
        esp_spawn_basic(WPN_ESP_MUZZLE_FLASH_SMG, 0, &p->world_mtx, &sv);
        esp_spawn_basic(WPN_ESP_COLT_SMOKE_B, 0, &p->world_mtx, &sv);
        wpn_trigger_fire_rumble(actor);
    }
    if ((u8)(actor->anim_seq_frame % 6) == 1) {
        WpnSmgPartsBuf *q = F5_PTR_GET(actor->parts_ptr, WpnSmgPartsBuf);
        sv.vx = WPN_SMG_SHELL_X;
        sv.vy = WPN_SMG_SHELL_Y;
        sv.vz = WPN_SMG_SHELL_Z;
        esp_spawn_basic(WPN_ESP_SMG_SHELL, (s16)(((WpnSmgGameView *)g_game_state)->player_rot_y + WPN_SMG_SHELL_ANGLE_OFS), &q->sub.world_mtx, &sv);
    }
}

void wpn_fx_flamethrower(WpnFlamethrowerActor *actor) {
    SVec3 muzzle_ofs;
    s32 a1;

    if ((u8)(actor->anim_seq_frame % 3U) == 1) {
        u8 *a2 = F5_PTR_GET(actor->parts_ptr, WpnSmgPartsBuf)->sub.world_mtx;
        a1 = ((WpnFlameGameView *)g_game_state)->player_rot_y;
        muzzle_ofs.x = WPN_FLAME_MUZZLE_X;
        muzzle_ofs.y = WPN_GRENADE_MUZZLE_Y;
        muzzle_ofs.z = 0;
        esp_spawn_basic(WPN_ESP_FLAME_JET, a1, a2, &muzzle_ofs);
        g_gameloop_muzzle_flash_flag = 1;
    }
    if (actor->anim_seq_frame == 1) {
        a1 = (s32)F5_PTR_ADDR(F5_PTR_GET(actor->parts_ptr, WpnSmgPartsBuf));
        sndmgr_queue_sfx_3d(WPN_SFX_BASE_ID, F5_PTR(WpnSmgPartsBuf, a1)->sub.sfx_pos);
        wpn_trigger_fire_rumble(actor);
    }
    if (actor->anim_seq_frame == WPN_FLAME_LOOP_FRAME) {
        sndmgr_queue_sfx_3d(WPN_SFX_FLAME_LOOP, F5_PTR_GET(actor->parts_ptr, WpnSmgPartsBuf)->sub.sfx_pos);
    }
}

void wpn_fx_rocket_launcher(WpnRocketActor *actor) {
    s16 vec[3];

    if (actor->anim_seq_frame == 1) {
        u8 *base = F5_PTR_GET(actor->parts_ptr, WpnSmgPartsBuf)->sub.world_mtx;
        vec[0] = 0;
        vec[1] = WPN_ROCKET_MUZZLE_Y;
        vec[2] = 0;
        esp_spawn_basic(WPN_ESP_MUZZLE_FLASH_LG, 0, base, vec);
        esp_spawn_basic(WPN_ESP_ROCKET_EXHAUST, actor->rot_y, base, vec);
        esp_spawn_basic(WPN_ESP_ROCKET_SMOKE_A, 0, base, vec);
        vec[0] = WPN_ROCKET_BACKBLAST_X;
        vec[1] = -WPN_ROCKET_BACKBLAST_Y;
        esp_spawn_basic(WPN_ESP_ROCKET_SMOKE_B, 0, base, vec);
    }
}

void wpn_fx_gatling(WpnGatlingActor *actor) {
    SVEC muzzle_ofs;
    SVEC muzzle_rot;
    u8 *p;
    u8 m;

    if ((u8)(actor->anim_seq_frame % 3) == 1) {
        p = F5_PTR_GET(actor->parts_ptr, WpnSmgPartsBuf)->sub.world_mtx;
        muzzle_ofs.x = -WPN_GATLING_MUZZLE_X;
        muzzle_ofs.y = WPN_GATLING_MUZZLE_Y;
        muzzle_ofs.z = 0;
        muzzle_rot.x = 0;
        muzzle_rot.y = -WPN_GATLING_MUZZLE_ROT_Y;
        muzzle_rot.z = ANGLE_90;
        esp_spawn_basic(WPN_ESP_MUZZLE_FLASH_MD, 0, p, &muzzle_ofs);
        esp_spawn_basic(WPN_ESP_GATLING_SMOKE_A, 0, p, &muzzle_ofs);
        muzzle_ofs.x = -WPN_GATLING_SPARK_X;
        muzzle_ofs.y = WPN_GATLING_SPARK_Y;
        esp_spawn_with_rot(WPN_ESP_GATLING_SPARK, 0, p, &muzzle_ofs, &muzzle_rot);
        wpn_trigger_fire_rumble(actor);
    }
    m = actor->anim_seq_frame % 6;
    if (m == 1) {
        WpnSmgPartsBuf *p2 = F5_PTR_GET(actor->parts_ptr, WpnSmgPartsBuf);
        muzzle_ofs.x = -WPN_GATLING_MUZZLE_X;
        muzzle_ofs.y = WPN_GATLING_SMOKE_Y;
        muzzle_ofs.z = 0;
        esp_spawn_basic(WPN_ESP_GATLING_SMOKE_B, 0, p2->sub.world_mtx, &muzzle_ofs);
        if ((u8)(actor->anim_seq_frame % 6) == m) {
            WpnSmgPartsBuf *p3;
            p3 = F5_PTR_GET(actor->parts_ptr, WpnSmgPartsBuf);
            muzzle_ofs.y = WPN_GATLING_SHELL_Y;
            muzzle_ofs.x = -WPN_GATLING_MUZZLE_X;
            muzzle_ofs.z = WPN_GATLING_SHELL_Z;
            {
                u32 rnd = (u8)actor_rand_u8();
                u16 v = ((WpnGatlingGameView *)g_game_state)->player_rot_y;
                u32 off = (u8)(rnd % WPN_GATLING_SHELL_ANGLE_MOD) * WPN_GATLING_SHELL_ANGLE_STEP + WPN_GATLING_SHELL_ANGLE_BASE;
                esp_spawn_basic(WPN_ESP_GATLING_SHELL, (s16)(v + off), p3->sub.world_mtx, &muzzle_ofs);
            }
        }
    }
}

void wpn_action_lower_aim(WpnLowerAimActor *actor, s32 anim_bank_a, s32 anim_bank_b, s32 input_mask) {
    SVEC3 splash_ofs;

    if (actor->routine.b.r3 == 0) {
        actor->routine.b.r3 = 1;
        actor->anim_state = WPN_ANIM_LOWER_AIM;
    }
    if (actor->water_level_y != 0) {
        WpnLowerAimPartsBuf *p = F5_PTR_GET(actor->parts_ptr, WpnLowerAimPartsBuf);
        splash_ofs.vx = 0;
        splash_ofs.vy = WPN_WATER_SPLASH_OFS_Y;
        splash_ofs.vz = 0;
        if (actor->water_level_y < p->part_a_pos_y + WPN_WATER_SPLASH_MARGIN_Y) {
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + WPN_ESP_WATER_SPLASH_BASE) | WPN_ESP_WATER_SPLASH_TYPE, actor->rot_y, p->muzzle_mtx, &splash_ofs);
        }
        p = F5_PTR_GET(actor->parts_ptr, WpnLowerAimPartsBuf);
        if (actor->water_level_y < p->part_b_pos_y + WPN_WATER_SPLASH_MARGIN_Y) {
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + WPN_ESP_WATER_SPLASH_BASE) | WPN_ESP_WATER_SPLASH_TYPE, actor->rot_y, p->part_b_mtx, &splash_ofs);
        }
    }
    {
        s32 x = ((WpnLowerAimGameView *)g_game_state)->stick_x;
        if ((input_mask & 8) || x < k_analog_stick_deadzone_neg_x) {
            actor->rot_y -= WPN_LOWER_AIM_TURN_STEP;
        }
        if ((input_mask & 2) || x > k_analog_stick_deadzone_pos_x) {
            actor->rot_y += WPN_LOWER_AIM_TURN_STEP;
        }
    }
    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), WPN_ANIM_RATE_LOWER_AIM) != 0) {
        actor->routine.word = RE2_RTN_MOVE_0;
        actor->action_flags &= ~WPN_ACT_FLG_AIM_CLEAR;
        ((WpnLowerAimGameView *)g_game_state)->game_flags &= ~WPN_GAME_FLG_AIM_CLEAR;
    }
}

void wpn_action_reload(WpnReloadActor *actor, s32 anim_bank_a, s32 anim_bank_b) {
    Vec3s shell_ofs;
    s32 v;

    if (actor->routine.b.r3 == 0) {
        actor->routine.b.r3 = 1;
        actor->anim_state = WPN_ANIM_RELOAD;
    }
    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), WPN_ANIM_RATE_RELOAD) != 0) {
        actor->routine.sub = WPN_RTN_SUB_NEXT;
    }
    v = *F5_PTR_GET(actor->anim_event_ptr, s32);
    if (v & WPN_ANIM_EVT_SFX_FLAG) {
        sndmgr_queue_sfx_3d((v & WPN_ANIM_EVT_SFX_ID_MASK) | WPN_SFX_BASE_ID, actor->pos_x);
    }
    if ((*F5_PTR_GET(actor->anim_event_ptr, s32) & WPN_ANIM_EVT_EJECT_FLAG) && (actor->reload_flags & 1)) {
        if ((actor->wpn_flags & WPN_ID_MASK) == WPN_COLT_SAA) {
            WpnSmgPartsBuf *p = F5_PTR_GET(actor->parts_ptr, WpnSmgPartsBuf);
            shell_ofs.x = WPN_COLT_SHELL_OFS_X;
            shell_ofs.y = WPN_COLT_SHELL_OFS_Y;
            shell_ofs.z = 0;
            esp_spawn_basic(WPN_ESP_COLT_RELOAD_SHELL, actor->rot_y, p->sub.world_mtx, &shell_ofs);
        } else {
            wpn_eject_magazine_part(actor);
        }
        actor->reload_flags &= ~1;
    }
    if (*F5_PTR_GET(actor->anim_event_ptr, s32) & WPN_ANIM_EVT_RELOAD_FLAG) {
        statmenu_reload_equipped_weapon();
        actor->reload_flags |= 1;
    }
}

typedef enum WpnSwitchTargetStep {
    WPN_SWITCH_TARGET_SELECT = 0,
    WPN_SWITCH_TARGET_TURN   = 1
} WpnSwitchTargetStep;

void wpn_action_switch_target(WpnSwitchTargetActor *actor) {
    u8 next_timer;
    u8 step;
    WpnSwitchTargetActor *target;

    step = actor->routine.b.r3;
    switch (step) {                              
    case WPN_SWITCH_TARGET_SELECT:
        actor->routine.b.r3 = 1U;
        wpn_select_next_target((WpnTargetActor *)actor);
        target = F5_PTR_GET(actor->lock_target, WpnSwitchTargetActor);
        if (target != actor) {
            actor->anim_state = WPN_ANIM_SWITCH_TARGET;
            actor->switch_timer = WPN_SWITCH_TIMER_INIT_U;
turn_toward_target:
            target = F5_PTR_GET(actor->lock_target, WpnSwitchTargetActor);
            if (target != actor) {
                actor_turn_toward_xz(actor, target->pos_x, target->pos_z, WPN_SWITCH_TURN_STEP);
            }
            if (actor_calc_turn_step_xz(actor, target->pos_x, target->pos_z, WPN_SWITCH_ALIGN_TOL) == 0) {
                actor->routine.sub = WPN_RTN_SUB_NEXT;
            }
            next_timer = actor->switch_timer - 1;
            actor->switch_timer = next_timer;
            if ((s8) next_timer == -1) {
                goto finish_switch;
            }
        } else {
finish_switch:
            actor->routine.sub = WPN_RTN_SUB_NEXT;
        }
        return;
    case WPN_SWITCH_TARGET_TURN:
        goto turn_toward_target;
    }
}

void wpn_select_next_target(WpnTargetActor *actor) {
    s32 target_pos[3];
    s32 idx;
    s32 seen;
    s32 best;
    s32 prev;
    s32 total;
    s32 cnt;
    s32 start;
    WpnTargetActor *e;

    idx = 2;
    seen = 0;
    best = 0;
    prev = 0;
    total = ((WpnTargetGameView *)g_game_state)->enemy_count;
    cnt = total;
    if (cnt == 0) {
        F5_PTR_SET(actor->lock_target, WpnTargetActor, actor);
        return;
    }
    while (!((e = F5_PTR_GET(((WpnTargetGameView *)g_game_state)->actor_ptrs[idx], WpnTargetActor))->be_flag & 1) || (++seen, F5_PTR_GET(actor->lock_target, WpnTargetActor) != e)) {
        idx++;
        if (--cnt == 0) {
            break;
        }
    }
    start = idx;
    idx = start + 1;
    if (total == seen) {
        idx = 2;
    }
    cnt = total;
    do {
        e = F5_PTR_GET(((WpnTargetGameView *)g_game_state)->actor_ptrs[idx], WpnTargetActor);
        if (e->be_flag & 1) {
            s32 ok;
            target_pos[0] = e->center_x;
            target_pos[1] = F5_PTR_GET(e->parts_ptr, Part)[actor->aim_part_idx].world_y;
            target_pos[2] = e->center_z;
            ok = 0;
            if (e->target_hp >= 0 && actor_calc_turn_step_xz(actor, e->pos_x, e->pos_z, ANGLE_90) == 0) {
                ok = (sca_raycast_los(&F5_PTR_GET(actor->parts_ptr, Part)[actor->aim_part_idx].world_x, target_pos, WPN_TARGET_LOS_RADIUS, 1) == 0);
            }
            if (ok != 0 && !(e->wpn_flags & WPN_TARGET_IGNORE_MASK)) {
                prev = best;
                best = idx;
            }
        }
        if (&((WpnTargetGameView *)g_game_state)->actor_ptrs[idx] == F5_PTR_GET(((WpnTargetGameView *)g_game_state)->enemy_list_end, F5_PTR_CELL(WpnTargetActor))) {
            idx = 2;
        } else {
            idx++;
        }
        cnt--;
    } while (cnt != 0);

    if (best == 0) {
        F5_PTR_SET(actor->lock_target, WpnTargetActor, actor);
        return;
    }
    if (start == best && prev != 0) {
        best = prev;
    }
    F5_PTR_SET(actor->lock_target, WpnTargetActor, F5_PTR_GET(((WpnTargetGameView *)g_game_state)->actor_ptrs[best], WpnTargetActor));
}

s32 wpn_bowgun_spawn_bolt(WpnBowgunActor *actor, s32 bolt_slot) {
    WpnBowgunBoltSlot *p;
    WpnBowgunHeaderPart *sub;
    s32 cnt;
    u16 k;

    { WpnBowgunSpawnPartsBuf *b0 = F5_PTR_GET(actor->parts_ptr, WpnBowgunSpawnPartsBuf); p = b0->arr; sub = &b0->weapon_part; }
    cnt = 6;
    k = 0;
    do {
        if (p->bolt_state == INVALID_IDX_U8) {
            p->bolt_state = 0;
            p->be_flag = 1;
            p->local_pos_x = WPN_BOWGUN_BOLT_X;
            p->bolt_active = 1;
            p->local_pos_y = WPN_BOWGUN_BOLT_Y;
            p->local_pos_z = 0;
            if (bolt_slot == 1) { p->local_pos_z = WPN_BOWGUN_BOLT_SPREAD_Z; }
            if (bolt_slot == 2) { p->local_pos_z = -WPN_BOWGUN_BOLT_SPREAD_Z; }
            {
                u16 *dm = &p->m[0][0];
                s32 i = 2;
                u16 *sm = (u16 *)&k_gte_identity_rot3x3[0][0];
                do {
                    u16 *d = dm; s32 j = 2; u16 *s = sm;
                    do { *d++ = *s++; j--; } while (j != -1);
                    dm += 3; i--; sm += 3;
                } while (i != -1);
            }
            gte_comp_matrix_asm(F5_PTR_GET(p->parent_mtx, void), p->m, p->world_mtx);
            p->bolt_yaw = actor->rot_y;
            {
                void *tmp = F5_PTR_GET(actor->parts_ptr, WpnBowgunSpawnPartsBuf);
                void *t2;
                p->be_flag = 1;
                t2 = &((WpnBowgunSpawnPartsBuf *)tmp)->weapon_part;
                tmp = ((WpnBowgunSpawnPartsBuf *)tmp)->weapon_part.muzzle_mtx;
                F5_PTR_SET(p->parent_mtx, void, tmp);
                F5_PTR_SET(p->owner_part_ptr, void, t2);
            }
            sub->bolt_slot_idx = k;
            return 1;
        }
        if ((F5_PTR_ADDR(p) << 1) & 1U) { F5_PTR_SET(p->owner_part_ptr, void, F5_PTR(void, INVALID_IDX_U8)); }
        p++;
        k++;
    } while (--cnt != 0);
    sub->bolt_slot_idx++;
    if (sub->bolt_slot_idx >= 3) { sub->bolt_slot_idx = 0; }
    {
        s32 i = 2;
        u16 *sm = (u16 *)&k_gte_identity_rot3x3[0][0];
        s32 neg1 = -1;
        s32 one;
        WpnBowgunSpawnPartsBuf *tmp;
        WpnBowgunHeaderPart *t2;
        u8 *mtx;
        u16 *dm;
        p = &F5_PTR_GET(actor->parts_ptr, WpnBowgunSpawnPartsBuf)->arr[sub->bolt_slot_idx];
        if ((F5_PTR_ADDR(p) << 1) & 1U) { *(s32 *)WPN_BOWGUN_DEAD_PTR_200 = 0; }
        one = 1;
        p->bolt_state = 0;
        if ((F5_PTR_ADDR(actor) << 1) & 1U) { *(s32 *)WPN_BOWGUN_DEAD_PTR_204 = 0; }
        p->be_flag = one;
        p->bolt_active = one;
        p->bolt_yaw = actor->rot_y;
        dm = &p->m[0][0];
        tmp = F5_PTR_GET(actor->parts_ptr, WpnBowgunSpawnPartsBuf);
        one = p->be_flag;
        one |= WPN_BOWGUN_REUSE_FLAG;
        p->be_flag = one;
        t2 = &tmp->weapon_part;
        mtx = tmp->weapon_part.muzzle_mtx;
        if ((F5_PTR_ADDR(t2) << 1) & 1U) { F5_PTR_SET(p->owner_part_ptr, void, mtx); }
        F5_PTR_SET(p->parent_mtx, void, mtx);
        F5_PTR_SET(p->owner_part_ptr, void, t2);
        if (((u32)bolt_slot << 1) & 1U) {
            *(s32 *)WPN_BOWGUN_DEAD_PTR_100 = one; *(s32 *)WPN_BOWGUN_DEAD_PTR_104 = one; *(s32 *)WPN_BOWGUN_DEAD_PTR_108 = one;
            F5_PTR_STORE(WPN_BOWGUN_DEAD_PTR_10C, void, t2);
        }
        do {
            u16 *d = dm; s32 j = 2; u16 *s = sm;
            do { *d++ = *s++; j--; } while (j != neg1);
            dm += 3; i--; sm += 3;
        } while (i != neg1);
    }
    p->local_pos_x = WPN_BOWGUN_BOLT_X;
    p->local_pos_y = WPN_BOWGUN_BOLT_Y;
    p->local_pos_z = 0;
    if (bolt_slot == 1) { p->local_pos_z = WPN_BOWGUN_BOLT_SPREAD_Z; }
    if (bolt_slot == 2) { p->local_pos_z = -WPN_BOWGUN_BOLT_SPREAD_Z; }
    gte_comp_matrix_asm(F5_PTR_GET(p->parent_mtx, void), p->m, p->world_mtx);
    return 0;
}

s32 wpn_bowgun_reset_bolts(WpnBowgunResetActor *actor) {
    WpnBowgunResetBoltSlot *p = F5_PTR_GET(actor->parts_ptr, WpnBowgunPartsBuf)->arr;
    s32 k = 6;
    void *tmp;

    do {
        s16 *drow;
        s32 i;
        s16 *srow;

        p->bolt_state = INVALID_IDX_U8;
        p->be_flag = 0;
        p->bolt_active = 0;
        drow = &p->m[0][0];
        i = 2;
        srow = &k_gte_identity_rot3x3[0][0];
        do {
            s16 *d = drow;
            s32 j = 2;
            s16 *s = srow;
            do {
                *d++ = *s++;
                j--;
            } while (j != -1);
            drow += 3;
            srow += 3;
            i--;
        } while (i != -1);
        gte_comp_matrix_asm(F5_PTR_GET(p->parent_mtx, void), p->m, p->world_mtx);
        p->bolt_yaw = actor->rot_y;
        tmp = F5_PTR_GET(actor->parts_ptr, WpnBowgunPartsBuf);
        F5_PTR_SET(p->parent_mtx, void, ((WpnBowgunPartsBuf *)tmp)->muzzle_mtx);
        tmp = ((WpnBowgunPartsBuf *)tmp)->weapon_part_hdr;
        F5_PTR_SET(p->owner_part_ptr, void, tmp);
        p++;
        k--;
    } while (k != 0);
    tmp = F5_PTR_GET(actor->parts_ptr, WpnBowgunPartsBuf);
    ((WpnBowgunPartsBuf *)tmp)->bolt_slot_idx = 0;
    return 0;
}

WpnHomingEnemyActor *wpn_find_homing_enemy(Vec32 *origin, s16 aim_yaw, u32 max_dist, s16 max_angle) {
    s32 dx;
    WpnHomingEnemyActor *best = NULL;
    F5_PTR_CELL(WpnHomingEnemyActor) *ep;
    u32 best_dist;

    if (((WpnHomingGameView *)g_game_state)->enemy_count == 0) {
        return F5_PTR_GET(((WpnHomingGameView *)g_game_state)->player_actor, WpnHomingEnemyActor);
    }
    best_dist = max_dist;
    ep = g_enemy_ptr_list;
    do {
        WpnHomingEnemyActor *e = F5_PTR_GET(*ep, WpnHomingEnemyActor);
        if (!(e->be_flag & 1)) {
            ep++;
            continue;
        }
        if (!(e->wpn_flags & WPN_HOMING_IGNORE_MASK)) {
            s32 dz;
            u32 dist;
            s32 ang;
            dx = origin->x - e->x;
            dz = origin->z - e->z;
            dist = gte_sqrt_u32(dx * dx + dz * dz);
            ang = (s16)actor_atan2_xz((s16)origin->x, (s16)origin->z, (s16)e->x, (s16)e->z);
            if (e->target_hp >= 0) {
                if (wpn_step_angle_toward(ang, aim_yaw, max_angle, &dx) == 0 && dist < best_dist) {
                    best_dist = dist;
                    best = e;
                }
            }
        }
        ep++;
    } while (ep != F5_PTR_GET(((WpnHomingGameView *)g_game_state)->enemy_list_end, F5_PTR_CELL(WpnHomingEnemyActor)));
    if (best == NULL) {
        return F5_PTR_GET(((WpnHomingGameView *)g_game_state)->player_actor, WpnHomingEnemyActor);
    }
    return best;
}
