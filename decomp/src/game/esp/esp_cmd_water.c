/* game/esp/esp_cmd_water.c (14 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

#define ESP_GEYSER_FLAGS_MASK     0xF8
#define ESP_GEYSER_SLOT_FLAGS     0x8002
#define ESP_CMD_WATER_GEYSER_BASE 0x1A000000
#define ESP_CMD_WATER_HIT_RING    0x1A050000
#define ESP_CMD_WATER_RIPPLE      0x14000000
#define ESP_CMD_PERIODIC_DROPLET  0x1C020000
#define ESP_CMD_SPARK_BURST       0x02060000
#define ESP_FLOOR_QUERY_RANGE     0x2000
#define ESP_DROPLET_SPLASH_FRAME  8
#define ESP_RAND_YAW_MOD          30
#define ESP_RAND_YAW_STEP         400
#define ESP_SCALE_PCT_DIV         100
#define ESP_GEYSER_DY_BASE        300
#define ESP_GEYSER_DY_LOW         290
#define ESP_GEYSER_DY_MID         260
#define ESP_GEYSER_DY_HIGH        230
#define ESP_GEYSER_DY_PEAK        190
#define ESP_GEYSER_RISE_PCT_0     180
#define ESP_GEYSER_RISE_PCT_1     150
#define ESP_GEYSER_RISE_PCT_2     120
#define ESP_GEYSER_RISE_PCT_3     115
#define ESP_GEYSER_PEAK_PCT       90
#define ESP_GEYSER_FALL_PCT_1     105
#define ESP_GEYSER_FALL_PCT_2     110
#define ESP_GEYSER_FALL_PCT_3     140
#define ESP_GEYSER_FALL_PCT_4     170

typedef struct {
    s8 active;
    s8 cmd_id;
    u8 step;
    u8 pad03[0xF];
    u16 saved_pos_y;
    u8 pad14[4];
    u16 slot_flags;
    u8 pad1A[4];
    u8 spawn_flags;
    u8 pad1F[3];
    u16 yaw_angle;
    u8 pad24[8];
    s16 pos_x;
    u16 pos_y;
    u8 pad30[0xA];
    u16 scale;
    u8 pad3C[0x30];
    F5_PTR_CELL(void) parent_mtx;
} EspWaterGeyserSlot;
typedef struct {
    s8 active;
    s8 cmd_id;
    u8 step;
    u8 sub_id;
    u8 pad4[0x14];
    s16 slot_flags;
    u8 pad1A[8];
    s16 yaw_angle;
    u8 pad24[0x10];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u16 scale;
} EspWaterHitRingSlot;
typedef struct {
    u8 active;
    u8 cmd_id;
    u8 pad02[0x16];
    s16 slot_flags;
    u8 pad1a[0x1a];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u16 scale;
} EspWaterRippleSlot;
typedef struct {
    u8 active;
    u8 cmd_id;
    u8 step;
    u8 pad3[0x15];
    s16 slot_flags;
    u8 pad1A[8];
    u16 yaw_angle;
    u8 pad24[8];
    u8 pos_vec[0xE];
    u16 scale;
    u8 pad3C[0x30];
    F5_PTR_CELL(void) parent_mtx;
} EspSparkBurstSlot;
typedef struct {
    u8 pad00[0x12];
    u16 emit_timer;
    u8 pad14[0xE];
    s16 yaw_angle;
    u8 pad24[8];
    s16 pos_x;
    u8 pad2E[0xC];
    u16 scale;
} EspPeriodicDropletSlot;
typedef struct { u8 pad_0[2]; u8 frame_duration; u8 pad_end[5]; } EspAnimSeqEntry;
typedef struct {
    u8 active; u8 cmd_id; u8 pad2[7]; s8 vel_flag; u8 padA[4]; s16 vel_y;
    u8 pad10[0x10]; u8 anim_timer; u8 anim_frame; u8 pad22[0x12];
    s16 pos_x; s16 pos_y; s16 pos_z; u8 pad3A[0x36]; F5_PTR_CELL(EspAnimSeqEntry) anim_seq_tbl;
} EspDropletSplashSlot;

extern s32 k_gte_identity_mtx;
extern F5_PTR_CELL(void) g_esp_cur_slot;

extern u8 actor_rand_u8(void);
extern s32 aot_get_water_height_at(s32, s32);
extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
extern s32 esp_spawn_deferred(u32, s16, void *, void *);

enum EspWaterGeyserStep {
    ESP_GEYSER_STEP_RISE_BASE     = 0,
    ESP_GEYSER_STEP_RISE_MID      = 1,
    ESP_GEYSER_STEP_PEAK          = 2,
    ESP_GEYSER_STEP_FALL_MID      = 3,
    ESP_GEYSER_STEP_FALL_BASE_END = 4
};

enum EspSparkBurstStep {
    ESP_SPARK_STEP_INIT_SINGLE = 0,
    ESP_SPARK_STEP_DOUBLE_A    = 1,
    ESP_SPARK_STEP_WAIT_A      = 2,
    ESP_SPARK_STEP_DOUBLE_B    = 3,
    ESP_SPARK_STEP_WAIT_B      = 4,
    ESP_SPARK_STEP_WAIT_C      = 5,
    ESP_SPARK_STEP_FINAL_END   = 6
};

void esp_cmd_water_geyser_sequence(void) {
    u8 st;
    u8 flags;

    st = (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->step;
    flags = (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->spawn_flags & ESP_GEYSER_FLAGS_MASK;
    switch (st) {
    case ESP_GEYSER_STEP_RISE_BASE:
        {
            EspWaterGeyserSlot *p = F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot);
            p->step = ESP_GEYSER_STEP_RISE_MID;
            p->slot_flags = ESP_GEYSER_SLOT_FLAGS;
        }
        (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->saved_pos_y = (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_y;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale * ESP_GEYSER_RISE_PCT_0) / ESP_SCALE_PCT_DIV), (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, F5_PTR_GET((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->parent_mtx, void), &(F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_x);
        (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_y -= ((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale * ESP_GEYSER_DY_BASE) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale * ESP_GEYSER_RISE_PCT_1) / ESP_SCALE_PCT_DIV), (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, F5_PTR_GET((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->parent_mtx, void), &(F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_x);
        (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_y -= ((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale * ESP_GEYSER_DY_LOW) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale * ESP_GEYSER_RISE_PCT_2) / ESP_SCALE_PCT_DIV), (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, F5_PTR_GET((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->parent_mtx, void), &(F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_x);
        break;
    case ESP_GEYSER_STEP_RISE_MID:
        (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->step = ESP_GEYSER_STEP_PEAK;
        (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_y -= ((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale * ESP_GEYSER_DY_MID) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale * ESP_GEYSER_RISE_PCT_3) / ESP_SCALE_PCT_DIV), (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, F5_PTR_GET((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->parent_mtx, void), &(F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_x);
        (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_y -= ((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale * ESP_GEYSER_DY_HIGH) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale, (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, F5_PTR_GET((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->parent_mtx, void), &(F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_x);
        break;
    case ESP_GEYSER_STEP_PEAK:
        (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->step = ESP_GEYSER_STEP_FALL_MID;
        (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_y -= ((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale * ESP_GEYSER_DY_PEAK) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale * ESP_GEYSER_PEAK_PCT) / ESP_SCALE_PCT_DIV), (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, F5_PTR_GET((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->parent_mtx, void), &(F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_x);
        break;
    case ESP_GEYSER_STEP_FALL_MID:
        (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->step = ESP_GEYSER_STEP_FALL_BASE_END;
        (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_y += ((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale * ESP_GEYSER_DY_PEAK) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale * ESP_GEYSER_PEAK_PCT) / ESP_SCALE_PCT_DIV), (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, F5_PTR_GET((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->parent_mtx, void), &(F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_x);
        (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_y += ((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale * ESP_GEYSER_DY_HIGH) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale * ESP_GEYSER_FALL_PCT_1) / ESP_SCALE_PCT_DIV), (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, F5_PTR_GET((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->parent_mtx, void), &(F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_x);
        break;
    case ESP_GEYSER_STEP_FALL_BASE_END:
        (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_y += ((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale * ESP_GEYSER_DY_MID) / FX_ONE;
        esp_spawn_deferred(((flags + 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale * ESP_GEYSER_FALL_PCT_2) / ESP_SCALE_PCT_DIV), (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, F5_PTR_GET((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->parent_mtx, void), &(F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_x);
        (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_y += ((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale * ESP_GEYSER_DY_LOW) / FX_ONE;
        esp_spawn_deferred(((flags + 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale * ESP_GEYSER_FALL_PCT_3) / ESP_SCALE_PCT_DIV), (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, F5_PTR_GET((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->parent_mtx, void), &(F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_x);
        (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_y += ((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale * ESP_GEYSER_DY_BASE) / FX_ONE;
        esp_spawn_deferred(((flags + 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale * ESP_GEYSER_FALL_PCT_4) / ESP_SCALE_PCT_DIV), (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, F5_PTR_GET((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->parent_mtx, void), &(F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_x);
        esp_spawn_deferred(((flags + 4) << 16) | ESP_CMD_WATER_GEYSER_BASE | (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->scale, (F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->yaw_angle, F5_PTR_GET((F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->parent_mtx, void), &(F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot))->pos_x);
        {
            EspWaterGeyserSlot *p = F5_PTR_GET(g_esp_cur_slot, EspWaterGeyserSlot);
            p->cmd_id = 0;
            p->active = 0;
            p->slot_flags = 0;
        }
        break;
    }
}

void esp_cmd_water_hit_ring_kill(void) {
    s32 water_y;
    EspWaterHitRingSlot *p;

    water_y = aot_get_water_height_at((F5_PTR_GET(g_esp_cur_slot, EspWaterHitRingSlot))->pos_x, (F5_PTR_GET(g_esp_cur_slot, EspWaterHitRingSlot))->pos_z);
    if ((water_y != 0) && (water_y < (F5_PTR_GET(g_esp_cur_slot, EspWaterHitRingSlot))->pos_y)) {
        esp_spawn_deferred((F5_PTR_GET(g_esp_cur_slot, EspWaterHitRingSlot))->scale | ESP_CMD_WATER_HIT_RING, (F5_PTR_GET(g_esp_cur_slot, EspWaterHitRingSlot))->yaw_angle, &k_gte_identity_mtx, &(F5_PTR_GET(g_esp_cur_slot, EspWaterHitRingSlot))->pos_x);
    }
    p = F5_PTR_GET(g_esp_cur_slot, EspWaterHitRingSlot);
    p->cmd_id = 0;
    p->active = 0;
    p->slot_flags = 0;
}

void esp_cmd_spawn_ripple_and_kill(void) {
    EspWaterRippleSlot *p = F5_PTR_GET(g_esp_cur_slot, EspWaterRippleSlot);
    p->cmd_id = 0;
    p->active = 0;
    p->slot_flags = 0;
    esp_spawn_deferred((F5_PTR_GET(g_esp_cur_slot, EspWaterRippleSlot))->scale | ESP_CMD_WATER_RIPPLE, 0, &k_gte_identity_mtx, &(F5_PTR_GET(g_esp_cur_slot, EspWaterRippleSlot))->pos_x);
}

void esp_cmd_periodic_droplet_emit(void) {
    if (!((F5_PTR_GET(g_esp_cur_slot, EspPeriodicDropletSlot))->emit_timer & 3)) {
        esp_spawn_deferred((F5_PTR_GET(g_esp_cur_slot, EspPeriodicDropletSlot))->scale | ESP_CMD_PERIODIC_DROPLET, (F5_PTR_GET(g_esp_cur_slot, EspPeriodicDropletSlot))->yaw_angle, &k_gte_identity_mtx, &(F5_PTR_GET(g_esp_cur_slot, EspPeriodicDropletSlot))->pos_x);
    }
    (F5_PTR_GET(g_esp_cur_slot, EspPeriodicDropletSlot))->emit_timer = (u16)((F5_PTR_GET(g_esp_cur_slot, EspPeriodicDropletSlot))->emit_timer + 1);
}

void esp_cmd_spark_burst_sequence(void) {
    EspSparkBurstSlot *p;
    switch ((F5_PTR_GET(g_esp_cur_slot, EspSparkBurstSlot))->step) {
    case ESP_SPARK_STEP_INIT_SINGLE:
        esp_spawn_deferred((F5_PTR_GET(g_esp_cur_slot, EspSparkBurstSlot))->scale | ESP_CMD_SPARK_BURST, (F5_PTR_GET(g_esp_cur_slot, EspSparkBurstSlot))->yaw_angle + (u8)(actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, F5_PTR_GET((F5_PTR_GET(g_esp_cur_slot, EspSparkBurstSlot))->parent_mtx, void), &(F5_PTR_GET(g_esp_cur_slot, EspSparkBurstSlot))->pos_vec);
        break;
    case ESP_SPARK_STEP_DOUBLE_A:
    case ESP_SPARK_STEP_DOUBLE_B:
        esp_spawn_deferred((F5_PTR_GET(g_esp_cur_slot, EspSparkBurstSlot))->scale | ESP_CMD_SPARK_BURST, (F5_PTR_GET(g_esp_cur_slot, EspSparkBurstSlot))->yaw_angle + (u8)(actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, F5_PTR_GET((F5_PTR_GET(g_esp_cur_slot, EspSparkBurstSlot))->parent_mtx, void), &(F5_PTR_GET(g_esp_cur_slot, EspSparkBurstSlot))->pos_vec);
        esp_spawn_deferred((F5_PTR_GET(g_esp_cur_slot, EspSparkBurstSlot))->scale | ESP_CMD_SPARK_BURST, (F5_PTR_GET(g_esp_cur_slot, EspSparkBurstSlot))->yaw_angle + (u8)(actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, F5_PTR_GET((F5_PTR_GET(g_esp_cur_slot, EspSparkBurstSlot))->parent_mtx, void), &(F5_PTR_GET(g_esp_cur_slot, EspSparkBurstSlot))->pos_vec);
        break;
    case ESP_SPARK_STEP_WAIT_A:
    case ESP_SPARK_STEP_WAIT_B:
    case ESP_SPARK_STEP_WAIT_C:
        break;
    case ESP_SPARK_STEP_FINAL_END:
        esp_spawn_deferred((F5_PTR_GET(g_esp_cur_slot, EspSparkBurstSlot))->scale | ESP_CMD_SPARK_BURST, (F5_PTR_GET(g_esp_cur_slot, EspSparkBurstSlot))->yaw_angle + (u8)(actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, F5_PTR_GET((F5_PTR_GET(g_esp_cur_slot, EspSparkBurstSlot))->parent_mtx, void), &(F5_PTR_GET(g_esp_cur_slot, EspSparkBurstSlot))->pos_vec);
        p = F5_PTR_GET(g_esp_cur_slot, EspSparkBurstSlot);
        p->cmd_id = 0;
        p->active = 0;
        p->slot_flags = 0;
        break;
    }
    (F5_PTR_GET(g_esp_cur_slot, EspSparkBurstSlot))->step++;
}

void esp_cmd_droplet_floor_splash(void) {
    s32 query_pos[3];
    s32 surface_y;
    u8 *tab;
    surface_y = aot_get_water_height_at((F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot))->pos_x, (F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot))->pos_z);
    if (surface_y != 0 && surface_y < (F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot))->pos_y) {
        EspDropletSplashSlot *p1, *p2;
        u32 off;
        (F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot))->anim_frame = ESP_DROPLET_SPLASH_FRAME;
        off = (F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot))->anim_frame * 8;
        tab = (u8 *)F5_PTR_GET((F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot))->anim_seq_tbl, EspAnimSeqEntry);
        tab += off;
        (F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot))->anim_timer = tab[2];
        p1 = F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot); p1->cmd_id = 0; p1->active = 0;
        p2 = F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot); p2->vel_flag = 0; p2->vel_y = 0;
        (F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot))->pos_y = surface_y;
        return;
    }
    query_pos[0] = (F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot))->pos_x;
    query_pos[1] = (F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot))->pos_y;
    query_pos[2] = (F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot))->pos_z;
    surface_y = sca_query_floor_ceil_y(query_pos, 2, ESP_FLOOR_QUERY_RANGE, 1);
    if (surface_y < (F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot))->pos_y) {
        EspDropletSplashSlot *p1, *p2;
        u32 off;
        (F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot))->anim_frame = ESP_DROPLET_SPLASH_FRAME;
        off = (F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot))->anim_frame * 8;
        tab = (u8 *)F5_PTR_GET((F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot))->anim_seq_tbl, EspAnimSeqEntry);
        tab += off;
        (F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot))->anim_timer = tab[2];
        p1 = F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot); p1->cmd_id = 0; p1->active = 0;
        p2 = F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot); p2->vel_flag = 0; p2->vel_y = 0;
        (F5_PTR_GET(g_esp_cur_slot, EspDropletSplashSlot))->pos_y = surface_y;
    }
}

void esp_cmd_unused_slot_a(void) {

}

void esp_cmd_unused_slot_b(void) {

}

void esp_cmd_unused_slot_c(void) {

}

void esp_cmd_unused_slot_d(void) {

}

void esp_cmd_unused_slot_e(void) {

}

void esp_cmd_unused_slot_f(void) {

}

void esp_cmd_unused_slot_g(void) {

}

void esp_cmd_unused_slot_h(void) {

}
