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
#define ESP_PCT_BASE                  100
#define ESP_PERMILLE_BASE             1000
#define ESP_VEL_SCALE_NORM_DIV        3000
#define ESP_SUB_ID_SHIFT              16
#define ESP_PLAYER_ID_LIMIT           16
#define ESP_STRETCH_FAST_PHASE_MAX    20
#define ESP_STRETCH_FAST_X_DIV        20
#define ESP_STRETCH_FAST_Y_RATE       90
#define ESP_STRETCH_SLOW_X_DIV        200
#define ESP_ACID_GLOB_FLOOR_PROBE_Y   700
#define ESP_PUDDLE_SPREAD_X_DIV       10
#define ESP_PUDDLE_SHRINK_Y_RATE      300
#define ESP_PUDDLE_SETTLE_GROW_PCT    30
#define ESP_SMOKE_SHRINK_X_RATE       880
#define ESP_SMOKE_SHRINK_Y_RATE       800
#define ESP_SMOKE_GROW_X_RATE         1010
#define ESP_SMOKE_GROW_Y_RATE         1007
#define ESP_GAS_CLOUD_HIT_RADIUS      500
#define ESP_ELEC_COLUMN_SEG_COUNT     19
#define ESP_ELEC_ROT_RAND_MOD_U       50U
#define ESP_ELEC_ROT_RAND_STEP        40
#define ESP_ELEC_ROT_RAND_BIAS        1000
#define ESP_ELEC_COLUMN_STEP_Y        432
#define ESP_DRIP_SCALE_JITTER_MOD_U   10U
#define ESP_DRIP_SCALE_JITTER_STEP    10
#define ESP_DRIP_WAIT_RAND_MOD_U      50U
#define ESP_DRIP_WAIT_BASE_FRAMES     50
#define ESP_PLAYER_HEAD_CLEARANCE_Y   1000
#define ESP_Y_STRETCH_X_RATE          38
#define ESP_WATER_DROP_LOOP_FRAME     10
#define ESP_WATER_DROP_HIT_RADIUS     150
#define ESP_WATER_DROP_RUMBLE_START   120
#define ESP_WATER_DROP_RUMBLE_END     20
#define ESP_WATER_DROP_SPLASH_FRAME   11
#define ESP_SPLASH_SPREAD_RAND_MOD    10
#define ESP_SPLASH_SPREAD_RAND_MOD_U  10U
#define ESP_SPLASH_SPREAD_RAND_STEP   12
#define ESP_WATER_DROP_STRETCH_Y_INC  120
#define ESP_RAND_YAW_MOD_U            30U
#define ESP_BLOOD_SPRAY_DECAY_RATE    955
#define ESP_FLAME_JET_GRAV_Y          (-10)
#define ESP_FLAME_SPARK_SCALE_STEP    100
#define ESP_FLAME_WATER_SCALE_PCT     65
#define ESP_FLAME_WALL_SCALE_PCT      70
#define ESP_FLAME_HIT_ANIM_FRAME      12
#define ESP_FLAME_HIT_RISE_VEL_Y      20
#define ESP_WATER_STREAM_END_FRAME    10
#define ESP_RADIAL_BURST_COUNT        10
#define ESP_STEAM_DECAY_SCALE_PCT     80
#define ESP_TIERED_BURST_TIER1_PCT    60
#define ESP_TIERED_BURST_TIER2_PCT    80
#define ESP_TIERED_BURST_Y_STEP_DIV   15
#define ESP_MOTH_DUST_DECAY_X_PCT     93
#define ESP_MOTH_DUST_DECAY_Y_PCT     98
#define ESP_MOTH_DUST_EXPAND_X_PCT    103
#define ESP_MOTH_DUST_HIT_RADIUS      600
#define ESP_MOTH_DUST_SETTLE_FRAME    10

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
    F5_PTR_CELL(EspKeyframeEntry) keyframe_tbl;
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
typedef u8 EspWaterKeyframeRow[8];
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
    F5_PTR_CELL(EspWaterKeyframeRow) keyframe_tbl;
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
    F5_PTR_CELL(EspFlameKeyframe) keyframe_tbl;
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
    F5_PTR_CELL(EspKeyframeEntry) keyframe_tbl;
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
    F5_PTR_CELL(void) parent_mtx;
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
    F5_PTR_CELL(EspKeyframeEntry) keyframe_tbl;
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
typedef void (*k_esp_cmd_dispatch_table_PcFn)(void);
extern F5_FPTR_CELL(k_esp_cmd_dispatch_table_PcFn) k_esp_cmd_dispatch_table[];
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
extern F5_PTR_CELL(u8) g_esp_cur_slot;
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

    pos.x = F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->pos_x;
    pos.y = F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->pos_y;
    pos.z = F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->pos_z;

    switch (F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->phase_step) {
    case ESP_ACID_EXPLODE_IMPACT:
        F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->phase_step = ESP_ACID_EXPLODE_BURST_1;
        F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->be_flg = ESP_BE_FLG_ACID_EXPLODE;
        F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->cmd_wait = 0;
        F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->cmd_id = ESP_CMD_ID_ACID_EXPLODE;
        sndmgr_queue_sfx_3d(ESP_SFX_ACID_EXPLODE, &pos);
        if (!(F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->be_flg & S8_SIGN_BIT)) {
            wpn_check_box_hit_enemies(&pos, F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->dir_y, buf.raw[0], ESP_HIT_MASK_ACID_ROUND);
            pos.y += ESP_FLOOR_STEP_Y;
            wpn_check_box_hit_enemies(&pos, F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->dir_y, buf.raw[0], ESP_HIT_MASK_ACID_ROUND);
        } else {
            wpn_check_box_hit_enemies(&pos, F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->dir_y, buf.raw[1], ESP_HIT_MASK_ACID_ROUND);
            pos.y += ESP_FLOOR_STEP_Y;
            wpn_check_box_hit_enemies(&pos, F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->dir_y, buf.raw[1], ESP_HIT_MASK_ACID_ROUND);
        }
        {
            EspAcidExplodeSlot *p = F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot);
            if (p->mode_flag == INVALID_IDX_U8) {
                p->vel_y = ESP_ACID_EXPLODE_VEL_Y;
                p->acc_x = 0;
                p->vel_x = 0;
                p->pos_y -= ESP_ACID_EXPLODE_STEP_Y_SHORT;
                F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->acc_y = 0;
            } else {
                p->acc_x = -ESP_ACID_EXPLODE_ACC_X;
                p->vel_x = 0;
                p->vel_y = ESP_ACID_EXPLODE_VEL_Y;
                F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->acc_y = 0;
            }
        }
        esp_spawn_deferred(ESP_FX_ACID_MIST_LARGE, F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->dir_y, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->pos_x);
        esp_spawn_deferred(ESP_FX_ACID_SMOKE_LARGE, F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->dir_y, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->pos_x);
        esp_spawn_deferred(ESP_FX_ACID_SPARK_MED, F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->dir_y, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->pos_x);
        break;
    case ESP_ACID_EXPLODE_BURST_1:
        F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->phase_step = ESP_ACID_EXPLODE_BURST_2;
        if (F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->mode_flag == INVALID_IDX_U8) {
            F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->pos_y -= ESP_ACID_EXPLODE_STEP_Y_LONG;
        }
        esp_spawn_deferred(ESP_FX_ACID_BURST_A, F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->dir_y, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->pos_x);
        if (F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->mode_flag == INVALID_IDX_U8) {
            F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->pos_y -= ESP_ACID_EXPLODE_STEP_Y_SHORT;
        }
        break;
    case ESP_ACID_EXPLODE_BURST_2:
        F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->phase_step = ESP_ACID_EXPLODE_BURST_3;
        if (F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->mode_flag == INVALID_IDX_U8) {
            F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->pos_y -= ESP_ACID_EXPLODE_STEP_Y_LONG;
        }
        esp_spawn_deferred(ESP_FX_ACID_BURST_B, F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->dir_y, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->pos_x);
        break;
    case ESP_ACID_EXPLODE_BURST_3:
        F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->phase_step = ESP_ACID_EXPLODE_FINISH;
        if (F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->mode_flag == INVALID_IDX_U8) {
            F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->pos_y -= ESP_ACID_EXPLODE_STEP_Y_LONG;
        }
        esp_spawn_deferred(ESP_FX_ACID_CLOUD_XL, F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->dir_y, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->pos_x);
        break;
    case ESP_ACID_EXPLODE_FINISH:
        if (F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->mode_flag == INVALID_IDX_U8) {
            F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->pos_y -= ESP_ACID_EXPLODE_STEP_Y_LONG;
        }
        esp_spawn_deferred(ESP_FX_ACID_MIST_LARGE, F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->dir_y, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->pos_x);
        {
            EspAcidExplodeSlot *p = F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot);
            p->cmd_id = 0;
            p->cmd_wait = 0;
            p->be_flg = 0;
        }
        break;
    }
}

void esp_cmd_stop_flame_pool_hit(void) {

    EspFlamePoolSlot *p;
    F5_PTR_GET(g_esp_cur_slot, EspFlamePoolSlot)->sub_cmd_hit = ESP_SUB_CMD_FLAME_STOP;
    p = F5_PTR_GET(g_esp_cur_slot, EspFlamePoolSlot);
    p->acc_x = 0;
    p->sub_cmd_miss = 0;
    p->vel_x = 0;
    F5_PTR_GET(g_esp_cur_slot, EspFlamePoolSlot)->phase_step &= ~2;
}

void esp_cmd_acid_drop_impact(void) {

    s32 pos[3];
    EspAcidDropSlot *p;
    pos[0] = F5_PTR_GET(g_esp_cur_slot, EspAcidDropSlot)->pos_x;
    pos[1] = F5_PTR_GET(g_esp_cur_slot, EspAcidDropSlot)->pos_y;
    pos[2] = F5_PTR_GET(g_esp_cur_slot, EspAcidDropSlot)->pos_z;
    sndmgr_queue_sfx_3d(ESP_SFX_ACID_DROP_HIT, pos);
    esp_spawn_deferred(ESP_FX_ACID_MIST_SMALL, 0, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspAcidDropSlot)->pos_x);
    p = F5_PTR_GET(g_esp_cur_slot, EspAcidDropSlot);
    p->acc_y = 0;
    p->acc_x = 0;
    F5_PTR_GET(g_esp_cur_slot, EspAcidDropSlot)->vel_y = 0;
    F5_PTR_GET(g_esp_cur_slot, EspAcidDropSlot)->vel_x = 0;
    F5_PTR_GET(g_esp_cur_slot, EspAcidDropSlot)->cmd_header = 0;
}

void esp_cmd_acid_splash_settle(void) {

    s32 pos[3];
    pos[0] = F5_PTR_GET(g_esp_cur_slot, EspAcidSplashSlot)->pos_x;
    pos[1] = F5_PTR_GET(g_esp_cur_slot, EspAcidSplashSlot)->pos_y;
    pos[2] = F5_PTR_GET(g_esp_cur_slot, EspAcidSplashSlot)->pos_z;
    sndmgr_queue_sfx_3d(ESP_SFX_ACID_SPLASH, pos);
    F5_PTR_GET(g_esp_cur_slot, EspAcidSplashSlot)->anim_frame = ESP_ACID_SPLASH_FRAME;
    F5_PTR_GET(g_esp_cur_slot, EspAcidSplashSlot)->frame_wait = 2;
    esp_spawn_deferred(ESP_FX_ACID_MIST_XL, 0, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspAcidSplashSlot)->pos_x);
    F5_PTR_GET(g_esp_cur_slot, EspAcidSplashSlot)->acc_x = F5_PTR_GET(g_esp_cur_slot, EspAcidSplashSlot)->acc_y = 0;
    F5_PTR_GET(g_esp_cur_slot, EspAcidSplashSlot)->vel_y = 0;
    F5_PTR_GET(g_esp_cur_slot, EspAcidSplashSlot)->vel_x = 0;
    F5_PTR_GET(g_esp_cur_slot, EspAcidSplashSlot)->be_flg = ESP_BE_FLG_ACID_SPLASH;
    F5_PTR_GET(g_esp_cur_slot, EspAcidSplashSlot)->cmd_header = 0;
}

void esp_cmd_acid_proj_fly_check(void) {

    s32 pos[3];
    s32 v;
    EspHitActor *hit;

    pos[0] = F5_PTR_GET(g_esp_cur_slot, EspAcidProjSlot)->pos_x;
    pos[1] = F5_PTR_GET(g_esp_cur_slot, EspAcidProjSlot)->pos_y;
    pos[2] = F5_PTR_GET(g_esp_cur_slot, EspAcidProjSlot)->pos_z;
    v = aot_get_water_height_at(F5_PTR_GET(g_esp_cur_slot, EspAcidProjSlot)->pos_x, F5_PTR_GET(g_esp_cur_slot, EspAcidProjSlot)->pos_z);
    if (v != 0 && v < F5_PTR_GET(g_esp_cur_slot, EspAcidProjSlot)->pos_y) {
        F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspAcidProjSlot)->sub_cmd_hit], k_esp_cmd_dispatch_table_PcFn)();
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
            F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspAcidProjSlot)->sub_cmd_hit], k_esp_cmd_dispatch_table_PcFn)();
            return;
        }
        if (g_sca_query_hit_flags != 0) {
            if (v != F5_PTR_GET(g_esp_cur_slot, EspAcidProjSlot)->prev_floor_y) {
                F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspAcidProjSlot)->sub_cmd_hit], k_esp_cmd_dispatch_table_PcFn)();
            } else {
                F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspAcidProjSlot)->sub_cmd_miss], k_esp_cmd_dispatch_table_PcFn)();
            }
        }
        F5_PTR_GET(g_esp_cur_slot, EspAcidProjSlot)->prev_floor_y = v;
    }
}

void esp_cmd_init_acid_floor_track(void) {

    esp_cmd_init_floor_tracker();
    F5_PTR_GET(g_esp_cur_slot, EspAcidTrackSlot)->cmd_id = ESP_CMD_ID_ACID_TRACK;
    F5_PTR_GET(g_esp_cur_slot, EspAcidTrackSlot)->rot_y = F5_PTR_GET(g_esp_cur_slot, EspAcidTrackSlot)->phase_step;
}

void esp_cmd_stretch_tall_narrow(void) {

    EspStretchSlot *p = F5_PTR_GET(g_esp_cur_slot, EspStretchSlot);
    s32 dummy[1];
    (void)&dummy;

    if (p->sub_phase < ESP_STRETCH_FAST_PHASE_MAX) {
        s32 v4 = p->scale_x;
        s32 v6;
        p->scale_x = v4 - v4 / ESP_STRETCH_FAST_X_DIV;
        p->sub_phase++;
        v6 = p->scale_y;
        p->scale_y = v6 + (v6 * ESP_STRETCH_FAST_Y_RATE) / ESP_PERMILLE_BASE;
    } else {
        s32 v4 = p->scale_x;
        s32 v6;
        p->scale_x = v4 - v4 / ESP_STRETCH_SLOW_X_DIV;
        v6 = p->scale_y;
        p->scale_y = v6 + v6 / ESP_PCT_BASE;
    }
}

void esp_cmd_acid_glob_hit_check(void) {

    s32 pos[3];
    s32 pad[1];
    EspGlobHitActor *hit;
    s32 y;
    (void)&pad;

    pos[0] = F5_PTR_GET(g_esp_cur_slot, EspAcidGlobSlot)->pos_x;
    pos[1] = F5_PTR_GET(g_esp_cur_slot, EspAcidGlobSlot)->pos_y;
    pos[2] = F5_PTR_GET(g_esp_cur_slot, EspAcidGlobSlot)->pos_z;
    hit = wpn_check_radius_hit_players(pos, ESP_ACID_GLOB_HIT_RADIUS, ESP_ACID_GLOB_HIT_DMG);
    if (hit != NULL) {
        if (hit->actor_id < ESP_PLAYER_ID_LIMIT_U) {
            if (F5_PTR_GET(g_esp_cur_slot, EspAcidGlobSlot)->sub_id_flags & 8) {
                ((EspPoisonGameState *)g_game_state)->player_poison_timer = ESP_POISON_TIMER_INIT;
                ((EspPoisonGameState *)g_game_state)->player_poison_tick = RE2_FPS;
                ((EspPoisonGameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
            }
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(ESP_RUMBLE_ACID_DUR, ESP_RUMBLE_ACID_START, ESP_RUMBLE_ACID_END, 0);
        } else if (F5_PTR_GET(g_esp_cur_slot, EspAcidGlobSlot)->sub_id_flags & 8) {
            ((EspPoisonGameState *)g_game_state)->partner_poison_flg |= 1;
        }
        F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspAcidGlobSlot)->sub_cmd_hit], k_esp_cmd_dispatch_table_PcFn)();
        return;
    }
    y = aot_get_water_height_at(F5_PTR_GET(g_esp_cur_slot, EspAcidGlobSlot)->pos_x, F5_PTR_GET(g_esp_cur_slot, EspAcidGlobSlot)->pos_z);
    if (y != 0 && y < F5_PTR_GET(g_esp_cur_slot, EspAcidGlobSlot)->pos_y) {
        esp_spawn_deferred(ESP_FX_ACID_MIST_XL, 0, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspAcidGlobSlot)->pos_x);
        F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspAcidGlobSlot)->sub_cmd_hit], k_esp_cmd_dispatch_table_PcFn)();
        return;
    }
    pos[0] = F5_PTR_GET(g_esp_cur_slot, EspAcidGlobSlot)->pos_x;
    pos[1] = F5_PTR_GET(g_esp_cur_slot, EspAcidGlobSlot)->pos_y + ESP_ACID_GLOB_FLOOR_PROBE_Y;
    pos[2] = F5_PTR_GET(g_esp_cur_slot, EspAcidGlobSlot)->pos_z;
    y = sca_query_floor_ceil_y(pos, 2, ESP_FLOOR_QUERY_RANGE, 0);
    if (y < pos[1]) {
        esp_spawn_deferred(ESP_FX_ACID_MIST_XL, 0, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspAcidGlobSlot)->pos_x);
        F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspAcidGlobSlot)->sub_cmd_hit], k_esp_cmd_dispatch_table_PcFn)();
        return;
    }
    if (g_sca_query_hit_flags != 0) {
        if (y != F5_PTR_GET(g_esp_cur_slot, EspAcidGlobSlot)->prev_floor_y) {
            F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspAcidGlobSlot)->sub_cmd_hit], k_esp_cmd_dispatch_table_PcFn)();
        } else {
            F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspAcidGlobSlot)->sub_cmd_miss], k_esp_cmd_dispatch_table_PcFn)();
        }
    }
    F5_PTR_GET(g_esp_cur_slot, EspAcidGlobSlot)->prev_floor_y = y;
}

void esp_cmd_acid_puddle_shrink(void) {

    s32 pos[3];
    s32 pad[1];
    s32 v;
    (void)&pad;

    v = aot_get_water_height_at(F5_PTR_GET(g_esp_cur_slot, EspAcidPuddleSlot)->pos_x, F5_PTR_GET(g_esp_cur_slot, EspAcidPuddleSlot)->pos_z);
    if (v != 0 && v < F5_PTR_GET(g_esp_cur_slot, EspAcidPuddleSlot)->pos_y) {
        F5_PTR_GET(g_esp_cur_slot, EspAcidPuddleSlot)->acc_y = 0;
        F5_PTR_GET(g_esp_cur_slot, EspAcidPuddleSlot)->vel_y = 0;
        F5_PTR_GET(g_esp_cur_slot, EspAcidPuddleSlot)->pos_y = v;
    }
    pos[0] = F5_PTR_GET(g_esp_cur_slot, EspAcidPuddleSlot)->pos_x;
    pos[1] = F5_PTR_GET(g_esp_cur_slot, EspAcidPuddleSlot)->pos_y;
    pos[2] = F5_PTR_GET(g_esp_cur_slot, EspAcidPuddleSlot)->pos_z;
    if (sca_query_floor_ceil_y(pos, 2, ESP_FLOOR_QUERY_RANGE, 0) < pos[1]) {
        F5_PTR_GET(g_esp_cur_slot, EspAcidPuddleSlot)->acc_y = 0;
        F5_PTR_GET(g_esp_cur_slot, EspAcidPuddleSlot)->vel_y = 0;
    }
    if (F5_PTR_GET(g_esp_cur_slot, EspAcidPuddleSlot)->scale_y >= ESP_PUDDLE_MIN_SCALE_Y_U) {
        EspAcidPuddleSlot *p;
        s32 v4;
        s32 v6;
        F5_PTR_GET(g_esp_cur_slot, EspAcidPuddleSlot)->cmd_wait = 0;
        F5_PTR_GET(g_esp_cur_slot, EspAcidPuddleSlot)->cmd_id = ESP_CMD_ID_ACID_PUDDLE;
        p = F5_PTR_GET(g_esp_cur_slot, EspAcidPuddleSlot);
        v4 = p->scale_x;
        v6 = p->scale_y;
        p->scale_x = v4 + v4 / ESP_PUDDLE_SPREAD_X_DIV;
        p->scale_y = v6 - (v6 * ESP_PUDDLE_SHRINK_Y_RATE) / ESP_PERMILLE_BASE;
    } else {
        EspAcidPuddleSlot *p = F5_PTR_GET(g_esp_cur_slot, EspAcidPuddleSlot);
        s32 v3a = p->base_scale;
        p->scale_x = ESP_PUDDLE_SETTLE_SCALE_X;
        p->scale_y = ESP_PUDDLE_SETTLE_SCALE_Y;
        p->base_scale = v3a + (v3a * ESP_PUDDLE_SETTLE_GROW_PCT) / ESP_PCT_BASE;
        esp_cmd_acid_splash_settle();
    }
}

void esp_cmd_smoke_puff_lifecycle(void) {

    switch (F5_PTR_GET(g_esp_cur_slot, EspSmokePuffSlot)->sub_phase) {
    case ESP_SMOKE_PUFF_KILL:
        F5_PTR_GET(g_esp_cur_slot, EspSmokePuffSlot)->be_flg = F5_PTR_GET(g_esp_cur_slot, EspSmokePuffSlot)->cmd_wait = 0;
        break;
    case ESP_SMOKE_PUFF_SHRINK:
        if (F5_PTR_GET(g_esp_cur_slot, EspSmokePuffSlot)->phase_timer != 0) {
            F5_PTR_GET(g_esp_cur_slot, EspSmokePuffSlot)->phase_timer--;
            F5_PTR_GET(g_esp_cur_slot, EspSmokePuffSlot)->scale_x = (F5_PTR_GET(g_esp_cur_slot, EspSmokePuffSlot)->scale_x * ESP_SMOKE_SHRINK_X_RATE) / ESP_PERMILLE_BASE;
            F5_PTR_GET(g_esp_cur_slot, EspSmokePuffSlot)->scale_y = (F5_PTR_GET(g_esp_cur_slot, EspSmokePuffSlot)->scale_y * ESP_SMOKE_SHRINK_Y_RATE) / ESP_PERMILLE_BASE;
        } else {
            F5_PTR_GET(g_esp_cur_slot, EspSmokePuffSlot)->sub_phase = ESP_SMOKE_PUFF_KILL;
        }
        break;
    case ESP_SMOKE_PUFF_GROW:
        if (F5_PTR_GET(g_esp_cur_slot, EspSmokePuffSlot)->phase_timer != 0) {
            F5_PTR_GET(g_esp_cur_slot, EspSmokePuffSlot)->phase_timer--;
            F5_PTR_GET(g_esp_cur_slot, EspSmokePuffSlot)->scale_x = (F5_PTR_GET(g_esp_cur_slot, EspSmokePuffSlot)->scale_x * ESP_SMOKE_GROW_X_RATE) / ESP_PERMILLE_BASE;
            F5_PTR_GET(g_esp_cur_slot, EspSmokePuffSlot)->scale_y = (F5_PTR_GET(g_esp_cur_slot, EspSmokePuffSlot)->scale_y * ESP_SMOKE_GROW_Y_RATE) / ESP_PERMILLE_BASE;
        } else {
            F5_PTR_GET(g_esp_cur_slot, EspSmokePuffSlot)->sub_phase = ESP_SMOKE_PUFF_SHRINK;
            F5_PTR_GET(g_esp_cur_slot, EspSmokePuffSlot)->phase_timer = (actor_rand_u8() & 1) + 2;
        }
        break;
    }
}

void esp_cmd_init_smoke_puff_timer(void) {

    esp_cmd_next_keyframe_rand();
    F5_PTR_GET(g_esp_cur_slot, EspSmokePuffSlot)->sub_phase = ESP_SMOKE_PUFF_GROW;
    F5_PTR_GET(g_esp_cur_slot, EspSmokePuffSlot)->phase_timer = (s16)((actor_rand_u8() & 3) + ESP_SMOKE_PUFF_BASE_FRAMES);
}

void esp_cmd_grow_scale_step(void) {

    F5_PTR_GET(g_esp_cur_slot, EspAcidPuddleSlot)->base_scale += ESP_GROW_SCALE_INC;
}

void esp_cmd_gas_hit_player_check(void) {

    EspGasVec3i v;
    SVECTOR s = k_esp_gas_hit_box;
    EspGasHitActor *p;

    if (F5_PTR_GET(g_esp_cur_slot, EspGasCloudSlot)->anim_frame >= 6) {
        v.vx = F5_PTR_GET(g_esp_cur_slot, EspGasCloudSlot)->pos_x;
        v.vy = F5_PTR_GET(g_esp_cur_slot, EspGasCloudSlot)->pos_y;
        v.vz = F5_PTR_GET(g_esp_cur_slot, EspGasCloudSlot)->pos_z;
        p = wpn_check_radius_hit_players(&v, ESP_GAS_CLOUD_HIT_RADIUS, 5);
        if (p != NULL) {
            sndmgr_queue_sfx_3d(ESP_SFX_GAS_HIT, &v);
            esp_spawn_deferred(ESP_FX_ACID_MIST_LARGE, F5_PTR_GET(g_esp_cur_slot, EspGasCloudSlot)->dir_y, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspGasCloudSlot)->pos_x);
            if (p->actor_id < ESP_PLAYER_ID_LIMIT) {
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
    pos.vx = F5_PTR_GET(g_esp_cur_slot, EspElecColumnSlot)->local_x;
    pos.vy = F5_PTR_GET(g_esp_cur_slot, EspElecColumnSlot)->local_y;
    pos.vz = F5_PTR_GET(g_esp_cur_slot, EspElecColumnSlot)->local_z;
    i = ESP_ELEC_COLUMN_SEG_COUNT;
    do {
        i--;
        idx = esp_spawn_deferred(ESP_FX_ELEC_COLUMN_SEG, F5_PTR_GET(g_esp_cur_slot, EspElecColumnSlot)->dir_y, &F5_PTR_GET(g_esp_cur_slot, EspElecColumnSlot)->world_mtx_origin, &pos);
        if (idx < ESP_INVALID_SLOT_U) {
            p = &((EspElecPoolSlot *)g_esp_slot_pool)[idx];
            p->rot_y = (u8)(actor_rand_u8() % ESP_ELEC_ROT_RAND_MOD_U) * ESP_ELEC_ROT_RAND_STEP - ESP_ELEC_ROT_RAND_BIAS;
            p->rot_z = (actor_rand_u8() & 2) ? ANGLE_90 : ANGLE_270;
        } else {
            i = 0;
        }
        pos.vy += ESP_ELEC_COLUMN_STEP_Y;
    } while (i != 0);
    F5_PTR_GET(g_esp_cur_slot, EspElecColumnSlot)->be_flg = F5_PTR_GET(g_esp_cur_slot, EspElecColumnSlot)->cmd_wait = F5_PTR_GET(g_esp_cur_slot, EspElecColumnSlot)->cmd_id = 0;
}

void esp_cmd_hide_on_wall_hit(void) {

    s32 pos[3];
    pos[0] = F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->pos_x;
    pos[1] = F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->pos_y;
    pos[2] = F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->pos_z;
    sca_query_floor_ceil_y(pos, 2, ESP_WALL_QUERY_RANGE, 1);
    if (g_sca_query_hit_flags != 0) {
        F5_PTR_GET(g_esp_cur_slot, EspAcidExplodeSlot)->be_flg &= ESP_BE_FLG_HIDE_MASK;
    }
}

void esp_cmd_stop_vertical_motion(void) {

    EspVertStopSlot *p = F5_PTR_GET(g_esp_cur_slot, EspVertStopSlot);
    p->acc_y = 0;
    p->sub_cmd_hit = 0;
    p->vel_y = 0;
    p->pos_y = p->floor_y_cap;
    F5_PTR_GET(g_esp_cur_slot, EspVertStopSlot)->cmd_id = 0;
    F5_PTR_GET(g_esp_cur_slot, EspVertStopSlot)->phase_step &= ESP_PHASE_STEP_CLEAR_BIT0;
}

void esp_cmd_periodic_drip_cycle(void) {

    if (F5_PTR_GET(g_esp_cur_slot, EspDripCycleSlot)->sub_cmd_miss != 0) {
        F5_PTR_GET(g_esp_cur_slot, EspDripCycleSlot)->sub_cmd_miss--;
        if (F5_PTR_GET(g_esp_cur_slot, EspDripCycleSlot)->sub_cmd_miss == 0) {
            F5_PTR_GET(g_esp_cur_slot, EspDripCycleSlot)->be_flg |= ESP_BE_FLG_DRIP_VISIBLE;
            F5_PTR_GET(g_esp_cur_slot, EspDripCycleSlot)->scale_x = F5_PTR_GET(g_esp_cur_slot, EspDripCycleSlot)->scale_y = F5_PTR_GET(g_esp_cur_slot, EspDripCycleSlot)->base_scale - (u8)(actor_rand_u8() % ESP_DRIP_SCALE_JITTER_MOD_U) * ESP_DRIP_SCALE_JITTER_STEP;
        }
    } else if (F5_PTR_GET(g_esp_cur_slot, EspDripCycleSlot)->anim_frame == F5_PTR_GET(g_esp_cur_slot, EspDripCycleSlot)->sub_cmd_hit) {
        F5_PTR_GET(g_esp_cur_slot, EspDripCycleSlot)->anim_frame = F5_PTR_GET(g_esp_cur_slot, EspDripCycleSlot)->mode_flag;
        F5_PTR_GET(g_esp_cur_slot, EspDripCycleSlot)->frame_wait = F5_PTR(EspKeyframeEntry, F5_PTR_ADDR(F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspDripCycleSlot)->keyframe_tbl, EspKeyframeEntry)) + (u32)(F5_PTR_GET(g_esp_cur_slot, EspDripCycleSlot)->anim_frame << 3))->duration;
        F5_PTR_GET(g_esp_cur_slot, EspDripCycleSlot)->be_flg &= ~ESP_BE_FLG_DRIP_VISIBLE;
        F5_PTR_GET(g_esp_cur_slot, EspDripCycleSlot)->sub_cmd_miss = (actor_rand_u8() % ESP_DRIP_WAIT_RAND_MOD_U) + ESP_DRIP_WAIT_BASE_FRAMES;
    }
}

void esp_cmd_check_player_y_stretch(void) {

    s32 pad[1];
    s32 v;

    if (((EspPlayerHeightGameState *)g_game_state)->player_pos_y + ((EspPlayerHeightGameState *)g_game_state)->player_height_ofs - ESP_PLAYER_HEAD_CLEARANCE_Y < F5_PTR_GET(g_esp_cur_slot, EspPlayerYStretchSlot)->pos_y) {
        F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspPlayerYStretchSlot)->sub_cmd_hit], k_esp_cmd_dispatch_table_PcFn)();
        return;
    }
    if (F5_PTR_GET(g_esp_cur_slot, EspPlayerYStretchSlot)->sub_phase < ESP_STRETCH_FAST_PHASE_MAX) {
        F5_PTR_GET(g_esp_cur_slot, EspPlayerYStretchSlot)->scale_x += (F5_PTR_GET(g_esp_cur_slot, EspPlayerYStretchSlot)->scale_x * ESP_Y_STRETCH_X_RATE) / ESP_PERMILLE_BASE;
        F5_PTR_GET(g_esp_cur_slot, EspPlayerYStretchSlot)->sub_phase++;
    } else {
        u16 t = F5_PTR_GET(g_esp_cur_slot, EspPlayerYStretchSlot)->scale_x;
        if (((u32)t << 1) & 1U) {
            F5_PTR_GET(g_esp_cur_slot, EspPlayerYStretchSlot)->scale_x = t;
            F5_FPTR_GET(k_esp_cmd_dispatch_table[0], k_esp_cmd_dispatch_table_PcFn)();
        }
    }
    v = F5_PTR_GET(g_esp_cur_slot, EspPlayerYStretchSlot)->scale_y;
    F5_PTR_GET(g_esp_cur_slot, EspPlayerYStretchSlot)->scale_y = v + v / ESP_STRETCH_SLOW_X_DIV;
}

void esp_cmd_surface_splash_spawn(void) {

    s32 y = aot_get_water_height_at(F5_PTR_GET(g_esp_cur_slot, EspSurfaceSplashSlot)->pos_x, F5_PTR_GET(g_esp_cur_slot, EspSurfaceSplashSlot)->pos_z);
    s32 idx;

    if (F5_PTR_GET(g_esp_cur_slot, EspSurfaceSplashSlot)->pos_y < y) {
        EspSurfaceSplashSlot *p = F5_PTR_GET(g_esp_cur_slot, EspSurfaceSplashSlot);
        p->cmd_id = 0;
        p->cmd_wait = 0;
        p->be_flg = 0;
        idx = esp_spawn_deferred(((F5_PTR_GET(g_esp_cur_slot, EspSurfaceSplashSlot)->base_scale * ESP_SURFACE_SPLASH_SCALE_PCT) / ESP_PCT_BASE) | ESP_FX_SURFACE_SPLASH_BASE, F5_PTR_GET(g_esp_cur_slot, EspSurfaceSplashSlot)->dir_y, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspSurfaceSplashSlot)->pos_x);
        if (idx < INVALID_IDX_U8) {
            ((EspSurfaceSplashPoolSlot *)g_esp_slot_pool)[idx].sub_cmd_hit = 3;
        }
    }
}

#define SET_ANIM(id) \
    F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->anim_frame = (id); \
    _t70 = (EspWaterKeyframe *)F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->keyframe_tbl, EspWaterKeyframeRow); \
    _t70 += F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->anim_frame; \
    F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->frame_wait = _t70->duration;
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

    if (F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->anim_frame == ESP_WATER_DROP_LOOP_FRAME) {
        SET_ANIM(6);
    }
    if (col_point_vs_actors(&F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->pos_x, ESP_WATER_DROP_HIT_RADIUS, 1 << (s16)(F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->pos_y / -ESP_FLOOR_STEP_Y)) != 0) {
        if (y == 2) {
            pad_rumble_add_ramp(4, ESP_WATER_DROP_RUMBLE_START, ESP_WATER_DROP_RUMBLE_END, 0);
        }
        SET_ANIM(ESP_WATER_DROP_SPLASH_FRAME);
        {
            EspWaterDropSlot *p = F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot);
            p->cmd_id = 0;
            p->cmd_wait = 0;
            p->scale_y = FX_ONE;
        }
        F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->vel_y = 0;
        F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->acc_y = 0;
        {
            u32 a = (F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->base_scale + ((actor_rand_u8() & 7) << 7)) | ESP_FX_WATER_SPLASH_BASE;
            u32 r = actor_rand_u8();
            esp_spawn_deferred(a, sub_s16(F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->dir_y, (u8)((u8)r % ESP_SPLASH_SPREAD_RAND_MOD) * ESP_SPLASH_SPREAD_RAND_STEP - ESP_SPLASH_SPREAD_ANG_LO), &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->pos_x);
        }
        {
            u32 a = (F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->base_scale + ((actor_rand_u8() & 7) << 7)) | ESP_FX_WATER_SPLASH_BASE;
            u32 r = actor_rand_u8();
            esp_spawn_deferred(a, add_s16(F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->dir_y, (u8)((u8)r % ESP_SPLASH_SPREAD_RAND_MOD) * ESP_SPLASH_SPREAD_RAND_STEP + ESP_SPLASH_SPREAD_ANG_HI), &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->pos_x);
        }
    } else {
        F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->scale_y += ESP_WATER_DROP_STRETCH_Y_INC;
        y = aot_get_water_height_at(F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->pos_x, F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->pos_z);
        if (y != 0 && y < F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->pos_y) {
            SET_ANIM(ESP_WATER_DROP_SPLASH_FRAME);
            {
                EspWaterDropSlot *p = F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot);
                p->cmd_id = 0;
                p->cmd_wait = 0;
                p->scale_y = FX_ONE;
            }
            F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->vel_y = 0;
            F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->acc_y = 0;
        }
        vec.vx = F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->pos_x;
        vec.vy = F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->pos_y;
        vec.vz = F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->pos_z;
        y = sca_query_floor_ceil_y(&vec, 2, ESP_FLOOR_QUERY_RANGE, 1);
        if (y < F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->pos_y) {
            SET_ANIM(8);
            {
                EspWaterDropSlot *p = F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot);
                p->cmd_id = 0;
                p->cmd_wait = 0;
            }
            F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->vel_y = 0;
            F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->acc_y = 0;
            F5_PTR_GET(g_esp_cur_slot, EspWaterDropSlot)->pos_y = y;
        }
    }
}

static inline u32 bit_or(u32 a, u32 b) { return a | b; }

void esp_cmd_continuous_blood_spray(void) {

    u8 s4 = F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->sub_id_flags & ESP_SUB_ID_GROUP_MASK;
    EspBloodSpraySlot *p;
    u32 id;

    switch (F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->sub_cmd_hit) {
    case ESP_BLOOD_SPRAY_INIT:
        F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->be_flg = ESP_BE_FLG_BLOOD_SPRAY;
        F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->sub_cmd_hit = ESP_BLOOD_SPRAY_EMIT;
        F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->sub_cmd_miss = ESP_BLOOD_SPRAY_DURATION;
    case ESP_BLOOD_SPRAY_EMIT:
        p = F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot);
        if (p->sub_cmd_miss != 0) {
            esp_spawn_deferred(bit_or((((u8)(actor_rand_u8() % 3U)) + s4) << 16, F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->base_scale | ESP_FX_BLOOD_SPRAY_BASE), (s16)(F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->dir_y + ((u8)(actor_rand_u8() % ESP_RAND_YAW_MOD_U)) * ESP_RAND_YAW_STEP), F5_PTR(void, F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->parent_mtx), &F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->local_x);
            esp_spawn_deferred(bit_or((((u8)(actor_rand_u8() % 3U)) + s4) << 16, F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->base_scale | ESP_FX_BLOOD_SPRAY_BASE), (s16)(F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->dir_y + ((u8)(actor_rand_u8() % ESP_RAND_YAW_MOD_U)) * ESP_RAND_YAW_STEP), F5_PTR(void, F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->parent_mtx), &F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->local_x);
            esp_spawn_deferred(bit_or((((u8)(actor_rand_u8() % 3U)) + s4) << 16, F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->base_scale | ESP_FX_BLOOD_SPRAY_BASE), (s16)(F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->dir_y + ((u8)(actor_rand_u8() % ESP_RAND_YAW_MOD_U)) * ESP_RAND_YAW_STEP), F5_PTR(void, F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->parent_mtx), &F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->local_x);
            if (F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->sub_cmd_miss < ESP_BLOOD_SPRAY_SHRINK_THRESH) {
                F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->base_scale = (F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->base_scale * ESP_BLOOD_SPRAY_DECAY_RATE) / ESP_PERMILLE_BASE;
            }
            F5_PTR_GET(g_esp_cur_slot, EspBloodSpraySlot)->sub_cmd_miss--;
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
    F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->sub_cmd_hit--;
    if (F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->sub_cmd_hit == 0) {
        F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->acc_y = ESP_FLAME_JET_GRAV_Y;
    }
    if (F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->sub_cmd_miss != 0) {
        if (F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->sub_cmd_hit == 3) {
            esp_spawn_deferred(ESP_FX_ACID_SMOKE_LARGE, 0, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->pos_x);
            if (hit == 2) {
                esp_spawn_deferred(((((u8)actor_rand_u8() % 5U) & BYTE_MASK) * ESP_FLAME_SPARK_SCALE_STEP + ESP_FLAME_SPARK_SCALE_BASE) | ESP_FX_FLAME_SPARK_BASE, 0, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->pos_x);
            }
        }
        return;
    }
    pos.x = F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->pos_x;
    pos.y = F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->pos_y;
    pos.z = F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->pos_z;
    hit = 0;
    y = aot_get_water_height_at(F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->pos_x, F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->pos_x);
    if (y != 0 && y < F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->pos_y) {
        F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->base_scale = (F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->base_scale * ESP_FLAME_WATER_SCALE_PCT) / ESP_PCT_BASE;
        esp_spawn_deferred(ESP_FX_ACID_MIST_LARGE, hit, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->pos_x);
        hit = 3;
    }
    if (wpn_check_box_hit_enemies(&pos, F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->dir_y, &buf, ESP_HIT_MASK_FLAMETHROWER) != NULL) {
        ((EspFlameHitGameState *)g_game_state)->flame_hit_x = F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->pos_x;
        ((EspFlameHitGameState *)g_game_state)->flame_hit_y = F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->pos_y;
        ((EspFlameHitGameState *)g_game_state)->flame_hit_z = F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->pos_z;
        hit = 2;
    }
    if (sca_query_floor_ceil_y(&pos, 2, ESP_FLOOR_QUERY_RANGE, 0) < pos.y) {
        hit = 1;
    }
    if (g_sca_query_hit_flags != 0) {
        F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->base_scale = (F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->base_scale * ESP_FLAME_WALL_SCALE_PCT) / ESP_PCT_BASE;
        hit = 1;
    }
    if (hit != 0) {
        F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->acc_x = F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->vel_x = 0;
        F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->acc_y = 0;
        F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->anim_frame = ESP_FLAME_HIT_ANIM_FRAME;
        F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->frame_wait = F5_PTR(EspFlameKeyframe, F5_PTR_ADDR(F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->keyframe_tbl, EspFlameKeyframe)) + (u32)(F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->anim_frame << 3))->duration;
        F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->vel_y = ESP_FLAME_HIT_RISE_VEL_Y;
        F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->sub_cmd_hit = 6;
        F5_PTR_GET(g_esp_cur_slot, EspFlameJetSlot)->sub_cmd_miss = 1;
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
    saved = F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot);
    i = 1;
    do {
        i++;
        if (!(i & 3)) {
            idx = esp_spawn_deferred(saved->base_scale | ESP_FX_WATER_STREAM_BASE, saved->dir_y, &k_gte_identity_mtx, saved->local_x) & BYTE_MASK;
            if (idx < INVALID_IDX_U8) {
                F5_PTR_SET(g_esp_cur_slot, u8, (u8 *)(&((EspWaterStreamSlot *)g_esp_slot_pool)[idx]));
                j = i;
                do {
                    esp_step_active_slot(1);
                    F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot)->phase_step = 0;
                    j--;
                } while (j != 0);
                F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot)->be_flg = ESP_BE_FLG_WATER_STREAM_SEG;
                F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot)->phase_step = 6;
                F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot)->cmd_wait = 0;
                F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot)->cmd_id = ESP_CMD_ID_WATER_STREAM_SEG;
                pos[0] = F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot)->pos_x;
                pos[1] = F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot)->pos_y;
                pos[2] = F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot)->pos_z;
                h1 = aot_get_water_height_at(F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot)->pos_x, F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot)->pos_z);
                h2 = sca_query_floor_ceil_y(pos, 2, ESP_FLOOR_QUERY_RANGE, 1);
                if (h1 != 0) {
                    if (h1 < F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot)->pos_y) {
                        EspWaterStreamSlot *p;
                        F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot)->anim_frame = ESP_WATER_STREAM_END_FRAME;
                        p = F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot);
                        p->cmd_id = 0;
                        p->cmd_wait = 0;
                        p->scale_y = FX_ONE;
                        F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot)->vel_y = 0;
                        F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot)->acc_y = 0;
                        i = 0;
                    }
                } else {
                    if (h2 < F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot)->pos_y) {
                        EspWaterStreamSlot *p;
                        F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot)->anim_frame = ESP_WATER_STREAM_END_FRAME;
                        p = F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot);
                        p->cmd_id = 0;
                        p->cmd_wait = 0;
                        p->scale_y = FX_ONE;
                        F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot)->vel_y = 0;
                        F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot)->acc_y = 0;
                        i = 0;
                    }
                }
            } else {
                i = 0;
            }
        }
    } while (i != 0);
    F5_PTR_SET(g_esp_cur_slot, u8, (u8 *)(saved));
    saved->cmd_wait = ESP_WATER_STREAM_WAIT_INIT;
    saved->be_flg = S16_SIGN_BIT;
    F5_PTR_GET(g_esp_cur_slot, EspWaterStreamSlot)->cmd_id = 0;
}

void esp_cmd_jitter_scale_and_rot(void) {

    esp_cmd_next_keyframe();
    F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->scale_x += (u8)(actor_rand_u8() % 5) << 9;
    F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->anim_frame += actor_rand_u8() & 1;
    F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->frame_wait = F5_PTR(EspKeyframeEntry, F5_PTR_ADDR(F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->keyframe_tbl, EspKeyframeEntry)) + (u32)(F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->anim_frame << 3))->duration;
    F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->rot_x = F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->phase_step + (u8)(actor_rand_u8() % 5) * 3;
    F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->rot_y = F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->prev_floor_y + (u8)(actor_rand_u8() % 5) * 3;
    F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->sub_cmd_hit = 4;
}

void esp_cmd_slow_down_at_frame(void) {

    if (F5_PTR_GET(g_esp_cur_slot, EspSlowDownSlot)->anim_frame == F5_PTR_GET(g_esp_cur_slot, EspSlowDownSlot)->sub_cmd_hit) {
        EspSlowDownSlot *p;
        F5_PTR_GET(g_esp_cur_slot, EspSlowDownSlot)->acc_y = -1;
        F5_PTR_GET(g_esp_cur_slot, EspSlowDownSlot)->acc_x = -3;
        p = F5_PTR_GET(g_esp_cur_slot, EspSlowDownSlot);
        p->cmd_wait = 0;
        p->vel_x /= 2;
    }
}

void esp_cmd_radial_splash_burst_10(void) {

    s32 i = ESP_RADIAL_BURST_COUNT;
    u32 flags;
    EspRadialBurstSlot *p;

    flags = (F5_PTR_GET(g_esp_cur_slot, EspRadialBurstSlot)->sub_id_flags & ESP_SUB_ID_GROUP_MASK) << 16;
    do {
        u8 r;
        EspRadialBurstSlot *q;
        u32 a0;
        i--;
        p = F5_PTR_GET(g_esp_cur_slot, EspRadialBurstSlot);
        do {
        } while (0);
        r = (actor_rand_u8() & BYTE_MASK) % ESP_RAND_YAW_MOD_U;
        q = F5_PTR_GET(g_esp_cur_slot, EspRadialBurstSlot);
        a0 = q->base_scale | ESP_FX_WATER_SPLASH_BASE;
        esp_spawn_deferred(
            flags | a0,
            (s16)(q->dir_y + (s16)(r * ESP_RAND_YAW_STEP)),
            F5_PTR(void, q->parent_mtx),
            &q->local_x
        );
    } while (i != 0);
    p = F5_PTR_GET(g_esp_cur_slot, EspRadialBurstSlot);
    p->cmd_id = 0;
    p->cmd_wait = 0;
    p->be_flg = 0;
}

void esp_cmd_room_flag_steam_jet(void) {

    u32 id;
    EspSteamJetSlot *e;

    if (bitflag_test(&g_common_flags, ESP_COMMON_FLAG_STEAM_SHUTOFF) != 0) {
        if (++F5_PTR_GET(g_esp_cur_slot, EspSteamJetSlot)->prev_floor_y >= ESP_STEAM_SHUTOFF_FRAMES) {
            EspSteamJetSlot *p = F5_PTR_GET(g_esp_cur_slot, EspSteamJetSlot);
            p->cmd_id = 0;
            p->cmd_wait = 0;
            p->be_flg = 0;
        } else if ((u16)(F5_PTR_GET(g_esp_cur_slot, EspSteamJetSlot)->phase_step % 5) == 0) {
            F5_PTR_GET(g_esp_cur_slot, EspSteamJetSlot)->scale_x = (F5_PTR_GET(g_esp_cur_slot, EspSteamJetSlot)->scale_x * ESP_STEAM_DECAY_SCALE_PCT) / ESP_PCT_BASE;
            id = esp_spawn_deferred((F5_PTR_GET(g_esp_cur_slot, EspSteamJetSlot)->esp_id << 24) | ESP_STEAM_SUB_ID_SHIFTED | F5_PTR_GET(g_esp_cur_slot, EspSteamJetSlot)->base_scale, F5_PTR_GET(g_esp_cur_slot, EspSteamJetSlot)->dir_y, F5_PTR(void, F5_PTR_GET(g_esp_cur_slot, EspSteamJetSlot)->parent_mtx), &F5_PTR_GET(g_esp_cur_slot, EspSteamJetSlot)->local_x);
            if (id < INVALID_IDX_U8) {
                e = F5_PTR(EspSteamJetSlot, (u32)(id * sizeof(EspSteamJetSlot)) + F5_PTR_ADDR(g_esp_slot_pool));
                e->be_flg = ESP_BE_FLG_STEAM_JET;
                e->scale_x = F5_PTR_GET(g_esp_cur_slot, EspSteamJetSlot)->scale_x;
            }
        }
    } else {
        F5_PTR_GET(g_esp_cur_slot, EspSteamJetSlot)->be_flg = S16_SIGN_BIT;
        if ((u16)(F5_PTR_GET(g_esp_cur_slot, EspSteamJetSlot)->phase_step % 5) == 0) {
            u32 id2 = esp_spawn_deferred((F5_PTR_GET(g_esp_cur_slot, EspSteamJetSlot)->esp_id << 24) | ESP_STEAM_SUB_ID_SHIFTED | F5_PTR_GET(g_esp_cur_slot, EspSteamJetSlot)->base_scale, F5_PTR_GET(g_esp_cur_slot, EspSteamJetSlot)->dir_y, F5_PTR(void, F5_PTR_GET(g_esp_cur_slot, EspSteamJetSlot)->parent_mtx), &F5_PTR_GET(g_esp_cur_slot, EspSteamJetSlot)->local_x);
            if (id2 < INVALID_IDX_U8) {
                e = F5_PTR(EspSteamJetSlot, (u32)(id2 * sizeof(EspSteamJetSlot)) + F5_PTR_ADDR(g_esp_slot_pool));
                e->be_flg = ESP_BE_FLG_STEAM_JET;
            }
        }
    }
    F5_PTR_GET(g_esp_cur_slot, EspSteamJetSlot)->phase_step++;
}

void esp_cmd_poison_aura_hit_check(void) {

    s32 pos[3];
    u8 *p;

    pos[0] = F5_PTR_GET(g_esp_cur_slot, EspPoisonAuraSlot)->pos[0];
    pos[1] = F5_PTR_GET(g_esp_cur_slot, EspPoisonAuraSlot)->pos[1];
    pos[2] = F5_PTR_GET(g_esp_cur_slot, EspPoisonAuraSlot)->pos[2];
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
        esp_spawn_deferred(ESP_FX_ACID_MIST_LARGE, F5_PTR_GET(g_esp_cur_slot, EspPoisonAuraSlot)->dir_y, &k_gte_identity_mtx, F5_PTR_GET(g_esp_cur_slot, EspPoisonAuraSlot)->pos);
    }
}

void esp_cmd_tiered_splash_burst_6(void) {

    s16 pos[4];
    u32 base_hi;
    s32 off;

    base_hi = F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->sub_id_flags & ESP_SUB_ID_GROUP_MASK;
    pos[0] = F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->local_x;
    pos[1] = F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->local_y;
    pos[2] = F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->local_z;

    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p;
        s32 q;
        base_hi <<= ESP_SUB_ID_SHIFT;
        p = (((s32)(F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->base_scale * ESP_TIERED_BURST_TIER1_PCT) / ESP_PCT_BASE) + r) | ESP_FX_WATER_SPLASH_BASE;
        q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % ESP_SPLASH_SPREAD_RAND_MOD_U) * ESP_SPLASH_SPREAD_RAND_STEP) - ESP_SPLASH_SPREAD_ANG_LO;
        esp_spawn_deferred(q, (s16)(F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->dir_y - off), F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->parent_mtx, void), pos);
    }
    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (((s32)(F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->base_scale * ESP_TIERED_BURST_TIER1_PCT) / ESP_PCT_BASE) + r) | ESP_FX_WATER_SPLASH_BASE;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % ESP_SPLASH_SPREAD_RAND_MOD_U) * ESP_SPLASH_SPREAD_RAND_STEP) + ESP_SPLASH_SPREAD_ANG_HI;
        esp_spawn_deferred(q, (s16)(F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->dir_y + off), F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->parent_mtx, void), pos);
    }

    {
        s32 tmp = F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->base_scale;
        pos[1] += tmp / ESP_TIERED_BURST_Y_STEP_DIV;
    }

    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (((s32)(F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->base_scale * ESP_TIERED_BURST_TIER2_PCT) / ESP_PCT_BASE) + r) | ESP_FX_WATER_SPLASH_BASE;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % ESP_SPLASH_SPREAD_RAND_MOD_U) * ESP_SPLASH_SPREAD_RAND_STEP) - ESP_SPLASH_SPREAD_ANG_LO;
        esp_spawn_deferred(q, (s16)(F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->dir_y - off), F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->parent_mtx, void), pos);
    }
    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (((s32)(F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->base_scale * ESP_TIERED_BURST_TIER2_PCT) / ESP_PCT_BASE) + r) | ESP_FX_WATER_SPLASH_BASE;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % ESP_SPLASH_SPREAD_RAND_MOD_U) * ESP_SPLASH_SPREAD_RAND_STEP) + ESP_SPLASH_SPREAD_ANG_HI;
        esp_spawn_deferred(q, (s16)(F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->dir_y + off), F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->parent_mtx, void), pos);
    }

    {
        s32 tmp = F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->base_scale;
        pos[1] += tmp / ESP_TIERED_BURST_Y_STEP_DIV;
    }

    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->base_scale + r) | ESP_FX_WATER_SPLASH_BASE;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % ESP_SPLASH_SPREAD_RAND_MOD_U) * ESP_SPLASH_SPREAD_RAND_STEP) - ESP_SPLASH_SPREAD_ANG_LO;
        esp_spawn_deferred(q, (s16)(F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->dir_y - off), F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->parent_mtx, void), pos);
    }
    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->base_scale + r) | ESP_FX_WATER_SPLASH_BASE;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % ESP_SPLASH_SPREAD_RAND_MOD_U) * ESP_SPLASH_SPREAD_RAND_STEP) + ESP_SPLASH_SPREAD_ANG_HI;
        esp_spawn_deferred(q, (s16)(F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->dir_y + off), F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot)->parent_mtx, void), pos);
    }

    {
        EspTieredBurstSlot *obj = F5_PTR_GET(g_esp_cur_slot, EspTieredBurstSlot);
        obj->cmd_id = 0;
        obj->cmd_wait = 0;
        obj->be_flg = 0;
    }
}

void esp_cmd_rand_keyframe_scale_vel(void) {

    esp_cmd_next_keyframe_rand();
    F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->acc_x = (F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->acc_x * F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->base_scale) / ESP_VEL_SCALE_NORM_DIV;
    F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->acc_y = (F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->acc_y * F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->base_scale) / ESP_VEL_SCALE_NORM_DIV;
    F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->acc_z = (F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->acc_z * F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->base_scale) / ESP_VEL_SCALE_NORM_DIV;
    F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->vel_x = (F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->vel_x * F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->base_scale) / ESP_VEL_SCALE_NORM_DIV;
    F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->vel_y = (F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->vel_y * F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->base_scale) / ESP_VEL_SCALE_NORM_DIV;
    F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->vel_z = (F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->vel_z * F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->base_scale) / ESP_VEL_SCALE_NORM_DIV;
}

void esp_cmd_moth_dust_hit_check(void) {

    EspDustVec3i vec;
    EspDustVec3s sv;
    EspDustHitActor *hit;

    if (F5_PTR_GET(g_esp_cur_slot, EspMothDustHitSlot)->sub_phase == 3) {
        F5_PTR_GET(g_esp_cur_slot, EspMothDustHitSlot)->scale_x = (F5_PTR_GET(g_esp_cur_slot, EspMothDustHitSlot)->scale_x * ESP_MOTH_DUST_DECAY_X_PCT) / ESP_PCT_BASE;
        F5_PTR_GET(g_esp_cur_slot, EspMothDustHitSlot)->scale_y = (F5_PTR_GET(g_esp_cur_slot, EspMothDustHitSlot)->scale_y * ESP_MOTH_DUST_DECAY_Y_PCT) / ESP_PCT_BASE;
        return;
    }
    F5_PTR_GET(g_esp_cur_slot, EspMothDustHitSlot)->scale_x = (F5_PTR_GET(g_esp_cur_slot, EspMothDustHitSlot)->scale_x * ESP_MOTH_DUST_EXPAND_X_PCT) / ESP_PCT_BASE;
    vec.vx = F5_PTR_GET(g_esp_cur_slot, EspMothDustHitSlot)->hit_x;
    vec.vy = F5_PTR_GET(g_esp_cur_slot, EspMothDustHitSlot)->hit_y;
    vec.vz = F5_PTR_GET(g_esp_cur_slot, EspMothDustHitSlot)->hit_z;
    hit = wpn_check_radius_hit_players(&vec, ESP_MOTH_DUST_HIT_RADIUS, 5);
    if (hit != NULL) {
        if (F5_PTR_GET(g_esp_cur_slot, EspMothDustHitSlot)->sub_phase == 0) {
            F5_PTR_GET(g_esp_cur_slot, EspMothDustHitSlot)->sub_phase |= S8_SIGN_BIT;
            vec.vx = F5_PTR_GET(g_esp_cur_slot, EspMothDustHitSlot)->pos_x;
            vec.vy = F5_PTR_GET(g_esp_cur_slot, EspMothDustHitSlot)->pos_y;
            vec.vz = F5_PTR_GET(g_esp_cur_slot, EspMothDustHitSlot)->pos_z;
            sndmgr_queue_sfx_3d(ESP_SFX_GAS_HIT, &vec);
            sv.vx = (s16)vec.vx - hit->pos_x_lo;
            sv.vy = (s16)vec.vy - hit->pos_y_lo;
            sv.vz = (s16)vec.vz - hit->pos_z_lo;
            esp_spawn_deferred(ESP_FX_MOTH_DUST_HIT, 0, hit->rot_mtx_raw, &sv);
        }
        {
            EspMothDustHitSlot *p = F5_PTR_GET(g_esp_cur_slot, EspMothDustHitSlot);
            p->cmd_id = 0;
            p->cmd_wait = 0;
            p->be_flg = 0;
        }
        if (hit->actor_id < ESP_PLAYER_ID_LIMIT) {
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(ESP_RUMBLE_ACID_DUR, ESP_RUMBLE_ACID_START, ESP_RUMBLE_ACID_END, 0);
        }
    }
}

void esp_cmd_moth_dust_settle(void) {

    EspDustSettleVec3i v1;
    EspDustSettleVec3i v2;

    F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->scale_x = FX_ONE;
    F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->scale_y = FX_ONE;
    F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->anim_frame = ESP_MOTH_DUST_SETTLE_FRAME;
    F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->frame_wait = F5_PTR(EspKeyframeEntry, F5_PTR_ADDR(F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->keyframe_tbl, EspKeyframeEntry)) + (u32)(F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->anim_frame << 3))->duration;
    F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->vel_x = F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->acc_x = 0;
    F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->vel_y = F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->acc_y = 0;
    F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->cmd_id = 0;
    switch (F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->sub_phase & BIT_MASK_7) {
    case ESP_MOTH_DUST_CENTER:
        F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->sub_phase = 3;
        F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->rot_z = 0;
        if (!(F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->sub_phase & S8_SIGN_BIT)) {
            v1.vx = F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->pos_x;
            v1.vy = F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->pos_y;
            v1.vz = F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->pos_z;
            v2.vx = F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->ofs_x;
            v2.vy = F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->ofs_y;
            v2.vz = F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->ofs_z;
            sndmgr_queue_sfx_3d(ESP_SFX_GAS_HIT, &v1);
            esp_spawn_deferred(ESP_FX_MOTH_DUST_SETTLE, F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->dir_y, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->pos_x);
        }
        break;
    case ESP_MOTH_DUST_LEFT:
        F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->sub_phase = 3;
        F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->rot_x = ANGLE_90;
        F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->rot_y = ANGLE_180;
        F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->rot_z = 0;
        break;
    case ESP_MOTH_DUST_RIGHT:
        F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->sub_phase = 3;
        F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->rot_x = ANGLE_270;
        F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->rot_y = ANGLE_180;
        F5_PTR_GET(g_esp_cur_slot, EspMothDustSettleSlot)->rot_z = 0;
        break;
    }
}

void esp_cmd_spawn_dual_wing_dust(void) {

    u32 idx_left;
    u32 idx_right;
    EspDualWingDustSlot *slot;

    esp_cmd_next_keyframe();
    F5_PTR_GET(g_esp_cur_slot, EspDualWingDustSlot)->rot_y = ANGLE_180;
    F5_PTR_GET(g_esp_cur_slot, EspDualWingDustSlot)->rot_z = ESP_WING_DUST_CENTER_ROT_Z;
    idx_left = esp_spawn_deferred(
        (F5_PTR_GET(g_esp_cur_slot, EspDualWingDustSlot)->esp_id << 24) |
        (F5_PTR_GET(g_esp_cur_slot, EspDualWingDustSlot)->sub_id_flags << 16) |
        F5_PTR_GET(g_esp_cur_slot, EspDualWingDustSlot)->base_scale,
        F5_PTR_GET(g_esp_cur_slot, EspDualWingDustSlot)->dir_y,
        F5_PTR(void, F5_PTR_GET(g_esp_cur_slot, EspDualWingDustSlot)->parent_mtx),
        F5_PTR_GET(g_esp_cur_slot, EspDualWingDustSlot)->local_pos) & BYTE_MASK;
    if (idx_left < ESP_INVALID_SLOT_U) {
        slot = &((EspDualWingDustSlot *)g_esp_slot_pool)[idx_left];
        slot->cmd_wait = 1;
        slot->sub_phase = ESP_MOTH_DUST_LEFT;
        slot->rot_x = ANGLE_90;
        slot->rot_y = ESP_WING_DUST_LEFT_ROT_Y;
        slot->rot_z = ESP_WING_DUST_SIDE_ROT_Z;
    }
    idx_right = esp_spawn_deferred(
        (F5_PTR_GET(g_esp_cur_slot, EspDualWingDustSlot)->esp_id << 24) |
        (F5_PTR_GET(g_esp_cur_slot, EspDualWingDustSlot)->sub_id_flags << 16) |
        F5_PTR_GET(g_esp_cur_slot, EspDualWingDustSlot)->base_scale,
        F5_PTR_GET(g_esp_cur_slot, EspDualWingDustSlot)->dir_y,
        F5_PTR(void, F5_PTR_GET(g_esp_cur_slot, EspDualWingDustSlot)->parent_mtx),
        F5_PTR_GET(g_esp_cur_slot, EspDualWingDustSlot)->local_pos) & BYTE_MASK;
    if (idx_right < ESP_INVALID_SLOT_U) {
        slot = &((EspDualWingDustSlot *)g_esp_slot_pool)[idx_right];
        slot->cmd_wait = 1;
        slot->sub_phase = ESP_MOTH_DUST_RIGHT;
        slot->rot_x = ANGLE_270;
        slot->rot_y = ESP_WING_DUST_RIGHT_ROT_Y;
        slot->rot_z = ESP_WING_DUST_SIDE_ROT_Z;
    }
}
