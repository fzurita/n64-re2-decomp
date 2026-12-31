/* game/esp/esp_cmd_fx.c (33 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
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
    s32 vx;
    s32 vy;
    s32 vz;
} EspVec3i;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} EspVec3s;
typedef struct {
    u8 spr_id;
    u8 param_1;
    u8 duration;
    u8 flags;
    s16 ofs_x;
    s16 ofs_y;
} EspKeyframeEntry;
typedef struct {
    u8 raw[8];
} EspFlamethrowerHitbox;
typedef struct EspCmdSlot {
    Re2RoutineState cmd_wait;
    u16 scale_x;
    Re2I16 scale_y;
    s8 acc_x;
    Re2I8 acc_y;
    s8 acc_z;
    u8 mode_flag;
    s16 vel_x;
    Re2I16 vel_y;
    s16 vel_z;
    Re2I16 phase_step;
    Re2Split32 floor_y;
    Re2I16 be_flg;
    u8 parent_idx;
    s8 sub_phase;
    u8 esp_id;
    u8 owner_id;
    u8 sub_id_flags;
    u8 script_idx;
    u8 frame_wait;
    Re2I8 anim_frame;
    Re2I16 dir_y;
    s16 ofs_x;
    s16 ofs_y;
    s16 ofs_z;
    u16 attr_flags;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } s;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } local_xy;
    s16 local_z;
    u16 blend_mode;
    s16 pos_x;
    Re2I16 pos_y;
    s16 pos_z;
    u16 base_scale;
    s16 hit_x;
    s16 hit_y;
    s16 hit_z;
    s16 phase_timer;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 damage_enable;
    Re2Matrix world_mtx;
    Re2Word32 parent_mtx;
    RE2_PTR_CELL(void) keyframe_tbl;
    RE2_PTR_CELL(u8) uv_table;
    RE2_PTR_CELL(void) script_frames;
} EspCmdSlot;

extern EspExplosionHitboxPair k_esp_explosion_hitboxes;
extern s32 k_gte_identity_mtx;
typedef void (*k_esp_cmd_dispatch_table_PcFn)(void);
extern RE2_FPTR_CELL(k_esp_cmd_dispatch_table_PcFn) k_esp_cmd_dispatch_table[];
extern s32 g_sca_query_hit_flags;
extern Re2SVec k_esp_gas_hit_box;
extern EspFlamethrowerHitbox k_esp_flamethrower_hitbox;
extern s32 g_common_flags;

extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void esp_cmd_init_floor_tracker(void);
extern s32 col_point_vs_actors(s16 *, s32, s32);
extern void esp_step_active_slot(s32);
extern s32 bitflag_test(void *, s32);
extern RE2_PTR_CELL(u8) g_esp_cur_slot;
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

    EspVec3i pos;
    EspExplosionHitboxPair buf = k_esp_explosion_hitboxes;
    void *ptr;

    pos.vx = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
    pos.vy = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
    pos.vz = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;

    switch (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step) {
    case ESP_ACID_EXPLODE_IMPACT:
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step = ESP_ACID_EXPLODE_BURST_1;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->be_flg = ESP_BE_FLG_ACID_EXPLODE;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id = 0;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id_1 = ESP_CMD_ID_ACID_EXPLODE;
        sndmgr_queue_sfx_3d(ESP_SFX_ACID_EXPLODE, &pos);
        if (!(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->be_flg & S8_SIGN_BIT)) {
            wpn_check_box_hit_enemies(&pos, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, buf.raw[0], ESP_HIT_MASK_ACID_ROUND);
            pos.vy += ESP_FLOOR_STEP_Y;
            wpn_check_box_hit_enemies(&pos, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, buf.raw[0], ESP_HIT_MASK_ACID_ROUND);
        } else {
            wpn_check_box_hit_enemies(&pos, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, buf.raw[1], ESP_HIT_MASK_ACID_ROUND);
            pos.vy += ESP_FLOOR_STEP_Y;
            wpn_check_box_hit_enemies(&pos, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, buf.raw[1], ESP_HIT_MASK_ACID_ROUND);
        }
        {
            Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
            if (p->life_cnt == INVALID_IDX_U8) {
                p->vel_y = ESP_ACID_EXPLODE_VEL_Y;
                p->acc_x = 0;
                p->vel_x = 0;
                p->pos_y -= ESP_ACID_EXPLODE_STEP_Y_SHORT;
                RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y = 0;
            } else {
                p->acc_x = -ESP_ACID_EXPLODE_ACC_X;
                p->vel_x = 0;
                p->vel_y = ESP_ACID_EXPLODE_VEL_Y;
                RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y = 0;
            }
        }
        esp_spawn_deferred(ESP_FX_ACID_MIST_LARGE, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
        esp_spawn_deferred(ESP_FX_ACID_SMOKE_LARGE, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
        esp_spawn_deferred(ESP_FX_ACID_SPARK_MED, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
        break;
    case ESP_ACID_EXPLODE_BURST_1:
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step = ESP_ACID_EXPLODE_BURST_2;
        if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->life_cnt == INVALID_IDX_U8) {
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y -= ESP_ACID_EXPLODE_STEP_Y_LONG;
        }
        esp_spawn_deferred(ESP_FX_ACID_BURST_A, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
        if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->life_cnt == INVALID_IDX_U8) {
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y -= ESP_ACID_EXPLODE_STEP_Y_SHORT;
        }
        break;
    case ESP_ACID_EXPLODE_BURST_2:
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step = ESP_ACID_EXPLODE_BURST_3;
        if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->life_cnt == INVALID_IDX_U8) {
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y -= ESP_ACID_EXPLODE_STEP_Y_LONG;
        }
        esp_spawn_deferred(ESP_FX_ACID_BURST_B, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
        break;
    case ESP_ACID_EXPLODE_BURST_3:
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step = ESP_ACID_EXPLODE_FINISH;
        if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->life_cnt == INVALID_IDX_U8) {
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y -= ESP_ACID_EXPLODE_STEP_Y_LONG;
        }
        esp_spawn_deferred(ESP_FX_ACID_CLOUD_XL, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
        break;
    case ESP_ACID_EXPLODE_FINISH:
        if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->life_cnt == INVALID_IDX_U8) {
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y -= ESP_ACID_EXPLODE_STEP_Y_LONG;
        }
        esp_spawn_deferred(ESP_FX_ACID_MIST_LARGE, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
        {
            Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
            p->cmd_id_1 = 0;
            p->cmd_id = 0;
            p->be_flg = 0;
        }
        break;
    }
}

void esp_cmd_stop_flame_pool_hit(void) {

    Re2EspWork *p;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit = ESP_SUB_CMD_FLAME_STOP;
    p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
    p->acc_x = 0;
    p->sub_cmd_miss = 0;
    p->vel_x = 0;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step &= ~2;
}

void esp_cmd_acid_drop_impact(void) {

    s32 pos[3];
    EspCmdSlot *p;
    pos[0] = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->pos_x;
    pos[1] = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->pos_y.s;
    pos[2] = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->pos_z;
    sndmgr_queue_sfx_3d(ESP_SFX_ACID_DROP_HIT, pos);
    esp_spawn_deferred(ESP_FX_ACID_MIST_SMALL, 0, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->pos_x);
    p = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot);
    p->acc_y.s = 0;
    p->acc_x = 0;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->vel_y.s = 0;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->vel_x = 0;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->cmd_wait.s_word = 0;
}

void esp_cmd_acid_splash_settle(void) {

    s32 pos[3];
    pos[0] = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->pos_x;
    pos[1] = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->pos_y.s;
    pos[2] = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->pos_z;
    sndmgr_queue_sfx_3d(ESP_SFX_ACID_SPLASH, pos);
    RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->anim_frame.s = ESP_ACID_SPLASH_FRAME;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->frame_wait = 2;
    esp_spawn_deferred(ESP_FX_ACID_MIST_XL, 0, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->pos_x);
    RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->acc_x = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->acc_y.s = 0;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->vel_y.s = 0;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->vel_x = 0;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->be_flg.u = ESP_BE_FLG_ACID_SPLASH;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->cmd_wait.s_word = 0;
}

void esp_cmd_acid_proj_fly_check(void) {

    s32 pos[3];
    s32 v;
    Re2Actor *hit;

    pos[0] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
    pos[1] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
    pos[2] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
    v = aot_get_water_height_at(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z);
    if (v != 0 && v < RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y) {
        RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit], k_esp_cmd_dispatch_table_PcFn)();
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
        if (hit->id < ESP_PLAYER_ID_LIMIT_U) {
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(ESP_RUMBLE_ACID_DUR, ESP_RUMBLE_ACID_START, ESP_RUMBLE_ACID_END, 0);
        }
    } else {
        if (v < pos[1]) {
            RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit], k_esp_cmd_dispatch_table_PcFn)();
            return;
        }
        if (g_sca_query_hit_flags != 0) {
            if (v != RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->floor_y) {
                RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit], k_esp_cmd_dispatch_table_PcFn)();
            } else {
                RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss], k_esp_cmd_dispatch_table_PcFn)();
            }
        }
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->floor_y = v;
    }
}

void esp_cmd_init_acid_floor_track(void) {

    esp_cmd_init_floor_tracker();
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id_1 = ESP_CMD_ID_ACID_TRACK;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->rot_y = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step;
}

void esp_cmd_stretch_tall_narrow(void) {

    Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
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
    Re2Actor *hit;
    s32 y;
    (void)&pad;

    pos[0] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
    pos[1] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
    pos[2] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
    hit = wpn_check_radius_hit_players(pos, ESP_ACID_GLOB_HIT_RADIUS, ESP_ACID_GLOB_HIT_DMG);
    if (hit != NULL) {
        if (hit->id < ESP_PLAYER_ID_LIMIT_U) {
            if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_id_flags & 8) {
                ((Re2GameState *)g_game_state)->poison_flg = ESP_POISON_TIMER_INIT;
                ((Re2GameState *)g_game_state)->player_poison_tick = RE2_FPS;
                ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
            }
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(ESP_RUMBLE_ACID_DUR, ESP_RUMBLE_ACID_START, ESP_RUMBLE_ACID_END, 0);
        } else if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_id_flags & 8) {
            ((Re2GameState *)g_game_state)->partner_poison_flg |= 1;
        }
        RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit], k_esp_cmd_dispatch_table_PcFn)();
        return;
    }
    y = aot_get_water_height_at(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z);
    if (y != 0 && y < RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y) {
        esp_spawn_deferred(ESP_FX_ACID_MIST_XL, 0, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
        RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit], k_esp_cmd_dispatch_table_PcFn)();
        return;
    }
    pos[0] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
    pos[1] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y + ESP_ACID_GLOB_FLOOR_PROBE_Y;
    pos[2] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
    y = sca_query_floor_ceil_y(pos, 2, ESP_FLOOR_QUERY_RANGE, 0);
    if (y < pos[1]) {
        esp_spawn_deferred(ESP_FX_ACID_MIST_XL, 0, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
        RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit], k_esp_cmd_dispatch_table_PcFn)();
        return;
    }
    if (g_sca_query_hit_flags != 0) {
        if (y != RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->floor_y) {
            RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit], k_esp_cmd_dispatch_table_PcFn)();
        } else {
            RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss], k_esp_cmd_dispatch_table_PcFn)();
        }
    }
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->floor_y = y;
}

void esp_cmd_acid_puddle_shrink(void) {

    s32 pos[3];
    s32 pad[1];
    s32 v;
    (void)&pad;

    v = aot_get_water_height_at(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z);
    if (v != 0 && v < RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y = 0;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y = 0;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y = v;
    }
    pos[0] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
    pos[1] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
    pos[2] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
    if (sca_query_floor_ceil_y(pos, 2, ESP_FLOOR_QUERY_RANGE, 0) < pos[1]) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y = 0;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y = 0;
    }
    if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_y >= ESP_PUDDLE_MIN_SCALE_Y_U) {
        Re2EspWork *p;
        s32 v4;
        s32 v6;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id = 0;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id_1 = ESP_CMD_ID_ACID_PUDDLE;
        p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
        v4 = p->scale_x;
        v6 = p->scale_y;
        p->scale_x = v4 + v4 / ESP_PUDDLE_SPREAD_X_DIV;
        p->scale_y = v6 - (v6 * ESP_PUDDLE_SHRINK_Y_RATE) / ESP_PERMILLE_BASE;
    } else {
        Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
        s32 v3a = p->base_scale;
        p->scale_x = ESP_PUDDLE_SETTLE_SCALE_X;
        p->scale_y = ESP_PUDDLE_SETTLE_SCALE_Y;
        p->base_scale = v3a + (v3a * ESP_PUDDLE_SETTLE_GROW_PCT) / ESP_PCT_BASE;
        esp_cmd_acid_splash_settle();
    }
}

void esp_cmd_smoke_puff_lifecycle(void) {

    switch (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase) {
    case ESP_SMOKE_PUFF_KILL:
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->be_flg = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id = 0;
        break;
    case ESP_SMOKE_PUFF_SHRINK:
        if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_timer != 0) {
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_timer--;
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_x = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_x * ESP_SMOKE_SHRINK_X_RATE) / ESP_PERMILLE_BASE;
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_y = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_y * ESP_SMOKE_SHRINK_Y_RATE) / ESP_PERMILLE_BASE;
        } else {
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase = ESP_SMOKE_PUFF_KILL;
        }
        break;
    case ESP_SMOKE_PUFF_GROW:
        if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_timer != 0) {
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_timer--;
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_x = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_x * ESP_SMOKE_GROW_X_RATE) / ESP_PERMILLE_BASE;
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_y = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_y * ESP_SMOKE_GROW_Y_RATE) / ESP_PERMILLE_BASE;
        } else {
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase = ESP_SMOKE_PUFF_SHRINK;
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_timer = (actor_rand_u8() & 1) + 2;
        }
        break;
    }
}

void esp_cmd_init_smoke_puff_timer(void) {

    esp_cmd_next_keyframe_rand();
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase = ESP_SMOKE_PUFF_GROW;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_timer = (s16)((actor_rand_u8() & 3) + ESP_SMOKE_PUFF_BASE_FRAMES);
}

void esp_cmd_grow_scale_step(void) {

    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale += ESP_GROW_SCALE_INC;
}

void esp_cmd_gas_hit_player_check(void) {

    EspVec3i v;
    Re2SVec s = k_esp_gas_hit_box;
    Re2Actor *p;

    if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame >= 6) {
        v.vx = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
        v.vy = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
        v.vz = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
        p = wpn_check_radius_hit_players(&v, ESP_GAS_CLOUD_HIT_RADIUS, 5);
        if (p != NULL) {
            sndmgr_queue_sfx_3d(ESP_SFX_GAS_HIT, &v);
            esp_spawn_deferred(ESP_FX_ACID_MIST_LARGE, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
            if (p->id < ESP_PLAYER_ID_LIMIT) {
                pad_rumble_add_small(8, 0);
                pad_rumble_add_ramp(ESP_RUMBLE_ACID_DUR, ESP_RUMBLE_ACID_START, ESP_RUMBLE_ACID_END, 0);
            }
        }
    }
}

void esp_cmd_spawn_electric_column(void) {

    Re2SVec pos;
    s32 pad[4];
    s32 i;
    Re2EspWork *p;
    u32 idx;

    g_gameloop_muzzle_flash_flag[0] = 1;
    pos.vx = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->local_xy.s.hi;
    pos.vy = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->local_xy.s.lo;
    pos.vz = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->local_z;
    i = ESP_ELEC_COLUMN_SEG_COUNT;
    do {
        i--;
        idx = esp_spawn_deferred(ESP_FX_ELEC_COLUMN_SEG, RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->dir_y.s, &RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->world_mtx, &pos);
        if (idx < ESP_INVALID_SLOT_U) {
            p = &((Re2EspWork *)g_esp_slot_pool)[idx];
            p->rot_y = (u8)(actor_rand_u8() % ESP_ELEC_ROT_RAND_MOD_U) * ESP_ELEC_ROT_RAND_STEP - ESP_ELEC_ROT_RAND_BIAS;
            p->rot_z = (actor_rand_u8() & 2) ? ANGLE_90 : ANGLE_270;
        } else {
            i = 0;
        }
        pos.vy += ESP_ELEC_COLUMN_STEP_Y;
    } while (i != 0);
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->be_flg = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id_1 = 0;
}

void esp_cmd_hide_on_wall_hit(void) {

    s32 pos[3];
    pos[0] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
    pos[1] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
    pos[2] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
    sca_query_floor_ceil_y(pos, 2, ESP_WALL_QUERY_RANGE, 1);
    if (g_sca_query_hit_flags != 0) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->be_flg &= ESP_BE_FLG_HIDE_MASK;
    }
}

void esp_cmd_stop_vertical_motion(void) {

    EspCmdSlot *p = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot);
    p->acc_y.s = 0;
    p->cmd_wait.bytes.routine_2 = 0;
    p->vel_y.s = 0;
    p->pos_y.u = p->floor_y.u.lo;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->cmd_wait.bytes.routine_1 = 0;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->phase_step.u &= ESP_PHASE_STEP_CLEAR_BIT0;
}

void esp_cmd_periodic_drip_cycle(void) {

    if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss != 0) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss--;
        if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss == 0) {
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->be_flg |= ESP_BE_FLG_DRIP_VISIBLE;
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_x = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_y = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale - (u8)(actor_rand_u8() % ESP_DRIP_SCALE_JITTER_MOD_U) * ESP_DRIP_SCALE_JITTER_STEP;
        }
    } else if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame == RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->life_cnt;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->frame_wait = RE2_PTR(EspKeyframeEntry, RE2_PTR_ADDR(RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->keyframe_tbl, EspKeyframeEntry)) + (u32)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame << 3))->duration;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->be_flg &= ~ESP_BE_FLG_DRIP_VISIBLE;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss = (actor_rand_u8() % ESP_DRIP_WAIT_RAND_MOD_U) + ESP_DRIP_WAIT_BASE_FRAMES;
    }
}

void esp_cmd_check_player_y_stretch(void) {

    s32 pad[1];
    s32 v;

    if (((Re2GameState *)g_game_state)->player_pos_y.w + ((Re2GameState *)g_game_state)->player_height_ofs - ESP_PLAYER_HEAD_CLEARANCE_Y < RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y) {
        RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit], k_esp_cmd_dispatch_table_PcFn)();
        return;
    }
    if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase < ESP_STRETCH_FAST_PHASE_MAX) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_x += (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_x * ESP_Y_STRETCH_X_RATE) / ESP_PERMILLE_BASE;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase++;
    } else {
        u16 t = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_x;
        if (((u32)t << 1) & 1U) {
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_x = t;
            RE2_FPTR_GET(k_esp_cmd_dispatch_table[0], k_esp_cmd_dispatch_table_PcFn)();
        }
    }
    v = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_y;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_y = v + v / ESP_STRETCH_SLOW_X_DIV;
}

void esp_cmd_surface_splash_spawn(void) {

    s32 y = aot_get_water_height_at(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z);
    s32 idx;

    if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y < y) {
        Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
        p->cmd_id_1 = 0;
        p->cmd_id = 0;
        p->be_flg = 0;
        idx = esp_spawn_deferred(((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale * ESP_SURFACE_SPLASH_SCALE_PCT) / ESP_PCT_BASE) | ESP_FX_SURFACE_SPLASH_BASE, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
        if (idx < INVALID_IDX_U8) {
            ((Re2EspWork *)g_esp_slot_pool)[idx].sub_cmd_hit = 3;
        }
    }
}

#define SET_ANIM(id) \
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame = (id); \
    _t70 = RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->keyframe_tbl, EspKeyframeEntry); \
    _t70 += RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame; \
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->frame_wait = _t70->duration;
static __inline__ s16 sub_s16(u16 a, s32 b) {
    return a - b;
}

static __inline__ s16 add_s16(u16 a, s32 b) {
    return a + b;
}

void esp_cmd_water_drop_actor_hit(void) {

    EspVec3i vec;
    s32 y;
    EspKeyframeEntry *_t70;

    if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame == ESP_WATER_DROP_LOOP_FRAME) {
        SET_ANIM(6);
    }
    if (col_point_vs_actors(&RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x, ESP_WATER_DROP_HIT_RADIUS, 1 << (s16)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y / -ESP_FLOOR_STEP_Y)) != 0) {
        if (y == 2) {
            pad_rumble_add_ramp(4, ESP_WATER_DROP_RUMBLE_START, ESP_WATER_DROP_RUMBLE_END, 0);
        }
        SET_ANIM(ESP_WATER_DROP_SPLASH_FRAME);
        {
            Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
            p->cmd_id_1 = 0;
            p->cmd_id = 0;
            p->scale_y = FX_ONE;
        }
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y = 0;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y = 0;
        {
            u32 a = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale + ((actor_rand_u8() & 7) << 7)) | ESP_FX_WATER_SPLASH_BASE;
            u32 r = actor_rand_u8();
            esp_spawn_deferred(a, sub_s16(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->dir_y.u, (u8)((u8)r % ESP_SPLASH_SPREAD_RAND_MOD) * ESP_SPLASH_SPREAD_RAND_STEP - ESP_SPLASH_SPREAD_ANG_LO), &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
        }
        {
            u32 a = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale + ((actor_rand_u8() & 7) << 7)) | ESP_FX_WATER_SPLASH_BASE;
            u32 r = actor_rand_u8();
            esp_spawn_deferred(a, add_s16(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->dir_y.u, (u8)((u8)r % ESP_SPLASH_SPREAD_RAND_MOD) * ESP_SPLASH_SPREAD_RAND_STEP + ESP_SPLASH_SPREAD_ANG_HI), &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
        }
    } else {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_y += ESP_WATER_DROP_STRETCH_Y_INC;
        y = aot_get_water_height_at(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z);
        if (y != 0 && y < RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y) {
            SET_ANIM(ESP_WATER_DROP_SPLASH_FRAME);
            {
                Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
                p->cmd_id_1 = 0;
                p->cmd_id = 0;
                p->scale_y = FX_ONE;
            }
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y = 0;
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y = 0;
        }
        vec.vx = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
        vec.vy = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
        vec.vz = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
        y = sca_query_floor_ceil_y(&vec, 2, ESP_FLOOR_QUERY_RANGE, 1);
        if (y < RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y) {
            SET_ANIM(8);
            {
                Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
                p->cmd_id_1 = 0;
                p->cmd_id = 0;
            }
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y = 0;
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y = 0;
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y = y;
        }
    }
}

static inline u32 bit_or(u32 a, u32 b) { return a | b; }

void esp_cmd_continuous_blood_spray(void) {

    u8 s4 = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_id_flags & ESP_SUB_ID_GROUP_MASK;
    Re2EspWork *p;
    u32 id;

    switch (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit) {
    case ESP_BLOOD_SPRAY_INIT:
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->be_flg = ESP_BE_FLG_BLOOD_SPRAY;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit = ESP_BLOOD_SPRAY_EMIT;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss = ESP_BLOOD_SPRAY_DURATION;
    case ESP_BLOOD_SPRAY_EMIT:
        p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
        if (p->sub_cmd_miss != 0) {
            esp_spawn_deferred(bit_or((((u8)(actor_rand_u8() % 3U)) + s4) << 16, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale | ESP_FX_BLOOD_SPRAY_BASE), (s16)(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->dir_y.u + ((u8)(actor_rand_u8() % ESP_RAND_YAW_MOD_U)) * ESP_RAND_YAW_STEP), RE2_PTR(void, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->parent_mtx), &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->local_x);
            esp_spawn_deferred(bit_or((((u8)(actor_rand_u8() % 3U)) + s4) << 16, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale | ESP_FX_BLOOD_SPRAY_BASE), (s16)(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->dir_y.u + ((u8)(actor_rand_u8() % ESP_RAND_YAW_MOD_U)) * ESP_RAND_YAW_STEP), RE2_PTR(void, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->parent_mtx), &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->local_x);
            esp_spawn_deferred(bit_or((((u8)(actor_rand_u8() % 3U)) + s4) << 16, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale | ESP_FX_BLOOD_SPRAY_BASE), (s16)(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->dir_y.u + ((u8)(actor_rand_u8() % ESP_RAND_YAW_MOD_U)) * ESP_RAND_YAW_STEP), RE2_PTR(void, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->parent_mtx), &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->local_x);
            if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss < ESP_BLOOD_SPRAY_SHRINK_THRESH) {
                RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale * ESP_BLOOD_SPRAY_DECAY_RATE) / ESP_PERMILLE_BASE;
            }
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss--;
        } else {
            p->cmd_id_1 = 0;
            p->cmd_id = 0;
            p->be_flg = 0;
        }
        break;
    }
}

void esp_cmd_flamethrower_jet_hit(void) {

    EspVec3i pos;
    EspFlamethrowerHitbox buf = k_esp_flamethrower_hitbox;
    s32 hit;
    s32 y;

    g_gameloop_muzzle_flash_flag[0] = 1;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit--;
    if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit == 0) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y = ESP_FLAME_JET_GRAV_Y;
    }
    if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss != 0) {
        if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit == 3) {
            esp_spawn_deferred(ESP_FX_ACID_SMOKE_LARGE, 0, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
            if (hit == 2) {
                esp_spawn_deferred(((((u8)actor_rand_u8() % 5U) & BYTE_MASK) * ESP_FLAME_SPARK_SCALE_STEP + ESP_FLAME_SPARK_SCALE_BASE) | ESP_FX_FLAME_SPARK_BASE, 0, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
            }
        }
        return;
    }
    pos.vx = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
    pos.vy = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
    pos.vz = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
    hit = 0;
    y = aot_get_water_height_at(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
    if (y != 0 && y < RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale * ESP_FLAME_WATER_SCALE_PCT) / ESP_PCT_BASE;
        esp_spawn_deferred(ESP_FX_ACID_MIST_LARGE, hit, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
        hit = 3;
    }
    if (wpn_check_box_hit_enemies(&pos, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &buf, ESP_HIT_MASK_FLAMETHROWER) != NULL) {
        ((Re2GameState *)g_game_state)->hit_pos_x = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
        ((Re2GameState *)g_game_state)->hit_pos_y = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
        ((Re2GameState *)g_game_state)->hit_pos_z = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
        hit = 2;
    }
    if (sca_query_floor_ceil_y(&pos, 2, ESP_FLOOR_QUERY_RANGE, 0) < pos.vy) {
        hit = 1;
    }
    if (g_sca_query_hit_flags != 0) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale * ESP_FLAME_WALL_SCALE_PCT) / ESP_PCT_BASE;
        hit = 1;
    }
    if (hit != 0) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_x = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_x = 0;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y = 0;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame = ESP_FLAME_HIT_ANIM_FRAME;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->frame_wait = RE2_PTR(EspKeyframeEntry, RE2_PTR_ADDR(RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->keyframe_tbl, EspKeyframeEntry)) + (u32)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame << 3))->duration;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y = ESP_FLAME_HIT_RISE_VEL_Y;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit = 6;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss = 1;
    }
}

void esp_cmd_water_stream_prewarm(void) {

    s32 pos[3];
    Re2EspWork *saved;
    s32 i;
    s32 j;
    u32 idx;
    s32 h1;
    s32 h2;

    esp_cmd_next_keyframe();
    saved = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
    i = 1;
    do {
        i++;
        if (!(i & 3)) {
            idx = esp_spawn_deferred(saved->base_scale | ESP_FX_WATER_STREAM_BASE, saved->dir_y, &k_gte_identity_mtx, &saved->local_x) & BYTE_MASK;
            if (idx < INVALID_IDX_U8) {
                RE2_PTR_SET(g_esp_cur_slot, u8, (u8 *)(&((Re2EspWork *)g_esp_slot_pool)[idx]));
                j = i;
                do {
                    esp_step_active_slot(1);
                    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step = 0;
                    j--;
                } while (j != 0);
                RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->be_flg = ESP_BE_FLG_WATER_STREAM_SEG;
                RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step = 6;
                RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id = 0;
                RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id_1 = ESP_CMD_ID_WATER_STREAM_SEG;
                pos[0] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
                pos[1] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
                pos[2] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
                h1 = aot_get_water_height_at(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z);
                h2 = sca_query_floor_ceil_y(pos, 2, ESP_FLOOR_QUERY_RANGE, 1);
                if (h1 != 0) {
                    if (h1 < RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y) {
                        Re2EspWork *p;
                        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame = ESP_WATER_STREAM_END_FRAME;
                        p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
                        p->cmd_id_1 = 0;
                        p->cmd_id = 0;
                        p->scale_y = FX_ONE;
                        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y = 0;
                        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y = 0;
                        i = 0;
                    }
                } else {
                    if (h2 < RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y) {
                        Re2EspWork *p;
                        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame = ESP_WATER_STREAM_END_FRAME;
                        p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
                        p->cmd_id_1 = 0;
                        p->cmd_id = 0;
                        p->scale_y = FX_ONE;
                        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y = 0;
                        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y = 0;
                        i = 0;
                    }
                }
            } else {
                i = 0;
            }
        }
    } while (i != 0);
    RE2_PTR_SET(g_esp_cur_slot, u8, (u8 *)(saved));
    saved->cmd_id = ESP_WATER_STREAM_WAIT_INIT;
    saved->be_flg = S16_SIGN_BIT;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id_1 = 0;
}

void esp_cmd_jitter_scale_and_rot(void) {

    esp_cmd_next_keyframe();
    RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->scale_x += (u8)(actor_rand_u8() % 5) << 9;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->anim_frame.u += actor_rand_u8() & 1;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->frame_wait = RE2_PTR(EspKeyframeEntry, RE2_PTR_ADDR(RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->keyframe_tbl, EspKeyframeEntry)) + (u32)(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->anim_frame.u << 3))->duration;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->rot_x = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->phase_step.u + (u8)(actor_rand_u8() % 5) * 3;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->rot_y = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->floor_y.u.hi + (u8)(actor_rand_u8() % 5) * 3;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->cmd_wait.bytes.routine_2 = 4;
}

void esp_cmd_slow_down_at_frame(void) {

    if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame == RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit) {
        Re2EspWork *p;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y = -1;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_x = -3;
        p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
        p->cmd_id = 0;
        p->vel_x /= 2;
    }
}

void esp_cmd_radial_splash_burst_10(void) {

    s32 i = ESP_RADIAL_BURST_COUNT;
    u32 flags;
    Re2EspWork *p;

    flags = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_id_flags & ESP_SUB_ID_GROUP_MASK) << 16;
    do {
        u8 r;
        Re2EspWork *q;
        u32 a0;
        i--;
        p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
        do {
        } while (0);
        r = (actor_rand_u8() & BYTE_MASK) % ESP_RAND_YAW_MOD_U;
        q = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
        a0 = q->base_scale | ESP_FX_WATER_SPLASH_BASE;
        esp_spawn_deferred(
            flags | a0,
            (s16)(q->dir_y + (s16)(r * ESP_RAND_YAW_STEP)),
            RE2_PTR(void, q->parent_mtx),
            &q->local_x
        );
    } while (i != 0);
    p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
    p->cmd_id_1 = 0;
    p->cmd_id = 0;
    p->be_flg = 0;
}

void esp_cmd_room_flag_steam_jet(void) {

    u32 id;
    EspCmdSlot *e;

    if (bitflag_test(&g_common_flags, ESP_COMMON_FLAG_STEAM_SHUTOFF) != 0) {
        if (++RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->floor_y.u.hi >= ESP_STEAM_SHUTOFF_FRAMES) {
            EspCmdSlot *p = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot);
            p->cmd_wait.bytes.routine_1 = 0;
            p->cmd_wait.bytes.routine_0 = 0;
            p->be_flg.u = 0;
        } else if ((u16)(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->phase_step.u % 5) == 0) {
            RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->scale_x = (RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->scale_x * ESP_STEAM_DECAY_SCALE_PCT) / ESP_PCT_BASE;
            id = esp_spawn_deferred((RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->esp_id << 24) | ESP_STEAM_SUB_ID_SHIFTED | RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->base_scale, RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->dir_y.s, RE2_PTR(void, RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->parent_mtx.s), &RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->local_xy);
            if (id < INVALID_IDX_U8) {
                e = RE2_PTR(EspCmdSlot, (u32)(id * sizeof(EspCmdSlot)) + RE2_PTR_ADDR(g_esp_slot_pool));
                e->be_flg.u = ESP_BE_FLG_STEAM_JET;
                e->scale_x = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->scale_x;
            }
        }
    } else {
        RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->be_flg.u = S16_SIGN_BIT;
        if ((u16)(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->phase_step.u % 5) == 0) {
            u32 id2 = esp_spawn_deferred((RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->esp_id << 24) | ESP_STEAM_SUB_ID_SHIFTED | RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->base_scale, RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->dir_y.s, RE2_PTR(void, RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->parent_mtx.s), &RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->local_xy);
            if (id2 < INVALID_IDX_U8) {
                e = RE2_PTR(EspCmdSlot, (u32)(id2 * sizeof(EspCmdSlot)) + RE2_PTR_ADDR(g_esp_slot_pool));
                e->be_flg.u = ESP_BE_FLG_STEAM_JET;
            }
        }
    }
    RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->phase_step.u++;
}

void esp_cmd_poison_aura_hit_check(void) {

    s32 pos[3];
    u8 *p;

    pos[0] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
    pos[1] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
    pos[2] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
    p = wpn_check_radius_hit_players(pos, ESP_POISON_AURA_HIT_RADIUS, 5);
    if (p != NULL) {
        if (p[8] < ESP_PLAYER_ID_LIMIT_U) {
            ((Re2GameState *)g_game_state)->poison_flg = ESP_POISON_TIMER_INIT;
            ((Re2GameState *)g_game_state)->player_poison_tick = RE2_FPS;
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(ESP_RUMBLE_ACID_DUR, ESP_RUMBLE_ACID_START, ESP_RUMBLE_ACID_END, 0);
        } else {
            ((Re2GameState *)g_game_state)->partner_poison_flg |= 1;
        }
        esp_spawn_deferred(ESP_FX_ACID_MIST_LARGE, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
    }
}

void esp_cmd_tiered_splash_burst_6(void) {

    s16 pos[4];
    u32 base_hi;
    s32 off;

    base_hi = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->sub_id_flags & ESP_SUB_ID_GROUP_MASK;
    pos[0] = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->local_xy.s.hi;
    pos[1] = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->local_xy.s.lo;
    pos[2] = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->local_z;

    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p;
        s32 q;
        base_hi <<= ESP_SUB_ID_SHIFT;
        p = (((s32)(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->base_scale * ESP_TIERED_BURST_TIER1_PCT) / ESP_PCT_BASE) + r) | ESP_FX_WATER_SPLASH_BASE;
        q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % ESP_SPLASH_SPREAD_RAND_MOD_U) * ESP_SPLASH_SPREAD_RAND_STEP) - ESP_SPLASH_SPREAD_ANG_LO;
        esp_spawn_deferred(q, (s16)(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->dir_y.s - off), RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->parent_mtx.p, void), pos);
    }
    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (((s32)(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->base_scale * ESP_TIERED_BURST_TIER1_PCT) / ESP_PCT_BASE) + r) | ESP_FX_WATER_SPLASH_BASE;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % ESP_SPLASH_SPREAD_RAND_MOD_U) * ESP_SPLASH_SPREAD_RAND_STEP) + ESP_SPLASH_SPREAD_ANG_HI;
        esp_spawn_deferred(q, (s16)(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->dir_y.s + off), RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->parent_mtx.p, void), pos);
    }

    {
        s32 tmp = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->base_scale;
        pos[1] += tmp / ESP_TIERED_BURST_Y_STEP_DIV;
    }

    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (((s32)(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->base_scale * ESP_TIERED_BURST_TIER2_PCT) / ESP_PCT_BASE) + r) | ESP_FX_WATER_SPLASH_BASE;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % ESP_SPLASH_SPREAD_RAND_MOD_U) * ESP_SPLASH_SPREAD_RAND_STEP) - ESP_SPLASH_SPREAD_ANG_LO;
        esp_spawn_deferred(q, (s16)(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->dir_y.s - off), RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->parent_mtx.p, void), pos);
    }
    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (((s32)(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->base_scale * ESP_TIERED_BURST_TIER2_PCT) / ESP_PCT_BASE) + r) | ESP_FX_WATER_SPLASH_BASE;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % ESP_SPLASH_SPREAD_RAND_MOD_U) * ESP_SPLASH_SPREAD_RAND_STEP) + ESP_SPLASH_SPREAD_ANG_HI;
        esp_spawn_deferred(q, (s16)(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->dir_y.s + off), RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->parent_mtx.p, void), pos);
    }

    {
        s32 tmp = RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->base_scale;
        pos[1] += tmp / ESP_TIERED_BURST_Y_STEP_DIV;
    }

    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->base_scale + r) | ESP_FX_WATER_SPLASH_BASE;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % ESP_SPLASH_SPREAD_RAND_MOD_U) * ESP_SPLASH_SPREAD_RAND_STEP) - ESP_SPLASH_SPREAD_ANG_LO;
        esp_spawn_deferred(q, (s16)(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->dir_y.s - off), RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->parent_mtx.p, void), pos);
    }
    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->base_scale + r) | ESP_FX_WATER_SPLASH_BASE;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % ESP_SPLASH_SPREAD_RAND_MOD_U) * ESP_SPLASH_SPREAD_RAND_STEP) + ESP_SPLASH_SPREAD_ANG_HI;
        esp_spawn_deferred(q, (s16)(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->dir_y.s + off), RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, EspCmdSlot)->parent_mtx.p, void), pos);
    }

    {
        Re2EspWork *obj = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
        obj->cmd_id_1 = 0;
        obj->cmd_id = 0;
        obj->be_flg = 0;
    }
}

void esp_cmd_rand_keyframe_scale_vel(void) {

    esp_cmd_next_keyframe_rand();
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_x = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_x * RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale) / ESP_VEL_SCALE_NORM_DIV;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y * RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale) / ESP_VEL_SCALE_NORM_DIV;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_z = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_z * RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale) / ESP_VEL_SCALE_NORM_DIV;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_x = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_x * RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale) / ESP_VEL_SCALE_NORM_DIV;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y * RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale) / ESP_VEL_SCALE_NORM_DIV;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_z = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_z * RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale) / ESP_VEL_SCALE_NORM_DIV;
}

void esp_cmd_moth_dust_hit_check(void) {

    EspVec3i vec;
    EspVec3s sv;
    Re2Actor *hit;

    if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase == 3) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_x = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_x * ESP_MOTH_DUST_DECAY_X_PCT) / ESP_PCT_BASE;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_y = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_y * ESP_MOTH_DUST_DECAY_Y_PCT) / ESP_PCT_BASE;
        return;
    }
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_x = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_x * ESP_MOTH_DUST_EXPAND_X_PCT) / ESP_PCT_BASE;
    vec.vx = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->hit_x;
    vec.vy = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->hit_y;
    vec.vz = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->hit_z;
    hit = wpn_check_radius_hit_players(&vec, ESP_MOTH_DUST_HIT_RADIUS, 5);
    if (hit != NULL) {
        if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase == 0) {
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase |= S8_SIGN_BIT;
            vec.vx = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
            vec.vy = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
            vec.vz = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
            sndmgr_queue_sfx_3d(ESP_SFX_GAS_HIT, &vec);
            sv.vx = (s16)vec.vx - hit->pos_x.s.lo;
            sv.vy = (s16)vec.vy - hit->pos_y.s.lo;
            sv.vz = (s16)vec.vz - hit->pos_z.s.lo;
            esp_spawn_deferred(ESP_FX_MOTH_DUST_HIT, 0, hit->root_mtx, &sv);
        }
        {
            Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
            p->cmd_id_1 = 0;
            p->cmd_id = 0;
            p->be_flg = 0;
        }
        if (hit->id < ESP_PLAYER_ID_LIMIT) {
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(ESP_RUMBLE_ACID_DUR, ESP_RUMBLE_ACID_START, ESP_RUMBLE_ACID_END, 0);
        }
    }
}

void esp_cmd_moth_dust_settle(void) {

    Re2Vec v1;
    Re2Vec v2;

    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_x = FX_ONE;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_y = FX_ONE;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame = ESP_MOTH_DUST_SETTLE_FRAME;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->frame_wait = RE2_PTR(EspKeyframeEntry, RE2_PTR_ADDR(RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->keyframe_tbl, EspKeyframeEntry)) + (u32)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame << 3))->duration;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_x = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_x = 0;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y = 0;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id_1 = 0;
    switch (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase & BIT_MASK_7) {
    case ESP_MOTH_DUST_CENTER:
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase = 3;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->rot_z = 0;
        if (!(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase & S8_SIGN_BIT)) {
            v1.vx = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
            v1.vy = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
            v1.vz = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
            v2.vx = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->ofs_x;
            v2.vy = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->ofs_y;
            v2.vz = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->ofs_z;
            sndmgr_queue_sfx_3d(ESP_SFX_GAS_HIT, &v1);
            esp_spawn_deferred(ESP_FX_MOTH_DUST_SETTLE, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
        }
        break;
    case ESP_MOTH_DUST_LEFT:
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase = 3;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->rot_x = ANGLE_90;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->rot_y = ANGLE_180;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->rot_z = 0;
        break;
    case ESP_MOTH_DUST_RIGHT:
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase = 3;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->rot_x = ANGLE_270;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->rot_y = ANGLE_180;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->rot_z = 0;
        break;
    }
}

void esp_cmd_spawn_dual_wing_dust(void) {

    u32 idx_left;
    u32 idx_right;
    Re2EspWork *slot;

    esp_cmd_next_keyframe();
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->rot_y = ANGLE_180;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->rot_z = ESP_WING_DUST_CENTER_ROT_Z;
    idx_left = esp_spawn_deferred(
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->bank_id << 24) |
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_id_flags << 16) |
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale,
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y,
        RE2_PTR(void, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->parent_mtx),
        &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->local_x) & BYTE_MASK;
    if (idx_left < ESP_INVALID_SLOT_U) {
        slot = &((Re2EspWork *)g_esp_slot_pool)[idx_left];
        slot->cmd_id = 1;
        slot->sub_phase = ESP_MOTH_DUST_LEFT;
        slot->rot_x = ANGLE_90;
        slot->rot_y = ESP_WING_DUST_LEFT_ROT_Y;
        slot->rot_z = ESP_WING_DUST_SIDE_ROT_Z;
    }
    idx_right = esp_spawn_deferred(
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->bank_id << 24) |
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_id_flags << 16) |
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale,
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y,
        RE2_PTR(void, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->parent_mtx),
        &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->local_x) & BYTE_MASK;
    if (idx_right < ESP_INVALID_SLOT_U) {
        slot = &((Re2EspWork *)g_esp_slot_pool)[idx_right];
        slot->cmd_id = 1;
        slot->sub_phase = ESP_MOTH_DUST_RIGHT;
        slot->rot_x = ANGLE_270;
        slot->rot_y = ESP_WING_DUST_RIGHT_ROT_Y;
        slot->rot_z = ESP_WING_DUST_SIDE_ROT_Z;
    }
}
