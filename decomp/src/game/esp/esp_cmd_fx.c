/* game/esp/esp_cmd_fx.c (33 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

#define ESP_BE_FLG_ACID_EXPLODE       0x8403
#define ESP_CMD_ID_ACID_EXPLODE       0x31
#define ESP_SFX_ACID_EXPLODE          0x01130001
#define ESP_HIT_MASK_ACID_ROUND       0x1002000B
#define ESP_FLOOR_STEP_Y              0x708
#define ESP_ACID_EXPLODE_VEL_Y        0xF0
#define ESP_ACID_EXPLODE_STEP_Y_SHORT 0x1D6
#define ESP_ACID_EXPLODE_ACC_X        0x17
#define ESP_ACID_EXPLODE_STEP_Y_LONG  0x258
#define ESP_FX_ACID_MIST_LARGE        0x030F2000
#define ESP_FX_ACID_SMOKE_LARGE       0x040C2000
#define ESP_FX_ACID_SPARK_MED         0x041D1800
#define ESP_FX_ACID_BURST_A           0x031F2000
#define ESP_FX_ACID_BURST_B           0x03142000
#define ESP_FX_ACID_CLOUD_XL          0x040D2800
#define ESP_SUB_CMD_FLAME_STOP        0x40
#define ESP_SFX_ACID_DROP_HIT         0x03060001
#define ESP_FX_ACID_MIST_SMALL        0x030F1400
#define ESP_SFX_ACID_SPLASH           0x03040001
#define ESP_ACID_SPLASH_FRAME         0xD
#define ESP_FX_ACID_MIST_XL           0x030F2800
#define ESP_BE_FLG_ACID_SPLASH        0xB001
#define ESP_FLOOR_QUERY_RANGE         0x2000
#define ESP_ACID_PROJ_HIT_RADIUS      0x1F4
#define ESP_SFX_ACID_HIT_BASE         0x03060000
#define ESP_ACTOR_FLAG_ALT_HIT_SFX    0x2000
#define ESP_SFX_ACID_HIT_ALT_BASE     0x03160000
#define ESP_PLAYER_ID_LIMIT_U         0x10U
#define ESP_RUMBLE_ACID_DUR           0xE
#define ESP_RUMBLE_ACID_START         0xB4
#define ESP_RUMBLE_ACID_END           0x3C
#define ESP_CMD_ID_ACID_TRACK         0x38
#define ESP_ACID_GLOB_HIT_RADIUS      0x258
#define ESP_ACID_GLOB_HIT_DMG         0x14
#define ESP_POISON_TIMER_INIT         0x1518
#define ESP_PUDDLE_MIN_SCALE_Y_U      0x1001U
#define ESP_CMD_ID_ACID_PUDDLE        0x39
#define ESP_PUDDLE_SETTLE_SCALE_X     0x1100
#define ESP_PUDDLE_SETTLE_SCALE_Y     0xA00
#define ESP_SMOKE_PUFF_BASE_FRAMES    0xA
#define ESP_GROW_SCALE_INC            0x87
#define ESP_SFX_GAS_HIT               0x031D0001
#define ESP_FX_ELEC_COLUMN_SEG        0x06042000
#define ESP_INVALID_SLOT_U            0xFFU
#define ESP_WALL_QUERY_RANGE          0x80
#define ESP_BE_FLG_HIDE_MASK          0xDFFF
#define ESP_PHASE_STEP_CLEAR_BIT0     0xFFFE
#define ESP_BE_FLG_DRIP_VISIBLE       0x2003
#define ESP_SURFACE_SPLASH_SCALE_PCT  0x8C
#define ESP_FX_SURFACE_SPLASH_BASE    0x0F010000
#define ESP_FX_WATER_SPLASH_BASE      0x1A000000
#define ESP_SUB_ID_GROUP_MASK         0xF8
#define ESP_BE_FLG_BLOOD_SPRAY        0x8002
#define ESP_BLOOD_SPRAY_DURATION      0x5A
#define ESP_FX_BLOOD_SPRAY_BASE       0x26000000
#define ESP_RAND_YAW_STEP             0x190
#define ESP_BLOOD_SPRAY_SHRINK_THRESH 0x41
#define ESP_FLAME_SPARK_SCALE_BASE    0x2100
#define ESP_FX_FLAME_SPARK_BASE       0x05060000
#define ESP_HIT_MASK_FLAMETHROWER     0x20010
#define ESP_FX_WATER_STREAM_BASE      0x1C020000
#define ESP_BE_FLG_WATER_STREAM_SEG   0xB003
#define ESP_CMD_ID_WATER_STREAM_SEG   0x44
#define ESP_WATER_STREAM_WAIT_INIT    0x55
#define ESP_COMMON_FLAG_STEAM_SHUTOFF 0x76
#define ESP_STEAM_SHUTOFF_FRAMES      0x5B
#define ESP_STEAM_SUB_ID_SHIFTED      0x10000
#define ESP_BE_FLG_STEAM_JET          0xB803
#define ESP_POISON_AURA_HIT_RADIUS    0x12C
#define ESP_SPLASH_SPREAD_ANG_LO      0x270
#define ESP_SPLASH_SPREAD_ANG_HI      0xD90
#define ESP_FX_MOTH_DUST_HIT          0x030F1000
#define ESP_FX_MOTH_DUST_SETTLE       0x04091800
#define ESP_WING_DUST_CENTER_ROT_Z    0x82
#define ESP_WING_DUST_LEFT_ROT_Y      0x768
#define ESP_WING_DUST_RIGHT_ROT_Y     0x898
#define ESP_WING_DUST_SIDE_ROT_Z      0xFC4

typedef enum EspAcidExplodeStep {
    ESP_ACID_EXPLODE_IMPACT  = 0,
    ESP_ACID_EXPLODE_BURST_1 = 1,
    ESP_ACID_EXPLODE_BURST_2 = 2,
    ESP_ACID_EXPLODE_BURST_3 = 3,
    ESP_ACID_EXPLODE_FINISH  = 4
} EspAcidExplodeStep;

typedef enum EspSmokePuffPhase {
    ESP_SMOKE_PUFF_KILL   = 0,
    ESP_SMOKE_PUFF_SHRINK = 1,
    ESP_SMOKE_PUFF_GROW   = 2
} EspSmokePuffPhase;

typedef enum EspBloodSprayStep {
    ESP_BLOOD_SPRAY_INIT = 0,
    ESP_BLOOD_SPRAY_EMIT = 1
} EspBloodSprayStep;

typedef enum EspMothDustSide {
    ESP_MOTH_DUST_CENTER = 0,
    ESP_MOTH_DUST_LEFT   = 1,
    ESP_MOTH_DUST_RIGHT  = 2
} EspMothDustSide;

typedef struct {
    u8 raw[2][8];
} EspExplosionHitboxPair;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VECTOR;
typedef struct {
    s8 cmd_wait;
    s8 cmd_id;
    u8 pad02[6];
    s8 acc_x;
    s8 acc_y;
    u8 pad0A;
    u8 mode_flag;
    s16 vel_x;
    s16 vel_y;
    u8 pad10[2];
    u16 phase_step;
    u8 pad14[4];
    u16 be_flg;
    u8 pad1A[8];
    s16 dir_y;
    u8 pad24[0x10];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
} EspAcidExplodeSlot;
typedef struct {
    u8 pad0[2];
    s8 sub_cmd_hit;
    s8 sub_cmd_miss;
    u8 pad4[4];
    s8 acc_x;
    u8 pad9[3];
    s16 vel_x;
    u8 pade[4];
    u16 phase_step;
} EspFlamePoolSlot;
typedef struct {
    s32 cmd_header;
    u8 pad4[4];
    s8 acc_x;
    s8 acc_y;
    u8 pada[2];
    s16 vel_x;
    s16 vel_y;
    u8 pad10[0x24];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
} EspAcidDropSlot;
typedef struct {
    s32 cmd_header;
    u8 pad4[4];
    s8 acc_x;
    s8 acc_y;
    u8 padA[2];
    s16 vel_x;
    s16 vel_y;
    u8 pad10[8];
    u16 be_flg;
    u8 pad1A[6];
    s8 frame_wait;
    s8 anim_frame;
    u8 pad22[0x12];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
} EspAcidSplashSlot;
typedef struct {
    u8 pad0[2];
    u8 sub_cmd_hit;
    u8 sub_cmd_miss;
    u8 pad04[0x10];
    s32 prev_floor_y;
    u8 pad18[0x1C];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
} EspAcidProjSlot;
typedef struct {
    s32 be_flg;
    u8 pad04[4];
    u8 actor_id;
} EspHitActor;
typedef struct {
    u8 pad0[4];
    u16 scale_x;
    u16 scale_y;
    u8 pad08[0x13];
    s8 sub_phase;
} EspStretchSlot;
typedef struct {
    u8 pad0[2];
    u8 sub_cmd_hit;
    u8 sub_cmd_miss;
    u8 pad04[0x10];
    s32 prev_floor_y;
    u8 pad18[6];
    u8 sub_id_flags;
    u8 pad1F[0x15];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
} EspAcidGlobSlot;
typedef struct {
    u8 pad0[8];
    u8 actor_id;
} EspGlobHitActor;
typedef struct {
    u8 pad0[0x19CEF];
    u8 player_invuln_flg;
    u8 pad19CF0[0x44];
    s16 player_poison_timer;
    s8 player_poison_tick;
    u8 pad19D37[0x7C28];
    u8 partner_poison_flg;
} EspPoisonGameState;
typedef struct {
    s8 cmd_wait;
    s8 cmd_id;
    u8 pad02[2];
    u16 scale_x;
    u16 scale_y;
    u8 pad08[1];
    s8 acc_y;
    u8 pad0A[4];
    s16 vel_y;
    u8 pad10[0x24];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u16 base_scale;
} EspAcidPuddleSlot;
typedef struct {
    s8 cmd_wait;
    u8 pad1[3];
    u16 scale_x;
    u16 scale_y;
    u8 pad8[0x10];
    s16 be_flg;
    u8 pad1A;
    s8 sub_phase;
    u8 pad1C[0x26];
    s16 phase_timer;
} EspSmokePuffSlot;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s32 vx, vy, vz;
} EspGasVec3i;
typedef struct {
    u8 pad0[0x21];
    u8 anim_frame;
    s16 dir_y;
    u8 pad24[0x10];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
} EspGasCloudSlot;
typedef struct {
    u8 pad0[8];
    u8 actor_id;
} EspGasHitActor;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} EspElecVec3s;
typedef struct {
    u8 cmd_wait;
    u8 cmd_id;
    u8 pad2[0x16];
    u16 be_flg;
    u8 pad1A[8];
    s16 dir_y;
    u8 pad24[8];
    s16 local_x;
    s16 local_y;
    s16 local_z;
    u8 pad32[0x1A];
    s32 world_mtx_origin;
} EspElecColumnSlot;
typedef struct {
    u8 pad0[0x46];
    s16 rot_y;
    s16 rot_z;
    u8 pad4A[0x32];
} EspElecPoolSlot;
typedef struct {
    u8 cmd_wait;
    u8 cmd_id;
    u8 sub_cmd_hit;
    u8 pad03[6];
    u8 acc_y;
    u8 pad0a[4];
    s16 vel_y;
    u8 pad10[2];
    u16 phase_step;
    u8 pad14[2];
    u16 floor_y_cap;
    u8 pad18[0x1e];
    u16 pos_y;
} EspVertStopSlot;
typedef struct {
    u8 spr_id;
    u8 param_1;
    u8 duration;
    u8 pad3[5];
} EspKeyframeEntry;
typedef struct {
    u8 cmd_wait;
    u8 cmd_id;
    u8 sub_cmd_hit;
    u8 sub_cmd_miss;
    s16 scale_x;
    s16 scale_y;
    u8 pad8[3];
    u8 mode_flag;
    u8 padC[0xC];
    u16 be_flg;
    u8 pad1A[6];
    u8 frame_wait;
    u8 anim_frame;
    u8 pad22[0x18];
    u16 base_scale;
    u8 pad3C[0x34];
    EspKeyframeEntry *keyframe_tbl;
} EspDripCycleSlot;
typedef struct {
    u8 pad0[0x19AAC];
    s32 player_pos_y;
    u8 pad1[0x104];
    s16 player_height_ofs;
} EspPlayerHeightGameState;
typedef struct {
    u8 pad0[2];
    u8 sub_cmd_hit;
    u16 scale_x;
    u16 scale_y;
    u8 pad8[0x13];
    s8 sub_phase;
    u8 pad1C[0x1A];
    s16 pos_y;
} EspPlayerYStretchSlot;
typedef struct {
    u8 cmd_wait;
    u8 cmd_id;
    u8 pad0[0x16];
    u16 be_flg;
    u8 pad1[0x22 - 0x1A];
    s16 dir_y;
    u8 pad2[0x34 - 0x24];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u16 base_scale;
} EspSurfaceSplashSlot;
typedef struct {
    u8 pad0[2];
    s8 sub_cmd_hit;
    u8 pad1[0x7C - 3];
} EspSurfaceSplashPoolSlot;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} EspWaterVec3i;
typedef struct {
    u8 pad0[2];
    u8 duration;
    u8 pad3[5];
} EspWaterKeyframe;
typedef struct {
    u8 cmd_wait;
    u8 cmd_id;
    u8 pad2[4];
    u16 scale_y;
    u8 pad8;
    u8 acc_y;
    u8 padA[4];
    u16 vel_y;
    u8 pad10[0x10];
    u8 frame_wait;
    u8 anim_frame;
    u16 dir_y;
    u8 pad24[0x10];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u16 base_scale;
    u8 pad3C[0x34];
    u8 (*keyframe_tbl)[8];
} EspWaterDropSlot;
typedef struct {
    u8 cmd_wait;
    u8 cmd_id;
    u8 sub_cmd_hit;
    u8 sub_cmd_miss;
    u8 pad_04[0x14];
    u16 be_flg;
    u8 pad_1A[0x4];
    u8 sub_id_flags;
    u8 pad_1F[0x3];
    u16 dir_y;
    u8 pad_24[0x8];
    s32 local_x;
    u8 pad_30[0xA];
    u16 base_scale;
    u8 pad_3C[0x30];
    s32 parent_mtx;
} EspBloodSpraySlot;
typedef struct {
    u8 raw[8];
} EspFlamethrowerHitbox;
typedef struct {
    u8 pad0[2];
    u8 duration;
    u8 pad3[5];
} EspFlameKeyframe;
typedef struct {
    u8 pad0[2];
    u8 sub_cmd_hit;
    u8 sub_cmd_miss;
    u8 pad4[4];
    s8 acc_x;
    s8 acc_y;
    u8 padA[2];
    s16 vel_x;
    s16 vel_y;
    u8 pad10[0x10];
    u8 frame_wait;
    u8 anim_frame;
    s16 dir_y;
    u8 pad24[0x10];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u16 base_scale;
    u8 pad3C[0x34];
    EspFlameKeyframe *keyframe_tbl;
} EspFlameJetSlot;
typedef struct {
    u8 pad0[0x19A4C];
    s32 flame_hit_x;
    s32 flame_hit_y;
    s32 flame_hit_z;
} EspFlameHitGameState;
typedef struct {
    s8 cmd_wait;
    s8 cmd_id;
    u8 pad02[4];
    s16 scale_y;
    u8 pad08;
    s8 acc_y;
    u8 pad0A[4];
    s16 vel_y;
    u8 pad10[2];
    s16 phase_step;
    u8 pad14[4];
    u16 be_flg;
    u8 pad1A[7];
    s8 anim_frame;
    s16 dir_y;
    u8 pad24[8];
    u8 local_x[8];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u16 base_scale;
    u8 pad3C[0x40];
} EspWaterStreamSlot;
typedef struct {
    u8 pad0[2];
    u8 sub_cmd_hit;
    u16 scale_x;
    u8 pad6[0xC];
    u16 phase_step;
    u16 prev_floor_y;
    u8 pad16[0xA];
    u8 frame_wait;
    u8 anim_frame;
    u8 pad22[0x22];
    s16 rot_x;
    s16 rot_y;
    u8 pad48[0x28];
    EspKeyframeEntry *keyframe_tbl;
} EspJitterSlot;
typedef struct {
    s8 cmd_wait;
    u8 pad1;
    u8 sub_cmd_hit;
    u8 pad3[5];
    s8 acc_x;
    s8 acc_y;
    u8 padA[2];
    s16 vel_x;
    u8 padE[0x13];
    u8 anim_frame;
} EspSlowDownSlot;
typedef struct {
    s8 cmd_wait;
    s8 cmd_id;
    u8 pad02[0x16];
    s16 be_flg;
    u8 pad1a[4];
    u8 sub_id_flags;
    u8 pad1f[3];
    s16 dir_y;
    u8 pad24[8];
    u16 local_x;
    u8 pad2e[0xC];
    u16 base_scale;
    u8 pad3c[0x30];
    s32 parent_mtx;
} EspRadialBurstSlot;
typedef struct {
    u8 cmd_wait;
    u8 cmd_id;
    u8 pad2[2];
    u16 scale_x;
    u8 pad6[0xC];
    u16 phase_step;
    u16 prev_floor_y;
    u8 pad16[2];
    u16 be_flg;
    u8 pad1A[2];
    u8 esp_id;
    u8 pad1D[5];
    s16 dir_y;
    u8 pad24[8];
    u8 local_x[0xE];
    u16 base_scale;
    u8 pad3C[0x30];
    s32 parent_mtx;
    u8 pad70[0xC];
} EspSteamJetSlot;
typedef struct {
    u8 pad0[0x19D34];
    s16 player_poison_timer;
    s8 player_poison_tick;
    u8 pad1[0x2195F - 0x19D37];
    u8 partner_poison_flg;
} EspAuraGameState;
typedef struct {
    u8 pad0[0x22];
    s16 dir_y;
    u8 pad1[0x34 - 0x24];
    s16 pos[3];
} EspPoisonAuraSlot;
typedef struct {
    u8 cmd_wait;
    u8 cmd_id;
    u8 pad2[0x16];
    s16 be_flg;
    u8 pad1A[4];
    u8 sub_id_flags;
    u8 pad1F[3];
    s16 dir_y;
    u8 pad24[8];
    s16 local_x;
    s16 local_y;
    s16 local_z;
    u8 pad32[8];
    u16 base_scale;
    u8 pad3C[0x30];
    void *parent_mtx;
} EspTieredBurstSlot;
typedef struct {
    u8 pad0[8];
    s8 acc_x;
    s8 acc_y;
    s8 acc_z;
    u8 pad1[1];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad2[0x3A - 0x12];
    u16 base_scale;
} EspScaleVelSlot;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} EspDustVec3i;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} EspDustVec3s;
typedef struct {
    s8 cmd_wait;
    s8 cmd_id;
    u8 pad02[2];
    u16 scale_x;
    u16 scale_y;
    u8 pad08[0x10];
    s16 be_flg;
    u8 pad1A[1];
    s8 sub_phase;
    u8 pad1C[0x18];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u8 pad3A[2];
    s16 hit_x;
    s16 hit_y;
    s16 hit_z;
} EspMothDustHitSlot;
typedef struct {
    u8 pad0[8];
    u8 actor_id;
    u8 pad09[0xB];
    u8 rot_mtx_raw[0x16];
    s16 pos_x_lo;
    u8 pad2C[2];
    s16 pos_y_lo;
    u8 pad30[2];
    s16 pos_z_lo;
} EspDustHitActor;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} EspDustSettleVec3i;
typedef struct {
    u8 cmd_wait;
    u8 cmd_id;
    u8 pad2[2];
    s16 scale_x;
    s16 scale_y;
    s8 acc_x;
    s8 acc_y;
    u8 padA[2];
    s16 vel_x;
    s16 vel_y;
    u8 pad10[0xB];
    s8 sub_phase;
    u8 pad1C[4];
    u8 frame_wait;
    u8 anim_frame;
    s16 dir_y;
    s16 ofs_x;
    s16 ofs_y;
    s16 ofs_z;
    u8 pad2A[0xA];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u8 pad3A[0xA];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad4A[0x26];
    EspKeyframeEntry *keyframe_tbl;
} EspMothDustSettleSlot;
typedef struct {
    u8 pad0[1];
    s8 cmd_id;
    u8 pad2[0x10];
    u16 phase_step;
    u8 pad14[0x32];
    u16 rot_y;
} EspAcidTrackSlot;
typedef struct {
    s8 cmd_wait;
    u8 pad01[0x1A];
    s8 sub_phase;
    u8 esp_id;
    u8 pad1D;
    u8 sub_id_flags;
    u8 pad1F[3];
    s16 dir_y;
    u8 pad24[8];
    s16 local_pos[3];
    u8 pad32[8];
    u16 base_scale;
    u8 pad3C[8];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad4A[0x22];
    s32 parent_mtx;
    u8 pad70[0xC];
} EspDualWingDustSlot;

extern EspExplosionHitboxPair k_esp_explosion_hitboxes;
extern s32 k_gte_identity_mtx;
extern void (*k_esp_cmd_dispatch_table[])(void);
extern s32 g_sca_query_hit_flags;
extern SVECTOR k_esp_gas_hit_box;
extern EspFlamethrowerHitbox k_esp_flamethrower_hitbox;
extern s32 g_common_flags;

extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void esp_cmd_init_floor_tracker(void);
extern s32 col_point_vs_actors(s16 *, s32, s32);
extern void esp_step_active_slot(s32);
extern s32 bitflag_test(void *, s32);
extern u8 *g_esp_cur_slot;
extern u8 g_esp_slot_pool[];
extern u8 g_game_state[];
extern u8 g_gameloop_muzzle_flash_flag[];
extern u8 actor_rand_u8(void);
extern s32 aot_get_water_height_at(s32, s32);
extern void esp_cmd_next_keyframe(void);
extern void esp_cmd_next_keyframe_rand(void);
extern u8 esp_spawn_deferred(u32, s32, void *, void *);
extern s32 sca_query_floor_ceil_y(void *, s32, s32, s32);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern void *wpn_check_box_hit_enemies(void *, s32, void *, u32);
extern void *wpn_check_radius_hit_players(void *, s32, s32);

void esp_cmd_acid_round_explosion(void) {

    VECTOR pos;
    EspExplosionHitboxPair buf = k_esp_explosion_hitboxes;
    void *ptr;

    pos.x = ((EspAcidExplodeSlot *)g_esp_cur_slot)->pos_x;
    pos.y = ((EspAcidExplodeSlot *)g_esp_cur_slot)->pos_y;
    pos.z = ((EspAcidExplodeSlot *)g_esp_cur_slot)->pos_z;

    switch (((EspAcidExplodeSlot *)g_esp_cur_slot)->phase_step) {
    case ESP_ACID_EXPLODE_IMPACT:
        ((EspAcidExplodeSlot *)g_esp_cur_slot)->phase_step = ESP_ACID_EXPLODE_BURST_1;
        ((EspAcidExplodeSlot *)g_esp_cur_slot)->be_flg = ESP_BE_FLG_ACID_EXPLODE;
        ((EspAcidExplodeSlot *)g_esp_cur_slot)->cmd_wait = 0;
        ((EspAcidExplodeSlot *)g_esp_cur_slot)->cmd_id = ESP_CMD_ID_ACID_EXPLODE;
        sndmgr_queue_sfx_3d(ESP_SFX_ACID_EXPLODE, &pos);
        if (!(((EspAcidExplodeSlot *)g_esp_cur_slot)->be_flg & S8_SIGN_BIT)) {
            wpn_check_box_hit_enemies(&pos, ((EspAcidExplodeSlot *)g_esp_cur_slot)->dir_y, buf.raw[0], ESP_HIT_MASK_ACID_ROUND);
            pos.y += ESP_FLOOR_STEP_Y;
            wpn_check_box_hit_enemies(&pos, ((EspAcidExplodeSlot *)g_esp_cur_slot)->dir_y, buf.raw[0], ESP_HIT_MASK_ACID_ROUND);
        } else {
            wpn_check_box_hit_enemies(&pos, ((EspAcidExplodeSlot *)g_esp_cur_slot)->dir_y, buf.raw[1], ESP_HIT_MASK_ACID_ROUND);
            pos.y += ESP_FLOOR_STEP_Y;
            wpn_check_box_hit_enemies(&pos, ((EspAcidExplodeSlot *)g_esp_cur_slot)->dir_y, buf.raw[1], ESP_HIT_MASK_ACID_ROUND);
        }
        {
            EspAcidExplodeSlot *p = ((EspAcidExplodeSlot *)g_esp_cur_slot);
            if (p->mode_flag == INVALID_IDX_U8) {
                p->vel_y = ESP_ACID_EXPLODE_VEL_Y;
                p->acc_x = 0;
                p->vel_x = 0;
                p->pos_y -= ESP_ACID_EXPLODE_STEP_Y_SHORT;
                ((EspAcidExplodeSlot *)g_esp_cur_slot)->acc_y = 0;
            } else {
                p->acc_x = -ESP_ACID_EXPLODE_ACC_X;
                p->vel_x = 0;
                p->vel_y = ESP_ACID_EXPLODE_VEL_Y;
                ((EspAcidExplodeSlot *)g_esp_cur_slot)->acc_y = 0;
            }
        }
        esp_spawn_deferred(ESP_FX_ACID_MIST_LARGE, ((EspAcidExplodeSlot *)g_esp_cur_slot)->dir_y, &k_gte_identity_mtx, &((EspAcidExplodeSlot *)g_esp_cur_slot)->pos_x);
        esp_spawn_deferred(ESP_FX_ACID_SMOKE_LARGE, ((EspAcidExplodeSlot *)g_esp_cur_slot)->dir_y, &k_gte_identity_mtx, &((EspAcidExplodeSlot *)g_esp_cur_slot)->pos_x);
        esp_spawn_deferred(ESP_FX_ACID_SPARK_MED, ((EspAcidExplodeSlot *)g_esp_cur_slot)->dir_y, &k_gte_identity_mtx, &((EspAcidExplodeSlot *)g_esp_cur_slot)->pos_x);
        break;
    case ESP_ACID_EXPLODE_BURST_1:
        ((EspAcidExplodeSlot *)g_esp_cur_slot)->phase_step = ESP_ACID_EXPLODE_BURST_2;
        if (((EspAcidExplodeSlot *)g_esp_cur_slot)->mode_flag == INVALID_IDX_U8) {
            ((EspAcidExplodeSlot *)g_esp_cur_slot)->pos_y -= ESP_ACID_EXPLODE_STEP_Y_LONG;
        }
        esp_spawn_deferred(ESP_FX_ACID_BURST_A, ((EspAcidExplodeSlot *)g_esp_cur_slot)->dir_y, &k_gte_identity_mtx, &((EspAcidExplodeSlot *)g_esp_cur_slot)->pos_x);
        if (((EspAcidExplodeSlot *)g_esp_cur_slot)->mode_flag == INVALID_IDX_U8) {
            ((EspAcidExplodeSlot *)g_esp_cur_slot)->pos_y -= ESP_ACID_EXPLODE_STEP_Y_SHORT;
        }
        break;
    case ESP_ACID_EXPLODE_BURST_2:
        ((EspAcidExplodeSlot *)g_esp_cur_slot)->phase_step = ESP_ACID_EXPLODE_BURST_3;
        if (((EspAcidExplodeSlot *)g_esp_cur_slot)->mode_flag == INVALID_IDX_U8) {
            ((EspAcidExplodeSlot *)g_esp_cur_slot)->pos_y -= ESP_ACID_EXPLODE_STEP_Y_LONG;
        }
        esp_spawn_deferred(ESP_FX_ACID_BURST_B, ((EspAcidExplodeSlot *)g_esp_cur_slot)->dir_y, &k_gte_identity_mtx, &((EspAcidExplodeSlot *)g_esp_cur_slot)->pos_x);
        break;
    case ESP_ACID_EXPLODE_BURST_3:
        ((EspAcidExplodeSlot *)g_esp_cur_slot)->phase_step = ESP_ACID_EXPLODE_FINISH;
        if (((EspAcidExplodeSlot *)g_esp_cur_slot)->mode_flag == INVALID_IDX_U8) {
            ((EspAcidExplodeSlot *)g_esp_cur_slot)->pos_y -= ESP_ACID_EXPLODE_STEP_Y_LONG;
        }
        esp_spawn_deferred(ESP_FX_ACID_CLOUD_XL, ((EspAcidExplodeSlot *)g_esp_cur_slot)->dir_y, &k_gte_identity_mtx, &((EspAcidExplodeSlot *)g_esp_cur_slot)->pos_x);
        break;
    case ESP_ACID_EXPLODE_FINISH:
        if (((EspAcidExplodeSlot *)g_esp_cur_slot)->mode_flag == INVALID_IDX_U8) {
            ((EspAcidExplodeSlot *)g_esp_cur_slot)->pos_y -= ESP_ACID_EXPLODE_STEP_Y_LONG;
        }
        esp_spawn_deferred(ESP_FX_ACID_MIST_LARGE, ((EspAcidExplodeSlot *)g_esp_cur_slot)->dir_y, &k_gte_identity_mtx, &((EspAcidExplodeSlot *)g_esp_cur_slot)->pos_x);
        {
            EspAcidExplodeSlot *p = ((EspAcidExplodeSlot *)g_esp_cur_slot);
            p->cmd_id = 0;
            p->cmd_wait = 0;
            p->be_flg = 0;
        }
        break;
    }
}

void esp_cmd_stop_flame_pool_hit(void) {

    EspFlamePoolSlot *p;
    ((EspFlamePoolSlot *)g_esp_cur_slot)->sub_cmd_hit = ESP_SUB_CMD_FLAME_STOP;
    p = ((EspFlamePoolSlot *)g_esp_cur_slot);
    p->acc_x = 0;
    p->sub_cmd_miss = 0;
    p->vel_x = 0;
    ((EspFlamePoolSlot *)g_esp_cur_slot)->phase_step &= ~2;
}

void esp_cmd_acid_drop_impact(void) {

    s32 pos[3];
    EspAcidDropSlot *p;
    pos[0] = ((EspAcidDropSlot *)g_esp_cur_slot)->pos_x;
    pos[1] = ((EspAcidDropSlot *)g_esp_cur_slot)->pos_y;
    pos[2] = ((EspAcidDropSlot *)g_esp_cur_slot)->pos_z;
    sndmgr_queue_sfx_3d(ESP_SFX_ACID_DROP_HIT, pos);
    esp_spawn_deferred(ESP_FX_ACID_MIST_SMALL, 0, &k_gte_identity_mtx, &((EspAcidDropSlot *)g_esp_cur_slot)->pos_x);
    p = ((EspAcidDropSlot *)g_esp_cur_slot);
    p->acc_y = 0;
    p->acc_x = 0;
    ((EspAcidDropSlot *)g_esp_cur_slot)->vel_y = 0;
    ((EspAcidDropSlot *)g_esp_cur_slot)->vel_x = 0;
    ((EspAcidDropSlot *)g_esp_cur_slot)->cmd_header = 0;
}

void esp_cmd_acid_splash_settle(void) {

    s32 pos[3];
    pos[0] = ((EspAcidSplashSlot *)g_esp_cur_slot)->pos_x;
    pos[1] = ((EspAcidSplashSlot *)g_esp_cur_slot)->pos_y;
    pos[2] = ((EspAcidSplashSlot *)g_esp_cur_slot)->pos_z;
    sndmgr_queue_sfx_3d(ESP_SFX_ACID_SPLASH, pos);
    ((EspAcidSplashSlot *)g_esp_cur_slot)->anim_frame = ESP_ACID_SPLASH_FRAME;
    ((EspAcidSplashSlot *)g_esp_cur_slot)->frame_wait = 2;
    esp_spawn_deferred(ESP_FX_ACID_MIST_XL, 0, &k_gte_identity_mtx, &((EspAcidSplashSlot *)g_esp_cur_slot)->pos_x);
    ((EspAcidSplashSlot *)g_esp_cur_slot)->acc_x = ((EspAcidSplashSlot *)g_esp_cur_slot)->acc_y = 0;
    ((EspAcidSplashSlot *)g_esp_cur_slot)->vel_y = 0;
    ((EspAcidSplashSlot *)g_esp_cur_slot)->vel_x = 0;
    ((EspAcidSplashSlot *)g_esp_cur_slot)->be_flg = ESP_BE_FLG_ACID_SPLASH;
    ((EspAcidSplashSlot *)g_esp_cur_slot)->cmd_header = 0;
}

void esp_cmd_acid_proj_fly_check(void) {

    s32 pos[3];
    s32 v;
    EspHitActor *hit;

    pos[0] = ((EspAcidProjSlot *)g_esp_cur_slot)->pos_x;
    pos[1] = ((EspAcidProjSlot *)g_esp_cur_slot)->pos_y;
    pos[2] = ((EspAcidProjSlot *)g_esp_cur_slot)->pos_z;
    v = aot_get_water_height_at(((EspAcidProjSlot *)g_esp_cur_slot)->pos_x, ((EspAcidProjSlot *)g_esp_cur_slot)->pos_z);
    if (v != 0 && v < ((EspAcidProjSlot *)g_esp_cur_slot)->pos_y) {
        k_esp_cmd_dispatch_table[((EspAcidProjSlot *)g_esp_cur_slot)->sub_cmd_hit]();
        return;
    }
    v = sca_query_floor_ceil_y(pos, 2, ESP_FLOOR_QUERY_RANGE, 0);
    hit = wpn_check_radius_hit_players(pos, ESP_ACID_PROJ_HIT_RADIUS, 5);
    if (hit != NULL) {
        s32 a0 = ESP_SFX_ACID_HIT_BASE;
        if (hit->be_flg & ESP_ACTOR_FLAG_ALT_HIT_SFX) {
            a0 = ESP_SFX_ACID_HIT_ALT_BASE;
        }
        sndmgr_queue_sfx_3d(a0 | 1, pos);
        if (hit->actor_id < ESP_PLAYER_ID_LIMIT_U) {
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(ESP_RUMBLE_ACID_DUR, ESP_RUMBLE_ACID_START, ESP_RUMBLE_ACID_END, 0);
        }
    } else {
        if (v < pos[1]) {
            k_esp_cmd_dispatch_table[((EspAcidProjSlot *)g_esp_cur_slot)->sub_cmd_hit]();
            return;
        }
        if (g_sca_query_hit_flags != 0) {
            if (v != ((EspAcidProjSlot *)g_esp_cur_slot)->prev_floor_y) {
                k_esp_cmd_dispatch_table[((EspAcidProjSlot *)g_esp_cur_slot)->sub_cmd_hit]();
            } else {
                k_esp_cmd_dispatch_table[((EspAcidProjSlot *)g_esp_cur_slot)->sub_cmd_miss]();
            }
        }
        ((EspAcidProjSlot *)g_esp_cur_slot)->prev_floor_y = v;
    }
}

void esp_cmd_init_acid_floor_track(void) {

    esp_cmd_init_floor_tracker();
    ((EspAcidTrackSlot *)g_esp_cur_slot)->cmd_id = ESP_CMD_ID_ACID_TRACK;
    ((EspAcidTrackSlot *)g_esp_cur_slot)->rot_y = ((EspAcidTrackSlot *)g_esp_cur_slot)->phase_step;
}

void esp_cmd_stretch_tall_narrow(void) {

    EspStretchSlot *p = ((EspStretchSlot *)g_esp_cur_slot);
    s32 dummy[1];
    (void)&dummy;

    if (p->sub_phase < 20) {
        s32 v4 = p->scale_x;
        s32 v6;
        p->scale_x = v4 - v4 / 20;
        p->sub_phase++;
        v6 = p->scale_y;
        p->scale_y = v6 + (v6 * 90) / 1000;
    } else {
        s32 v4 = p->scale_x;
        s32 v6;
        p->scale_x = v4 - v4 / 200;
        v6 = p->scale_y;
        p->scale_y = v6 + v6 / 100;
    }
}

void esp_cmd_acid_glob_hit_check(void) {

    s32 pos[3];
    s32 pad[1];
    EspGlobHitActor *hit;
    s32 y;
    (void)&pad;

    pos[0] = ((EspAcidGlobSlot *)g_esp_cur_slot)->pos_x;
    pos[1] = ((EspAcidGlobSlot *)g_esp_cur_slot)->pos_y;
    pos[2] = ((EspAcidGlobSlot *)g_esp_cur_slot)->pos_z;
    hit = wpn_check_radius_hit_players(pos, ESP_ACID_GLOB_HIT_RADIUS, ESP_ACID_GLOB_HIT_DMG);
    if (hit != NULL) {
        if (hit->actor_id < ESP_PLAYER_ID_LIMIT_U) {
            if (((EspAcidGlobSlot *)g_esp_cur_slot)->sub_id_flags & 8) {
                ((EspPoisonGameState *)g_game_state)->player_poison_timer = ESP_POISON_TIMER_INIT;
                ((EspPoisonGameState *)g_game_state)->player_poison_tick = RE2_FPS;
                ((EspPoisonGameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
            }
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(ESP_RUMBLE_ACID_DUR, ESP_RUMBLE_ACID_START, ESP_RUMBLE_ACID_END, 0);
        } else if (((EspAcidGlobSlot *)g_esp_cur_slot)->sub_id_flags & 8) {
            ((EspPoisonGameState *)g_game_state)->partner_poison_flg |= 1;
        }
        k_esp_cmd_dispatch_table[((EspAcidGlobSlot *)g_esp_cur_slot)->sub_cmd_hit]();
        return;
    }
    y = aot_get_water_height_at(((EspAcidGlobSlot *)g_esp_cur_slot)->pos_x, ((EspAcidGlobSlot *)g_esp_cur_slot)->pos_z);
    if (y != 0 && y < ((EspAcidGlobSlot *)g_esp_cur_slot)->pos_y) {
        esp_spawn_deferred(ESP_FX_ACID_MIST_XL, 0, &k_gte_identity_mtx, &((EspAcidGlobSlot *)g_esp_cur_slot)->pos_x);
        k_esp_cmd_dispatch_table[((EspAcidGlobSlot *)g_esp_cur_slot)->sub_cmd_hit]();
        return;
    }
    pos[0] = ((EspAcidGlobSlot *)g_esp_cur_slot)->pos_x;
    pos[1] = ((EspAcidGlobSlot *)g_esp_cur_slot)->pos_y + 700;
    pos[2] = ((EspAcidGlobSlot *)g_esp_cur_slot)->pos_z;
    y = sca_query_floor_ceil_y(pos, 2, ESP_FLOOR_QUERY_RANGE, 0);
    if (y < pos[1]) {
        esp_spawn_deferred(ESP_FX_ACID_MIST_XL, 0, &k_gte_identity_mtx, &((EspAcidGlobSlot *)g_esp_cur_slot)->pos_x);
        k_esp_cmd_dispatch_table[((EspAcidGlobSlot *)g_esp_cur_slot)->sub_cmd_hit]();
        return;
    }
    if (g_sca_query_hit_flags != 0) {
        if (y != ((EspAcidGlobSlot *)g_esp_cur_slot)->prev_floor_y) {
            k_esp_cmd_dispatch_table[((EspAcidGlobSlot *)g_esp_cur_slot)->sub_cmd_hit]();
        } else {
            k_esp_cmd_dispatch_table[((EspAcidGlobSlot *)g_esp_cur_slot)->sub_cmd_miss]();
        }
    }
    ((EspAcidGlobSlot *)g_esp_cur_slot)->prev_floor_y = y;
}

void esp_cmd_acid_puddle_shrink(void) {

    s32 pos[3];
    s32 pad[1];
    s32 v;
    (void)&pad;

    v = aot_get_water_height_at(((EspAcidPuddleSlot *)g_esp_cur_slot)->pos_x, ((EspAcidPuddleSlot *)g_esp_cur_slot)->pos_z);
    if (v != 0 && v < ((EspAcidPuddleSlot *)g_esp_cur_slot)->pos_y) {
        ((EspAcidPuddleSlot *)g_esp_cur_slot)->acc_y = 0;
        ((EspAcidPuddleSlot *)g_esp_cur_slot)->vel_y = 0;
        ((EspAcidPuddleSlot *)g_esp_cur_slot)->pos_y = v;
    }
    pos[0] = ((EspAcidPuddleSlot *)g_esp_cur_slot)->pos_x;
    pos[1] = ((EspAcidPuddleSlot *)g_esp_cur_slot)->pos_y;
    pos[2] = ((EspAcidPuddleSlot *)g_esp_cur_slot)->pos_z;
    if (sca_query_floor_ceil_y(pos, 2, ESP_FLOOR_QUERY_RANGE, 0) < pos[1]) {
        ((EspAcidPuddleSlot *)g_esp_cur_slot)->acc_y = 0;
        ((EspAcidPuddleSlot *)g_esp_cur_slot)->vel_y = 0;
    }
    if (((EspAcidPuddleSlot *)g_esp_cur_slot)->scale_y >= ESP_PUDDLE_MIN_SCALE_Y_U) {
        EspAcidPuddleSlot *p;
        s32 v4;
        s32 v6;
        ((EspAcidPuddleSlot *)g_esp_cur_slot)->cmd_wait = 0;
        ((EspAcidPuddleSlot *)g_esp_cur_slot)->cmd_id = ESP_CMD_ID_ACID_PUDDLE;
        p = ((EspAcidPuddleSlot *)g_esp_cur_slot);
        v4 = p->scale_x;
        v6 = p->scale_y;
        p->scale_x = v4 + v4 / 10;
        p->scale_y = v6 - (v6 * 300) / 1000;
    } else {
        EspAcidPuddleSlot *p = ((EspAcidPuddleSlot *)g_esp_cur_slot);
        s32 v3a = p->base_scale;
        p->scale_x = ESP_PUDDLE_SETTLE_SCALE_X;
        p->scale_y = ESP_PUDDLE_SETTLE_SCALE_Y;
        p->base_scale = v3a + (v3a * 30) / 100;
        esp_cmd_acid_splash_settle();
    }
}

void esp_cmd_smoke_puff_lifecycle(void) {

    switch (((EspSmokePuffSlot *)g_esp_cur_slot)->sub_phase) {
    case ESP_SMOKE_PUFF_KILL:
        ((EspSmokePuffSlot *)g_esp_cur_slot)->be_flg = ((EspSmokePuffSlot *)g_esp_cur_slot)->cmd_wait = 0;
        break;
    case ESP_SMOKE_PUFF_SHRINK:
        if (((EspSmokePuffSlot *)g_esp_cur_slot)->phase_timer != 0) {
            ((EspSmokePuffSlot *)g_esp_cur_slot)->phase_timer--;
            ((EspSmokePuffSlot *)g_esp_cur_slot)->scale_x = (((EspSmokePuffSlot *)g_esp_cur_slot)->scale_x * 880) / 1000;
            ((EspSmokePuffSlot *)g_esp_cur_slot)->scale_y = (((EspSmokePuffSlot *)g_esp_cur_slot)->scale_y * 800) / 1000;
        } else {
            ((EspSmokePuffSlot *)g_esp_cur_slot)->sub_phase = ESP_SMOKE_PUFF_KILL;
        }
        break;
    case ESP_SMOKE_PUFF_GROW:
        if (((EspSmokePuffSlot *)g_esp_cur_slot)->phase_timer != 0) {
            ((EspSmokePuffSlot *)g_esp_cur_slot)->phase_timer--;
            ((EspSmokePuffSlot *)g_esp_cur_slot)->scale_x = (((EspSmokePuffSlot *)g_esp_cur_slot)->scale_x * 1010) / 1000;
            ((EspSmokePuffSlot *)g_esp_cur_slot)->scale_y = (((EspSmokePuffSlot *)g_esp_cur_slot)->scale_y * 1007) / 1000;
        } else {
            ((EspSmokePuffSlot *)g_esp_cur_slot)->sub_phase = ESP_SMOKE_PUFF_SHRINK;
            ((EspSmokePuffSlot *)g_esp_cur_slot)->phase_timer = (actor_rand_u8() & 1) + 2;
        }
        break;
    }
}

void esp_cmd_init_smoke_puff_timer(void) {

    esp_cmd_next_keyframe_rand();
    ((EspSmokePuffSlot *)g_esp_cur_slot)->sub_phase = ESP_SMOKE_PUFF_GROW;
    ((EspSmokePuffSlot *)g_esp_cur_slot)->phase_timer = (s16)((actor_rand_u8() & 3) + ESP_SMOKE_PUFF_BASE_FRAMES);
}

void esp_cmd_grow_scale_step(void) {

    ((EspAcidPuddleSlot *)g_esp_cur_slot)->base_scale += ESP_GROW_SCALE_INC;
}

void esp_cmd_gas_hit_player_check(void) {

    EspGasVec3i v;
    SVECTOR s = k_esp_gas_hit_box;
    EspGasHitActor *p;

    if (((EspGasCloudSlot *)g_esp_cur_slot)->anim_frame >= 6) {
        v.vx = ((EspGasCloudSlot *)g_esp_cur_slot)->pos_x;
        v.vy = ((EspGasCloudSlot *)g_esp_cur_slot)->pos_y;
        v.vz = ((EspGasCloudSlot *)g_esp_cur_slot)->pos_z;
        p = wpn_check_radius_hit_players(&v, 500, 5);
        if (p != NULL) {
            sndmgr_queue_sfx_3d(ESP_SFX_GAS_HIT, &v);
            esp_spawn_deferred(ESP_FX_ACID_MIST_LARGE, ((EspGasCloudSlot *)g_esp_cur_slot)->dir_y, &k_gte_identity_mtx, &((EspGasCloudSlot *)g_esp_cur_slot)->pos_x);
            if (p->actor_id < 16) {
                pad_rumble_add_small(8, 0);
                pad_rumble_add_ramp(ESP_RUMBLE_ACID_DUR, ESP_RUMBLE_ACID_START, ESP_RUMBLE_ACID_END, 0);
            }
        }
    }
}

void esp_cmd_spawn_electric_column(void) {

    EspElecVec3s pos;
    s32 pad[4];
    s32 i;
    EspElecPoolSlot *p;
    u32 idx;

    g_gameloop_muzzle_flash_flag[0] = 1;
    pos.vx = ((EspElecColumnSlot *)g_esp_cur_slot)->local_x;
    pos.vy = ((EspElecColumnSlot *)g_esp_cur_slot)->local_y;
    pos.vz = ((EspElecColumnSlot *)g_esp_cur_slot)->local_z;
    i = 19;
    do {
        i--;
        idx = esp_spawn_deferred(ESP_FX_ELEC_COLUMN_SEG, ((EspElecColumnSlot *)g_esp_cur_slot)->dir_y, &((EspElecColumnSlot *)g_esp_cur_slot)->world_mtx_origin, &pos);
        if (idx < ESP_INVALID_SLOT_U) {
            p = &((EspElecPoolSlot *)g_esp_slot_pool)[idx];
            p->rot_y = (u8)(actor_rand_u8() % 50U) * 40 - 1000;
            p->rot_z = (actor_rand_u8() & 2) ? ANGLE_90 : ANGLE_270;
        } else {
            i = 0;
        }
        pos.vy += 432;
    } while (i != 0);
    ((EspElecColumnSlot *)g_esp_cur_slot)->be_flg = ((EspElecColumnSlot *)g_esp_cur_slot)->cmd_wait = ((EspElecColumnSlot *)g_esp_cur_slot)->cmd_id = 0;
}

void esp_cmd_hide_on_wall_hit(void) {

    s32 pos[3];
    pos[0] = ((EspAcidExplodeSlot *)g_esp_cur_slot)->pos_x;
    pos[1] = ((EspAcidExplodeSlot *)g_esp_cur_slot)->pos_y;
    pos[2] = ((EspAcidExplodeSlot *)g_esp_cur_slot)->pos_z;
    sca_query_floor_ceil_y(pos, 2, ESP_WALL_QUERY_RANGE, 1);
    if (g_sca_query_hit_flags != 0) {
        ((EspAcidExplodeSlot *)g_esp_cur_slot)->be_flg &= ESP_BE_FLG_HIDE_MASK;
    }
}

void esp_cmd_stop_vertical_motion(void) {

    EspVertStopSlot *p = ((EspVertStopSlot *)g_esp_cur_slot);
    p->acc_y = 0;
    p->sub_cmd_hit = 0;
    p->vel_y = 0;
    p->pos_y = p->floor_y_cap;
    ((EspVertStopSlot *)g_esp_cur_slot)->cmd_id = 0;
    ((EspVertStopSlot *)g_esp_cur_slot)->phase_step &= ESP_PHASE_STEP_CLEAR_BIT0;
}

void esp_cmd_periodic_drip_cycle(void) {

    if (((EspDripCycleSlot *)g_esp_cur_slot)->sub_cmd_miss != 0) {
        ((EspDripCycleSlot *)g_esp_cur_slot)->sub_cmd_miss--;
        if (((EspDripCycleSlot *)g_esp_cur_slot)->sub_cmd_miss == 0) {
            ((EspDripCycleSlot *)g_esp_cur_slot)->be_flg |= ESP_BE_FLG_DRIP_VISIBLE;
            ((EspDripCycleSlot *)g_esp_cur_slot)->scale_x = ((EspDripCycleSlot *)g_esp_cur_slot)->scale_y = ((EspDripCycleSlot *)g_esp_cur_slot)->base_scale - (u8)(actor_rand_u8() % 10U) * 10;
        }
    } else if (((EspDripCycleSlot *)g_esp_cur_slot)->anim_frame == ((EspDripCycleSlot *)g_esp_cur_slot)->sub_cmd_hit) {
        ((EspDripCycleSlot *)g_esp_cur_slot)->anim_frame = ((EspDripCycleSlot *)g_esp_cur_slot)->mode_flag;
        ((EspDripCycleSlot *)g_esp_cur_slot)->frame_wait = ((EspKeyframeEntry *)((u32)((EspDripCycleSlot *)g_esp_cur_slot)->keyframe_tbl + (u32)(((EspDripCycleSlot *)g_esp_cur_slot)->anim_frame << 3)))->duration;
        ((EspDripCycleSlot *)g_esp_cur_slot)->be_flg &= ~ESP_BE_FLG_DRIP_VISIBLE;
        ((EspDripCycleSlot *)g_esp_cur_slot)->sub_cmd_miss = (actor_rand_u8() % 50U) + 50;
    }
}

void esp_cmd_check_player_y_stretch(void) {

    s32 pad[1];
    s32 v;

    if (((EspPlayerHeightGameState *)g_game_state)->player_pos_y + ((EspPlayerHeightGameState *)g_game_state)->player_height_ofs - 1000 < ((EspPlayerYStretchSlot *)g_esp_cur_slot)->pos_y) {
        k_esp_cmd_dispatch_table[((EspPlayerYStretchSlot *)g_esp_cur_slot)->sub_cmd_hit]();
        return;
    }
    if (((EspPlayerYStretchSlot *)g_esp_cur_slot)->sub_phase < 20) {
        ((EspPlayerYStretchSlot *)g_esp_cur_slot)->scale_x += (((EspPlayerYStretchSlot *)g_esp_cur_slot)->scale_x * 38) / 1000;
        ((EspPlayerYStretchSlot *)g_esp_cur_slot)->sub_phase++;
    } else {
        u16 t = ((EspPlayerYStretchSlot *)g_esp_cur_slot)->scale_x;
        if (((u32)t << 1) & 1U) {
            ((EspPlayerYStretchSlot *)g_esp_cur_slot)->scale_x = t;
            k_esp_cmd_dispatch_table[0]();
        }
    }
    v = ((EspPlayerYStretchSlot *)g_esp_cur_slot)->scale_y;
    ((EspPlayerYStretchSlot *)g_esp_cur_slot)->scale_y = v + v / 200;
}

void esp_cmd_surface_splash_spawn(void) {

    s32 y = aot_get_water_height_at(((EspSurfaceSplashSlot *)g_esp_cur_slot)->pos_x, ((EspSurfaceSplashSlot *)g_esp_cur_slot)->pos_z);
    s32 idx;

    if (((EspSurfaceSplashSlot *)g_esp_cur_slot)->pos_y < y) {
        EspSurfaceSplashSlot *p = ((EspSurfaceSplashSlot *)g_esp_cur_slot);
        p->cmd_id = 0;
        p->cmd_wait = 0;
        p->be_flg = 0;
        idx = esp_spawn_deferred(((((EspSurfaceSplashSlot *)g_esp_cur_slot)->base_scale * ESP_SURFACE_SPLASH_SCALE_PCT) / 100) | ESP_FX_SURFACE_SPLASH_BASE, ((EspSurfaceSplashSlot *)g_esp_cur_slot)->dir_y, &k_gte_identity_mtx, &((EspSurfaceSplashSlot *)g_esp_cur_slot)->pos_x);
        if (idx < INVALID_IDX_U8) {
            ((EspSurfaceSplashPoolSlot *)g_esp_slot_pool)[idx].sub_cmd_hit = 3;
        }
    }
}

#define SET_ANIM(id) \
    ((EspWaterDropSlot *)g_esp_cur_slot)->anim_frame = (id); \
    _t70 = (EspWaterKeyframe *)((EspWaterDropSlot *)g_esp_cur_slot)->keyframe_tbl; \
    _t70 += ((EspWaterDropSlot *)g_esp_cur_slot)->anim_frame; \
    ((EspWaterDropSlot *)g_esp_cur_slot)->frame_wait = _t70->duration;
static __inline__ s16 sub_s16(u16 a, s32 b) {
    return a - b;
}

static __inline__ s16 add_s16(u16 a, s32 b) {
    return a + b;
}

void esp_cmd_water_drop_actor_hit(void) {

    EspWaterVec3i vec;
    s32 y;
    EspWaterKeyframe *_t70;

    if (((EspWaterDropSlot *)g_esp_cur_slot)->anim_frame == 10) {
        SET_ANIM(6);
    }
    if (col_point_vs_actors(&((EspWaterDropSlot *)g_esp_cur_slot)->pos_x, 150, 1 << (s16)(((EspWaterDropSlot *)g_esp_cur_slot)->pos_y / -1800)) != 0) {
        if (y == 2) {
            pad_rumble_add_ramp(4, 120, 20, 0);
        }
        SET_ANIM(11);
        {
            EspWaterDropSlot *p = ((EspWaterDropSlot *)g_esp_cur_slot);
            p->cmd_id = 0;
            p->cmd_wait = 0;
            p->scale_y = FX_ONE;
        }
        ((EspWaterDropSlot *)g_esp_cur_slot)->vel_y = 0;
        ((EspWaterDropSlot *)g_esp_cur_slot)->acc_y = 0;
        {
            u32 a = (((EspWaterDropSlot *)g_esp_cur_slot)->base_scale + ((actor_rand_u8() & 7) << 7)) | ESP_FX_WATER_SPLASH_BASE;
            u32 r = actor_rand_u8();
            esp_spawn_deferred(a, sub_s16(((EspWaterDropSlot *)g_esp_cur_slot)->dir_y, (u8)((u8)r % 10) * 12 - 624), &k_gte_identity_mtx, &((EspWaterDropSlot *)g_esp_cur_slot)->pos_x);
        }
        {
            u32 a = (((EspWaterDropSlot *)g_esp_cur_slot)->base_scale + ((actor_rand_u8() & 7) << 7)) | ESP_FX_WATER_SPLASH_BASE;
            u32 r = actor_rand_u8();
            esp_spawn_deferred(a, add_s16(((EspWaterDropSlot *)g_esp_cur_slot)->dir_y, (u8)((u8)r % 10) * 12 + 3472), &k_gte_identity_mtx, &((EspWaterDropSlot *)g_esp_cur_slot)->pos_x);
        }
    } else {
        ((EspWaterDropSlot *)g_esp_cur_slot)->scale_y += 120;
        y = aot_get_water_height_at(((EspWaterDropSlot *)g_esp_cur_slot)->pos_x, ((EspWaterDropSlot *)g_esp_cur_slot)->pos_z);
        if (y != 0 && y < ((EspWaterDropSlot *)g_esp_cur_slot)->pos_y) {
            SET_ANIM(11);
            {
                EspWaterDropSlot *p = ((EspWaterDropSlot *)g_esp_cur_slot);
                p->cmd_id = 0;
                p->cmd_wait = 0;
                p->scale_y = FX_ONE;
            }
            ((EspWaterDropSlot *)g_esp_cur_slot)->vel_y = 0;
            ((EspWaterDropSlot *)g_esp_cur_slot)->acc_y = 0;
        }
        vec.vx = ((EspWaterDropSlot *)g_esp_cur_slot)->pos_x;
        vec.vy = ((EspWaterDropSlot *)g_esp_cur_slot)->pos_y;
        vec.vz = ((EspWaterDropSlot *)g_esp_cur_slot)->pos_z;
        y = sca_query_floor_ceil_y(&vec, 2, ESP_FLOOR_QUERY_RANGE, 1);
        if (y < ((EspWaterDropSlot *)g_esp_cur_slot)->pos_y) {
            SET_ANIM(8);
            {
                EspWaterDropSlot *p = ((EspWaterDropSlot *)g_esp_cur_slot);
                p->cmd_id = 0;
                p->cmd_wait = 0;
            }
            ((EspWaterDropSlot *)g_esp_cur_slot)->vel_y = 0;
            ((EspWaterDropSlot *)g_esp_cur_slot)->acc_y = 0;
            ((EspWaterDropSlot *)g_esp_cur_slot)->pos_y = y;
        }
    }
}

static inline u32 bit_or(u32 a, u32 b) { return a | b; }

void esp_cmd_continuous_blood_spray(void) {

    u8 s4 = ((EspBloodSpraySlot *)g_esp_cur_slot)->sub_id_flags & ESP_SUB_ID_GROUP_MASK;
    EspBloodSpraySlot *p;
    u32 id;

    switch (((EspBloodSpraySlot *)g_esp_cur_slot)->sub_cmd_hit) {
    case ESP_BLOOD_SPRAY_INIT:
        ((EspBloodSpraySlot *)g_esp_cur_slot)->be_flg = ESP_BE_FLG_BLOOD_SPRAY;
        ((EspBloodSpraySlot *)g_esp_cur_slot)->sub_cmd_hit = ESP_BLOOD_SPRAY_EMIT;
        ((EspBloodSpraySlot *)g_esp_cur_slot)->sub_cmd_miss = ESP_BLOOD_SPRAY_DURATION;
    case ESP_BLOOD_SPRAY_EMIT:
        p = ((EspBloodSpraySlot *)g_esp_cur_slot);
        if (p->sub_cmd_miss != 0) {
            esp_spawn_deferred(bit_or((((u8)(actor_rand_u8() % 3U)) + s4) << 16, ((EspBloodSpraySlot *)g_esp_cur_slot)->base_scale | ESP_FX_BLOOD_SPRAY_BASE), (s16)(((EspBloodSpraySlot *)g_esp_cur_slot)->dir_y + ((u8)(actor_rand_u8() % 30U)) * ESP_RAND_YAW_STEP), F5_PTR(void, ((EspBloodSpraySlot *)g_esp_cur_slot)->parent_mtx), &((EspBloodSpraySlot *)g_esp_cur_slot)->local_x);
            esp_spawn_deferred(bit_or((((u8)(actor_rand_u8() % 3U)) + s4) << 16, ((EspBloodSpraySlot *)g_esp_cur_slot)->base_scale | ESP_FX_BLOOD_SPRAY_BASE), (s16)(((EspBloodSpraySlot *)g_esp_cur_slot)->dir_y + ((u8)(actor_rand_u8() % 30U)) * ESP_RAND_YAW_STEP), F5_PTR(void, ((EspBloodSpraySlot *)g_esp_cur_slot)->parent_mtx), &((EspBloodSpraySlot *)g_esp_cur_slot)->local_x);
            esp_spawn_deferred(bit_or((((u8)(actor_rand_u8() % 3U)) + s4) << 16, ((EspBloodSpraySlot *)g_esp_cur_slot)->base_scale | ESP_FX_BLOOD_SPRAY_BASE), (s16)(((EspBloodSpraySlot *)g_esp_cur_slot)->dir_y + ((u8)(actor_rand_u8() % 30U)) * ESP_RAND_YAW_STEP), F5_PTR(void, ((EspBloodSpraySlot *)g_esp_cur_slot)->parent_mtx), &((EspBloodSpraySlot *)g_esp_cur_slot)->local_x);
            if (((EspBloodSpraySlot *)g_esp_cur_slot)->sub_cmd_miss < ESP_BLOOD_SPRAY_SHRINK_THRESH) {
                ((EspBloodSpraySlot *)g_esp_cur_slot)->base_scale = (((EspBloodSpraySlot *)g_esp_cur_slot)->base_scale * 955) / 1000;
            }
            ((EspBloodSpraySlot *)g_esp_cur_slot)->sub_cmd_miss--;
        } else {
            p->cmd_id = 0;
            p->cmd_wait = 0;
            p->be_flg = 0;
        }
        break;
    }
}

void esp_cmd_flamethrower_jet_hit(void) {

    VECTOR pos;
    EspFlamethrowerHitbox buf = k_esp_flamethrower_hitbox;
    s32 hit;
    s32 y;

    g_gameloop_muzzle_flash_flag[0] = 1;
    ((EspFlameJetSlot *)g_esp_cur_slot)->sub_cmd_hit--;
    if (((EspFlameJetSlot *)g_esp_cur_slot)->sub_cmd_hit == 0) {
        ((EspFlameJetSlot *)g_esp_cur_slot)->acc_y = -10;
    }
    if (((EspFlameJetSlot *)g_esp_cur_slot)->sub_cmd_miss != 0) {
        if (((EspFlameJetSlot *)g_esp_cur_slot)->sub_cmd_hit == 3) {
            esp_spawn_deferred(ESP_FX_ACID_SMOKE_LARGE, 0, &k_gte_identity_mtx, &((EspFlameJetSlot *)g_esp_cur_slot)->pos_x);
            if (hit == 2) {
                esp_spawn_deferred(((((u8)actor_rand_u8() % 5U) & BYTE_MASK) * 100 + ESP_FLAME_SPARK_SCALE_BASE) | ESP_FX_FLAME_SPARK_BASE, 0, &k_gte_identity_mtx, &((EspFlameJetSlot *)g_esp_cur_slot)->pos_x);
            }
        }
        return;
    }
    pos.x = ((EspFlameJetSlot *)g_esp_cur_slot)->pos_x;
    pos.y = ((EspFlameJetSlot *)g_esp_cur_slot)->pos_y;
    pos.z = ((EspFlameJetSlot *)g_esp_cur_slot)->pos_z;
    hit = 0;
    y = aot_get_water_height_at(((EspFlameJetSlot *)g_esp_cur_slot)->pos_x, ((EspFlameJetSlot *)g_esp_cur_slot)->pos_x);
    if (y != 0 && y < ((EspFlameJetSlot *)g_esp_cur_slot)->pos_y) {
        ((EspFlameJetSlot *)g_esp_cur_slot)->base_scale = (((EspFlameJetSlot *)g_esp_cur_slot)->base_scale * 65) / 100;
        esp_spawn_deferred(ESP_FX_ACID_MIST_LARGE, hit, &k_gte_identity_mtx, &((EspFlameJetSlot *)g_esp_cur_slot)->pos_x);
        hit = 3;
    }
    if (wpn_check_box_hit_enemies(&pos, ((EspFlameJetSlot *)g_esp_cur_slot)->dir_y, &buf, ESP_HIT_MASK_FLAMETHROWER) != NULL) {
        ((EspFlameHitGameState *)g_game_state)->flame_hit_x = ((EspFlameJetSlot *)g_esp_cur_slot)->pos_x;
        ((EspFlameHitGameState *)g_game_state)->flame_hit_y = ((EspFlameJetSlot *)g_esp_cur_slot)->pos_y;
        ((EspFlameHitGameState *)g_game_state)->flame_hit_z = ((EspFlameJetSlot *)g_esp_cur_slot)->pos_z;
        hit = 2;
    }
    if (sca_query_floor_ceil_y(&pos, 2, ESP_FLOOR_QUERY_RANGE, 0) < pos.y) {
        hit = 1;
    }
    if (g_sca_query_hit_flags != 0) {
        ((EspFlameJetSlot *)g_esp_cur_slot)->base_scale = (((EspFlameJetSlot *)g_esp_cur_slot)->base_scale * 70) / 100;
        hit = 1;
    }
    if (hit != 0) {
        ((EspFlameJetSlot *)g_esp_cur_slot)->acc_x = ((EspFlameJetSlot *)g_esp_cur_slot)->vel_x = 0;
        ((EspFlameJetSlot *)g_esp_cur_slot)->acc_y = 0;
        ((EspFlameJetSlot *)g_esp_cur_slot)->anim_frame = 12;
        ((EspFlameJetSlot *)g_esp_cur_slot)->frame_wait = ((EspFlameKeyframe *)((u32)((EspFlameJetSlot *)g_esp_cur_slot)->keyframe_tbl + (u32)(((EspFlameJetSlot *)g_esp_cur_slot)->anim_frame << 3)))->duration;
        ((EspFlameJetSlot *)g_esp_cur_slot)->vel_y = 20;
        ((EspFlameJetSlot *)g_esp_cur_slot)->sub_cmd_hit = 6;
        ((EspFlameJetSlot *)g_esp_cur_slot)->sub_cmd_miss = 1;
    }
}

void esp_cmd_water_stream_prewarm(void) {

    s32 pos[3];
    EspWaterStreamSlot *saved;
    s32 i;
    s32 j;
    u32 idx;
    s32 h1;
    s32 h2;

    esp_cmd_next_keyframe();
    saved = ((EspWaterStreamSlot *)g_esp_cur_slot);
    i = 1;
    do {
        i++;
        if (!(i & 3)) {
            idx = esp_spawn_deferred(saved->base_scale | ESP_FX_WATER_STREAM_BASE, saved->dir_y, &k_gte_identity_mtx, saved->local_x) & BYTE_MASK;
            if (idx < INVALID_IDX_U8) {
                g_esp_cur_slot = (u8 *)(&((EspWaterStreamSlot *)g_esp_slot_pool)[idx]);
                j = i;
                do {
                    esp_step_active_slot(1);
                    ((EspWaterStreamSlot *)g_esp_cur_slot)->phase_step = 0;
                    j--;
                } while (j != 0);
                ((EspWaterStreamSlot *)g_esp_cur_slot)->be_flg = ESP_BE_FLG_WATER_STREAM_SEG;
                ((EspWaterStreamSlot *)g_esp_cur_slot)->phase_step = 6;
                ((EspWaterStreamSlot *)g_esp_cur_slot)->cmd_wait = 0;
                ((EspWaterStreamSlot *)g_esp_cur_slot)->cmd_id = ESP_CMD_ID_WATER_STREAM_SEG;
                pos[0] = ((EspWaterStreamSlot *)g_esp_cur_slot)->pos_x;
                pos[1] = ((EspWaterStreamSlot *)g_esp_cur_slot)->pos_y;
                pos[2] = ((EspWaterStreamSlot *)g_esp_cur_slot)->pos_z;
                h1 = aot_get_water_height_at(((EspWaterStreamSlot *)g_esp_cur_slot)->pos_x, ((EspWaterStreamSlot *)g_esp_cur_slot)->pos_z);
                h2 = sca_query_floor_ceil_y(pos, 2, ESP_FLOOR_QUERY_RANGE, 1);
                if (h1 != 0) {
                    if (h1 < ((EspWaterStreamSlot *)g_esp_cur_slot)->pos_y) {
                        EspWaterStreamSlot *p;
                        ((EspWaterStreamSlot *)g_esp_cur_slot)->anim_frame = 10;
                        p = ((EspWaterStreamSlot *)g_esp_cur_slot);
                        p->cmd_id = 0;
                        p->cmd_wait = 0;
                        p->scale_y = FX_ONE;
                        ((EspWaterStreamSlot *)g_esp_cur_slot)->vel_y = 0;
                        ((EspWaterStreamSlot *)g_esp_cur_slot)->acc_y = 0;
                        i = 0;
                    }
                } else {
                    if (h2 < ((EspWaterStreamSlot *)g_esp_cur_slot)->pos_y) {
                        EspWaterStreamSlot *p;
                        ((EspWaterStreamSlot *)g_esp_cur_slot)->anim_frame = 10;
                        p = ((EspWaterStreamSlot *)g_esp_cur_slot);
                        p->cmd_id = 0;
                        p->cmd_wait = 0;
                        p->scale_y = FX_ONE;
                        ((EspWaterStreamSlot *)g_esp_cur_slot)->vel_y = 0;
                        ((EspWaterStreamSlot *)g_esp_cur_slot)->acc_y = 0;
                        i = 0;
                    }
                }
            } else {
                i = 0;
            }
        }
    } while (i != 0);
    g_esp_cur_slot = (u8 *)(saved);
    saved->cmd_wait = ESP_WATER_STREAM_WAIT_INIT;
    saved->be_flg = S16_SIGN_BIT;
    ((EspWaterStreamSlot *)g_esp_cur_slot)->cmd_id = 0;
}

void esp_cmd_jitter_scale_and_rot(void) {

    esp_cmd_next_keyframe();
    ((EspJitterSlot *)g_esp_cur_slot)->scale_x += (u8)(actor_rand_u8() % 5) << 9;
    ((EspJitterSlot *)g_esp_cur_slot)->anim_frame += actor_rand_u8() & 1;
    ((EspJitterSlot *)g_esp_cur_slot)->frame_wait = ((EspKeyframeEntry *)((u32)((EspJitterSlot *)g_esp_cur_slot)->keyframe_tbl + (u32)(((EspJitterSlot *)g_esp_cur_slot)->anim_frame << 3)))->duration;
    ((EspJitterSlot *)g_esp_cur_slot)->rot_x = ((EspJitterSlot *)g_esp_cur_slot)->phase_step + (u8)(actor_rand_u8() % 5) * 3;
    ((EspJitterSlot *)g_esp_cur_slot)->rot_y = ((EspJitterSlot *)g_esp_cur_slot)->prev_floor_y + (u8)(actor_rand_u8() % 5) * 3;
    ((EspJitterSlot *)g_esp_cur_slot)->sub_cmd_hit = 4;
}

void esp_cmd_slow_down_at_frame(void) {

    if (((EspSlowDownSlot *)g_esp_cur_slot)->anim_frame == ((EspSlowDownSlot *)g_esp_cur_slot)->sub_cmd_hit) {
        EspSlowDownSlot *p;
        ((EspSlowDownSlot *)g_esp_cur_slot)->acc_y = -1;
        ((EspSlowDownSlot *)g_esp_cur_slot)->acc_x = -3;
        p = ((EspSlowDownSlot *)g_esp_cur_slot);
        p->cmd_wait = 0;
        p->vel_x /= 2;
    }
}

void esp_cmd_radial_splash_burst_10(void) {

    s32 i = 10;
    u32 flags;
    EspRadialBurstSlot *p;

    flags = (((EspRadialBurstSlot *)g_esp_cur_slot)->sub_id_flags & ESP_SUB_ID_GROUP_MASK) << 16;
    do {
        u8 r;
        EspRadialBurstSlot *q;
        u32 a0;
        i--;
        p = ((EspRadialBurstSlot *)g_esp_cur_slot);
        do {
        } while (0);
        r = (actor_rand_u8() & BYTE_MASK) % 30U;
        q = ((EspRadialBurstSlot *)g_esp_cur_slot);
        a0 = q->base_scale | ESP_FX_WATER_SPLASH_BASE;
        esp_spawn_deferred(
            flags | a0,
            (s16)(q->dir_y + (s16)(r * ESP_RAND_YAW_STEP)),
            F5_PTR(void, q->parent_mtx),
            &q->local_x
        );
    } while (i != 0);
    p = ((EspRadialBurstSlot *)g_esp_cur_slot);
    p->cmd_id = 0;
    p->cmd_wait = 0;
    p->be_flg = 0;
}

void esp_cmd_room_flag_steam_jet(void) {

    u32 id;
    EspSteamJetSlot *e;

    if (bitflag_test(&g_common_flags, ESP_COMMON_FLAG_STEAM_SHUTOFF) != 0) {
        if (++((EspSteamJetSlot *)g_esp_cur_slot)->prev_floor_y >= ESP_STEAM_SHUTOFF_FRAMES) {
            EspSteamJetSlot *p = ((EspSteamJetSlot *)g_esp_cur_slot);
            p->cmd_id = 0;
            p->cmd_wait = 0;
            p->be_flg = 0;
        } else if ((u16)(((EspSteamJetSlot *)g_esp_cur_slot)->phase_step % 5) == 0) {
            ((EspSteamJetSlot *)g_esp_cur_slot)->scale_x = (((EspSteamJetSlot *)g_esp_cur_slot)->scale_x * 80) / 100;
            id = esp_spawn_deferred((((EspSteamJetSlot *)g_esp_cur_slot)->esp_id << 24) | ESP_STEAM_SUB_ID_SHIFTED | ((EspSteamJetSlot *)g_esp_cur_slot)->base_scale, ((EspSteamJetSlot *)g_esp_cur_slot)->dir_y, F5_PTR(void, ((EspSteamJetSlot *)g_esp_cur_slot)->parent_mtx), &((EspSteamJetSlot *)g_esp_cur_slot)->local_x);
            if (id < INVALID_IDX_U8) {
                e = (EspSteamJetSlot *)((u32)(id * sizeof(EspSteamJetSlot)) + (u32)g_esp_slot_pool);
                e->be_flg = ESP_BE_FLG_STEAM_JET;
                e->scale_x = ((EspSteamJetSlot *)g_esp_cur_slot)->scale_x;
            }
        }
    } else {
        ((EspSteamJetSlot *)g_esp_cur_slot)->be_flg = S16_SIGN_BIT;
        if ((u16)(((EspSteamJetSlot *)g_esp_cur_slot)->phase_step % 5) == 0) {
            u32 id2 = esp_spawn_deferred((((EspSteamJetSlot *)g_esp_cur_slot)->esp_id << 24) | ESP_STEAM_SUB_ID_SHIFTED | ((EspSteamJetSlot *)g_esp_cur_slot)->base_scale, ((EspSteamJetSlot *)g_esp_cur_slot)->dir_y, F5_PTR(void, ((EspSteamJetSlot *)g_esp_cur_slot)->parent_mtx), &((EspSteamJetSlot *)g_esp_cur_slot)->local_x);
            if (id2 < INVALID_IDX_U8) {
                e = (EspSteamJetSlot *)((u32)(id2 * sizeof(EspSteamJetSlot)) + (u32)g_esp_slot_pool);
                e->be_flg = ESP_BE_FLG_STEAM_JET;
            }
        }
    }
    ((EspSteamJetSlot *)g_esp_cur_slot)->phase_step++;
}

void esp_cmd_poison_aura_hit_check(void) {

    s32 pos[3];
    u8 *p;

    pos[0] = ((EspPoisonAuraSlot *)g_esp_cur_slot)->pos[0];
    pos[1] = ((EspPoisonAuraSlot *)g_esp_cur_slot)->pos[1];
    pos[2] = ((EspPoisonAuraSlot *)g_esp_cur_slot)->pos[2];
    p = wpn_check_radius_hit_players(pos, ESP_POISON_AURA_HIT_RADIUS, 5);
    if (p != NULL) {
        if (p[8] < ESP_PLAYER_ID_LIMIT_U) {
            ((EspAuraGameState *)g_game_state)->player_poison_timer = ESP_POISON_TIMER_INIT;
            ((EspAuraGameState *)g_game_state)->player_poison_tick = RE2_FPS;
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(ESP_RUMBLE_ACID_DUR, ESP_RUMBLE_ACID_START, ESP_RUMBLE_ACID_END, 0);
        } else {
            ((EspAuraGameState *)g_game_state)->partner_poison_flg |= 1;
        }
        esp_spawn_deferred(ESP_FX_ACID_MIST_LARGE, ((EspPoisonAuraSlot *)g_esp_cur_slot)->dir_y, &k_gte_identity_mtx, ((EspPoisonAuraSlot *)g_esp_cur_slot)->pos);
    }
}

void esp_cmd_tiered_splash_burst_6(void) {

    s16 pos[4];
    u32 base_hi;
    s32 off;

    base_hi = ((EspTieredBurstSlot *)g_esp_cur_slot)->sub_id_flags & ESP_SUB_ID_GROUP_MASK;
    pos[0] = ((EspTieredBurstSlot *)g_esp_cur_slot)->local_x;
    pos[1] = ((EspTieredBurstSlot *)g_esp_cur_slot)->local_y;
    pos[2] = ((EspTieredBurstSlot *)g_esp_cur_slot)->local_z;

    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p;
        s32 q;
        base_hi <<= 16;
        p = (((s32)(((EspTieredBurstSlot *)g_esp_cur_slot)->base_scale * 60) / 100) + r) | ESP_FX_WATER_SPLASH_BASE;
        q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) - ESP_SPLASH_SPREAD_ANG_LO;
        esp_spawn_deferred(q, (s16)(((EspTieredBurstSlot *)g_esp_cur_slot)->dir_y - off), ((EspTieredBurstSlot *)g_esp_cur_slot)->parent_mtx, pos);
    }
    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (((s32)(((EspTieredBurstSlot *)g_esp_cur_slot)->base_scale * 60) / 100) + r) | ESP_FX_WATER_SPLASH_BASE;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) + ESP_SPLASH_SPREAD_ANG_HI;
        esp_spawn_deferred(q, (s16)(((EspTieredBurstSlot *)g_esp_cur_slot)->dir_y + off), ((EspTieredBurstSlot *)g_esp_cur_slot)->parent_mtx, pos);
    }

    {
        s32 tmp = ((EspTieredBurstSlot *)g_esp_cur_slot)->base_scale;
        pos[1] += tmp / 15;
    }

    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (((s32)(((EspTieredBurstSlot *)g_esp_cur_slot)->base_scale * 80) / 100) + r) | ESP_FX_WATER_SPLASH_BASE;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) - ESP_SPLASH_SPREAD_ANG_LO;
        esp_spawn_deferred(q, (s16)(((EspTieredBurstSlot *)g_esp_cur_slot)->dir_y - off), ((EspTieredBurstSlot *)g_esp_cur_slot)->parent_mtx, pos);
    }
    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (((s32)(((EspTieredBurstSlot *)g_esp_cur_slot)->base_scale * 80) / 100) + r) | ESP_FX_WATER_SPLASH_BASE;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) + ESP_SPLASH_SPREAD_ANG_HI;
        esp_spawn_deferred(q, (s16)(((EspTieredBurstSlot *)g_esp_cur_slot)->dir_y + off), ((EspTieredBurstSlot *)g_esp_cur_slot)->parent_mtx, pos);
    }

    {
        s32 tmp = ((EspTieredBurstSlot *)g_esp_cur_slot)->base_scale;
        pos[1] += tmp / 15;
    }

    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (((EspTieredBurstSlot *)g_esp_cur_slot)->base_scale + r) | ESP_FX_WATER_SPLASH_BASE;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) - ESP_SPLASH_SPREAD_ANG_LO;
        esp_spawn_deferred(q, (s16)(((EspTieredBurstSlot *)g_esp_cur_slot)->dir_y - off), ((EspTieredBurstSlot *)g_esp_cur_slot)->parent_mtx, pos);
    }
    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (((EspTieredBurstSlot *)g_esp_cur_slot)->base_scale + r) | ESP_FX_WATER_SPLASH_BASE;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) + ESP_SPLASH_SPREAD_ANG_HI;
        esp_spawn_deferred(q, (s16)(((EspTieredBurstSlot *)g_esp_cur_slot)->dir_y + off), ((EspTieredBurstSlot *)g_esp_cur_slot)->parent_mtx, pos);
    }

    {
        EspTieredBurstSlot *obj = ((EspTieredBurstSlot *)g_esp_cur_slot);
        obj->cmd_id = 0;
        obj->cmd_wait = 0;
        obj->be_flg = 0;
    }
}

void esp_cmd_rand_keyframe_scale_vel(void) {

    esp_cmd_next_keyframe_rand();
    ((EspScaleVelSlot *)g_esp_cur_slot)->acc_x = (((EspScaleVelSlot *)g_esp_cur_slot)->acc_x * ((EspScaleVelSlot *)g_esp_cur_slot)->base_scale) / 3000;
    ((EspScaleVelSlot *)g_esp_cur_slot)->acc_y = (((EspScaleVelSlot *)g_esp_cur_slot)->acc_y * ((EspScaleVelSlot *)g_esp_cur_slot)->base_scale) / 3000;
    ((EspScaleVelSlot *)g_esp_cur_slot)->acc_z = (((EspScaleVelSlot *)g_esp_cur_slot)->acc_z * ((EspScaleVelSlot *)g_esp_cur_slot)->base_scale) / 3000;
    ((EspScaleVelSlot *)g_esp_cur_slot)->vel_x = (((EspScaleVelSlot *)g_esp_cur_slot)->vel_x * ((EspScaleVelSlot *)g_esp_cur_slot)->base_scale) / 3000;
    ((EspScaleVelSlot *)g_esp_cur_slot)->vel_y = (((EspScaleVelSlot *)g_esp_cur_slot)->vel_y * ((EspScaleVelSlot *)g_esp_cur_slot)->base_scale) / 3000;
    ((EspScaleVelSlot *)g_esp_cur_slot)->vel_z = (((EspScaleVelSlot *)g_esp_cur_slot)->vel_z * ((EspScaleVelSlot *)g_esp_cur_slot)->base_scale) / 3000;
}

void esp_cmd_moth_dust_hit_check(void) {

    EspDustVec3i vec;
    EspDustVec3s sv;
    EspDustHitActor *hit;

    if (((EspMothDustHitSlot *)g_esp_cur_slot)->sub_phase == 3) {
        ((EspMothDustHitSlot *)g_esp_cur_slot)->scale_x = (((EspMothDustHitSlot *)g_esp_cur_slot)->scale_x * 93) / 100;
        ((EspMothDustHitSlot *)g_esp_cur_slot)->scale_y = (((EspMothDustHitSlot *)g_esp_cur_slot)->scale_y * 98) / 100;
        return;
    }
    ((EspMothDustHitSlot *)g_esp_cur_slot)->scale_x = (((EspMothDustHitSlot *)g_esp_cur_slot)->scale_x * 103) / 100;
    vec.vx = ((EspMothDustHitSlot *)g_esp_cur_slot)->hit_x;
    vec.vy = ((EspMothDustHitSlot *)g_esp_cur_slot)->hit_y;
    vec.vz = ((EspMothDustHitSlot *)g_esp_cur_slot)->hit_z;
    hit = wpn_check_radius_hit_players(&vec, 600, 5);
    if (hit != NULL) {
        if (((EspMothDustHitSlot *)g_esp_cur_slot)->sub_phase == 0) {
            ((EspMothDustHitSlot *)g_esp_cur_slot)->sub_phase |= S8_SIGN_BIT;
            vec.vx = ((EspMothDustHitSlot *)g_esp_cur_slot)->pos_x;
            vec.vy = ((EspMothDustHitSlot *)g_esp_cur_slot)->pos_y;
            vec.vz = ((EspMothDustHitSlot *)g_esp_cur_slot)->pos_z;
            sndmgr_queue_sfx_3d(ESP_SFX_GAS_HIT, &vec);
            sv.vx = (s16)vec.vx - hit->pos_x_lo;
            sv.vy = (s16)vec.vy - hit->pos_y_lo;
            sv.vz = (s16)vec.vz - hit->pos_z_lo;
            esp_spawn_deferred(ESP_FX_MOTH_DUST_HIT, 0, hit->rot_mtx_raw, &sv);
        }
        {
            EspMothDustHitSlot *p = ((EspMothDustHitSlot *)g_esp_cur_slot);
            p->cmd_id = 0;
            p->cmd_wait = 0;
            p->be_flg = 0;
        }
        if (hit->actor_id < 16) {
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(ESP_RUMBLE_ACID_DUR, ESP_RUMBLE_ACID_START, ESP_RUMBLE_ACID_END, 0);
        }
    }
}

void esp_cmd_moth_dust_settle(void) {

    EspDustSettleVec3i v1;
    EspDustSettleVec3i v2;

    ((EspMothDustSettleSlot *)g_esp_cur_slot)->scale_x = FX_ONE;
    ((EspMothDustSettleSlot *)g_esp_cur_slot)->scale_y = FX_ONE;
    ((EspMothDustSettleSlot *)g_esp_cur_slot)->anim_frame = 10;
    ((EspMothDustSettleSlot *)g_esp_cur_slot)->frame_wait = ((EspKeyframeEntry *)((u32)((EspMothDustSettleSlot *)g_esp_cur_slot)->keyframe_tbl + (u32)(((EspMothDustSettleSlot *)g_esp_cur_slot)->anim_frame << 3)))->duration;
    ((EspMothDustSettleSlot *)g_esp_cur_slot)->vel_x = ((EspMothDustSettleSlot *)g_esp_cur_slot)->acc_x = 0;
    ((EspMothDustSettleSlot *)g_esp_cur_slot)->vel_y = ((EspMothDustSettleSlot *)g_esp_cur_slot)->acc_y = 0;
    ((EspMothDustSettleSlot *)g_esp_cur_slot)->cmd_id = 0;
    switch (((EspMothDustSettleSlot *)g_esp_cur_slot)->sub_phase & BIT_MASK_7) {
    case ESP_MOTH_DUST_CENTER:
        ((EspMothDustSettleSlot *)g_esp_cur_slot)->sub_phase = 3;
        ((EspMothDustSettleSlot *)g_esp_cur_slot)->rot_z = 0;
        if (!(((EspMothDustSettleSlot *)g_esp_cur_slot)->sub_phase & S8_SIGN_BIT)) {
            v1.vx = ((EspMothDustSettleSlot *)g_esp_cur_slot)->pos_x;
            v1.vy = ((EspMothDustSettleSlot *)g_esp_cur_slot)->pos_y;
            v1.vz = ((EspMothDustSettleSlot *)g_esp_cur_slot)->pos_z;
            v2.vx = ((EspMothDustSettleSlot *)g_esp_cur_slot)->ofs_x;
            v2.vy = ((EspMothDustSettleSlot *)g_esp_cur_slot)->ofs_y;
            v2.vz = ((EspMothDustSettleSlot *)g_esp_cur_slot)->ofs_z;
            sndmgr_queue_sfx_3d(ESP_SFX_GAS_HIT, &v1);
            esp_spawn_deferred(ESP_FX_MOTH_DUST_SETTLE, ((EspMothDustSettleSlot *)g_esp_cur_slot)->dir_y, &k_gte_identity_mtx, &((EspMothDustSettleSlot *)g_esp_cur_slot)->pos_x);
        }
        break;
    case ESP_MOTH_DUST_LEFT:
        ((EspMothDustSettleSlot *)g_esp_cur_slot)->sub_phase = 3;
        ((EspMothDustSettleSlot *)g_esp_cur_slot)->rot_x = ANGLE_90;
        ((EspMothDustSettleSlot *)g_esp_cur_slot)->rot_y = ANGLE_180;
        ((EspMothDustSettleSlot *)g_esp_cur_slot)->rot_z = 0;
        break;
    case ESP_MOTH_DUST_RIGHT:
        ((EspMothDustSettleSlot *)g_esp_cur_slot)->sub_phase = 3;
        ((EspMothDustSettleSlot *)g_esp_cur_slot)->rot_x = ANGLE_270;
        ((EspMothDustSettleSlot *)g_esp_cur_slot)->rot_y = ANGLE_180;
        ((EspMothDustSettleSlot *)g_esp_cur_slot)->rot_z = 0;
        break;
    }
}

void esp_cmd_spawn_dual_wing_dust(void) {

    u32 idx_left;
    u32 idx_right;
    EspDualWingDustSlot *slot;

    esp_cmd_next_keyframe();
    ((EspDualWingDustSlot *)g_esp_cur_slot)->rot_y = ANGLE_180;
    ((EspDualWingDustSlot *)g_esp_cur_slot)->rot_z = ESP_WING_DUST_CENTER_ROT_Z;
    idx_left = esp_spawn_deferred(
        (((EspDualWingDustSlot *)g_esp_cur_slot)->esp_id << 24) |
        (((EspDualWingDustSlot *)g_esp_cur_slot)->sub_id_flags << 16) |
        ((EspDualWingDustSlot *)g_esp_cur_slot)->base_scale,
        ((EspDualWingDustSlot *)g_esp_cur_slot)->dir_y,
        F5_PTR(void, ((EspDualWingDustSlot *)g_esp_cur_slot)->parent_mtx),
        ((EspDualWingDustSlot *)g_esp_cur_slot)->local_pos) & BYTE_MASK;
    if (idx_left < ESP_INVALID_SLOT_U) {
        slot = &((EspDualWingDustSlot *)g_esp_slot_pool)[idx_left];
        slot->cmd_wait = 1;
        slot->sub_phase = ESP_MOTH_DUST_LEFT;
        slot->rot_x = ANGLE_90;
        slot->rot_y = ESP_WING_DUST_LEFT_ROT_Y;
        slot->rot_z = ESP_WING_DUST_SIDE_ROT_Z;
    }
    idx_right = esp_spawn_deferred(
        (((EspDualWingDustSlot *)g_esp_cur_slot)->esp_id << 24) |
        (((EspDualWingDustSlot *)g_esp_cur_slot)->sub_id_flags << 16) |
        ((EspDualWingDustSlot *)g_esp_cur_slot)->base_scale,
        ((EspDualWingDustSlot *)g_esp_cur_slot)->dir_y,
        F5_PTR(void, ((EspDualWingDustSlot *)g_esp_cur_slot)->parent_mtx),
        ((EspDualWingDustSlot *)g_esp_cur_slot)->local_pos) & BYTE_MASK;
    if (idx_right < ESP_INVALID_SLOT_U) {
        slot = &((EspDualWingDustSlot *)g_esp_slot_pool)[idx_right];
        slot->cmd_wait = 1;
        slot->sub_phase = ESP_MOTH_DUST_RIGHT;
        slot->rot_x = ANGLE_270;
        slot->rot_y = ESP_WING_DUST_RIGHT_ROT_Y;
        slot->rot_z = ESP_WING_DUST_SIDE_ROT_Z;
    }
}
