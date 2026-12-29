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
    void *parent_mtx;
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
    void *parent_mtx;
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
    s16 pos_x; s16 pos_y; s16 pos_z; u8 pad3A[0x36]; EspAnimSeqEntry *anim_seq_tbl;
} EspDropletSplashSlot;

extern s32 k_gte_identity_mtx;
extern void *g_esp_cur_slot;

extern u8 actor_rand_u8(void);
extern s32 aot_get_water_height_at(s32, s32);
extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
extern void esp_spawn_deferred(u32, s16, void *, void *);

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

    st = ((EspWaterGeyserSlot *)g_esp_cur_slot)->step;
    flags = ((EspWaterGeyserSlot *)g_esp_cur_slot)->spawn_flags & ESP_GEYSER_FLAGS_MASK;
    switch (st) {
    case ESP_GEYSER_STEP_RISE_BASE:
        {
            EspWaterGeyserSlot *p = (EspWaterGeyserSlot *)g_esp_cur_slot;
            p->step = ESP_GEYSER_STEP_RISE_MID;
            p->slot_flags = ESP_GEYSER_SLOT_FLAGS;
        }
        ((EspWaterGeyserSlot *)g_esp_cur_slot)->saved_pos_y = ((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_y;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | ((((EspWaterGeyserSlot *)g_esp_cur_slot)->scale * 180) / ESP_SCALE_PCT_DIV), ((EspWaterGeyserSlot *)g_esp_cur_slot)->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, ((EspWaterGeyserSlot *)g_esp_cur_slot)->parent_mtx, &((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_x);
        ((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_y -= (((EspWaterGeyserSlot *)g_esp_cur_slot)->scale * 300) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | ((((EspWaterGeyserSlot *)g_esp_cur_slot)->scale * 150) / ESP_SCALE_PCT_DIV), ((EspWaterGeyserSlot *)g_esp_cur_slot)->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, ((EspWaterGeyserSlot *)g_esp_cur_slot)->parent_mtx, &((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_x);
        ((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_y -= (((EspWaterGeyserSlot *)g_esp_cur_slot)->scale * 290) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | ((((EspWaterGeyserSlot *)g_esp_cur_slot)->scale * 120) / ESP_SCALE_PCT_DIV), ((EspWaterGeyserSlot *)g_esp_cur_slot)->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, ((EspWaterGeyserSlot *)g_esp_cur_slot)->parent_mtx, &((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_x);
        break;
    case ESP_GEYSER_STEP_RISE_MID:
        ((EspWaterGeyserSlot *)g_esp_cur_slot)->step = ESP_GEYSER_STEP_PEAK;
        ((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_y -= (((EspWaterGeyserSlot *)g_esp_cur_slot)->scale * 260) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | ((((EspWaterGeyserSlot *)g_esp_cur_slot)->scale * 115) / ESP_SCALE_PCT_DIV), ((EspWaterGeyserSlot *)g_esp_cur_slot)->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, ((EspWaterGeyserSlot *)g_esp_cur_slot)->parent_mtx, &((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_x);
        ((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_y -= (((EspWaterGeyserSlot *)g_esp_cur_slot)->scale * 230) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | ((EspWaterGeyserSlot *)g_esp_cur_slot)->scale, ((EspWaterGeyserSlot *)g_esp_cur_slot)->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, ((EspWaterGeyserSlot *)g_esp_cur_slot)->parent_mtx, &((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_x);
        break;
    case ESP_GEYSER_STEP_PEAK:
        ((EspWaterGeyserSlot *)g_esp_cur_slot)->step = ESP_GEYSER_STEP_FALL_MID;
        ((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_y -= (((EspWaterGeyserSlot *)g_esp_cur_slot)->scale * 190) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | ((((EspWaterGeyserSlot *)g_esp_cur_slot)->scale * 90) / ESP_SCALE_PCT_DIV), ((EspWaterGeyserSlot *)g_esp_cur_slot)->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, ((EspWaterGeyserSlot *)g_esp_cur_slot)->parent_mtx, &((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_x);
        break;
    case ESP_GEYSER_STEP_FALL_MID:
        ((EspWaterGeyserSlot *)g_esp_cur_slot)->step = ESP_GEYSER_STEP_FALL_BASE_END;
        ((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_y += (((EspWaterGeyserSlot *)g_esp_cur_slot)->scale * 190) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | ((((EspWaterGeyserSlot *)g_esp_cur_slot)->scale * 90) / ESP_SCALE_PCT_DIV), ((EspWaterGeyserSlot *)g_esp_cur_slot)->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, ((EspWaterGeyserSlot *)g_esp_cur_slot)->parent_mtx, &((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_x);
        ((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_y += (((EspWaterGeyserSlot *)g_esp_cur_slot)->scale * 230) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | ((((EspWaterGeyserSlot *)g_esp_cur_slot)->scale * 105) / ESP_SCALE_PCT_DIV), ((EspWaterGeyserSlot *)g_esp_cur_slot)->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, ((EspWaterGeyserSlot *)g_esp_cur_slot)->parent_mtx, &((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_x);
        break;
    case ESP_GEYSER_STEP_FALL_BASE_END:
        ((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_y += (((EspWaterGeyserSlot *)g_esp_cur_slot)->scale * 260) / FX_ONE;
        esp_spawn_deferred(((flags + 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | ((((EspWaterGeyserSlot *)g_esp_cur_slot)->scale * 110) / ESP_SCALE_PCT_DIV), ((EspWaterGeyserSlot *)g_esp_cur_slot)->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, ((EspWaterGeyserSlot *)g_esp_cur_slot)->parent_mtx, &((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_x);
        ((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_y += (((EspWaterGeyserSlot *)g_esp_cur_slot)->scale * 290) / FX_ONE;
        esp_spawn_deferred(((flags + 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | ((((EspWaterGeyserSlot *)g_esp_cur_slot)->scale * 140) / ESP_SCALE_PCT_DIV), ((EspWaterGeyserSlot *)g_esp_cur_slot)->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, ((EspWaterGeyserSlot *)g_esp_cur_slot)->parent_mtx, &((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_x);
        ((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_y += (((EspWaterGeyserSlot *)g_esp_cur_slot)->scale * 300) / FX_ONE;
        esp_spawn_deferred(((flags + 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | ((((EspWaterGeyserSlot *)g_esp_cur_slot)->scale * 170) / ESP_SCALE_PCT_DIV), ((EspWaterGeyserSlot *)g_esp_cur_slot)->yaw_angle + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, ((EspWaterGeyserSlot *)g_esp_cur_slot)->parent_mtx, &((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_x);
        esp_spawn_deferred(((flags + 4) << 16) | ESP_CMD_WATER_GEYSER_BASE | ((EspWaterGeyserSlot *)g_esp_cur_slot)->scale, ((EspWaterGeyserSlot *)g_esp_cur_slot)->yaw_angle, ((EspWaterGeyserSlot *)g_esp_cur_slot)->parent_mtx, &((EspWaterGeyserSlot *)g_esp_cur_slot)->pos_x);
        {
            EspWaterGeyserSlot *p = (EspWaterGeyserSlot *)g_esp_cur_slot;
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

    water_y = aot_get_water_height_at(((EspWaterHitRingSlot *)g_esp_cur_slot)->pos_x, ((EspWaterHitRingSlot *)g_esp_cur_slot)->pos_z);
    if ((water_y != 0) && (water_y < ((EspWaterHitRingSlot *)g_esp_cur_slot)->pos_y)) {
        esp_spawn_deferred(((EspWaterHitRingSlot *)g_esp_cur_slot)->scale | ESP_CMD_WATER_HIT_RING, ((EspWaterHitRingSlot *)g_esp_cur_slot)->yaw_angle, &k_gte_identity_mtx, &((EspWaterHitRingSlot *)g_esp_cur_slot)->pos_x);
    }
    p = (EspWaterHitRingSlot *)g_esp_cur_slot;
    p->cmd_id = 0;
    p->active = 0;
    p->slot_flags = 0;
}

void esp_cmd_spawn_ripple_and_kill(void) {
    EspWaterRippleSlot *p = (EspWaterRippleSlot *)g_esp_cur_slot;
    p->cmd_id = 0;
    p->active = 0;
    p->slot_flags = 0;
    esp_spawn_deferred(((EspWaterRippleSlot *)g_esp_cur_slot)->scale | ESP_CMD_WATER_RIPPLE, 0, &k_gte_identity_mtx, &((EspWaterRippleSlot *)g_esp_cur_slot)->pos_x);
}

void esp_cmd_periodic_droplet_emit(void) {
    if (!(((EspPeriodicDropletSlot *)g_esp_cur_slot)->emit_timer & 3)) {
        esp_spawn_deferred(((EspPeriodicDropletSlot *)g_esp_cur_slot)->scale | ESP_CMD_PERIODIC_DROPLET, ((EspPeriodicDropletSlot *)g_esp_cur_slot)->yaw_angle, &k_gte_identity_mtx, &((EspPeriodicDropletSlot *)g_esp_cur_slot)->pos_x);
    }
    ((EspPeriodicDropletSlot *)g_esp_cur_slot)->emit_timer = (u16)(((EspPeriodicDropletSlot *)g_esp_cur_slot)->emit_timer + 1);
}

void esp_cmd_spark_burst_sequence(void) {
    EspSparkBurstSlot *p;
    switch (((EspSparkBurstSlot *)g_esp_cur_slot)->step) {
    case ESP_SPARK_STEP_INIT_SINGLE:
        esp_spawn_deferred(((EspSparkBurstSlot *)g_esp_cur_slot)->scale | ESP_CMD_SPARK_BURST, ((EspSparkBurstSlot *)g_esp_cur_slot)->yaw_angle + (u8)(actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, ((EspSparkBurstSlot *)g_esp_cur_slot)->parent_mtx, &((EspSparkBurstSlot *)g_esp_cur_slot)->pos_vec);
        break;
    case ESP_SPARK_STEP_DOUBLE_A:
    case ESP_SPARK_STEP_DOUBLE_B:
        esp_spawn_deferred(((EspSparkBurstSlot *)g_esp_cur_slot)->scale | ESP_CMD_SPARK_BURST, ((EspSparkBurstSlot *)g_esp_cur_slot)->yaw_angle + (u8)(actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, ((EspSparkBurstSlot *)g_esp_cur_slot)->parent_mtx, &((EspSparkBurstSlot *)g_esp_cur_slot)->pos_vec);
        esp_spawn_deferred(((EspSparkBurstSlot *)g_esp_cur_slot)->scale | ESP_CMD_SPARK_BURST, ((EspSparkBurstSlot *)g_esp_cur_slot)->yaw_angle + (u8)(actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, ((EspSparkBurstSlot *)g_esp_cur_slot)->parent_mtx, &((EspSparkBurstSlot *)g_esp_cur_slot)->pos_vec);
        break;
    case ESP_SPARK_STEP_WAIT_A:
    case ESP_SPARK_STEP_WAIT_B:
    case ESP_SPARK_STEP_WAIT_C:
        break;
    case ESP_SPARK_STEP_FINAL_END:
        esp_spawn_deferred(((EspSparkBurstSlot *)g_esp_cur_slot)->scale | ESP_CMD_SPARK_BURST, ((EspSparkBurstSlot *)g_esp_cur_slot)->yaw_angle + (u8)(actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, ((EspSparkBurstSlot *)g_esp_cur_slot)->parent_mtx, &((EspSparkBurstSlot *)g_esp_cur_slot)->pos_vec);
        p = (EspSparkBurstSlot *)g_esp_cur_slot;
        p->cmd_id = 0;
        p->active = 0;
        p->slot_flags = 0;
        break;
    }
    ((EspSparkBurstSlot *)g_esp_cur_slot)->step++;
}

void esp_cmd_droplet_floor_splash(void) {
    s32 query_pos[3];
    s32 surface_y;
    u8 *tab;
    surface_y = aot_get_water_height_at(((EspDropletSplashSlot *)g_esp_cur_slot)->pos_x, ((EspDropletSplashSlot *)g_esp_cur_slot)->pos_z);
    if (surface_y != 0 && surface_y < ((EspDropletSplashSlot *)g_esp_cur_slot)->pos_y) {
        EspDropletSplashSlot *p1, *p2;
        u32 off;
        ((EspDropletSplashSlot *)g_esp_cur_slot)->anim_frame = ESP_DROPLET_SPLASH_FRAME;
        off = ((EspDropletSplashSlot *)g_esp_cur_slot)->anim_frame * 8;
        tab = (u8 *)((EspDropletSplashSlot *)g_esp_cur_slot)->anim_seq_tbl;
        tab += off;
        ((EspDropletSplashSlot *)g_esp_cur_slot)->anim_timer = tab[2];
        p1 = (EspDropletSplashSlot *)g_esp_cur_slot; p1->cmd_id = 0; p1->active = 0;
        p2 = (EspDropletSplashSlot *)g_esp_cur_slot; p2->vel_flag = 0; p2->vel_y = 0;
        ((EspDropletSplashSlot *)g_esp_cur_slot)->pos_y = surface_y;
        return;
    }
    query_pos[0] = ((EspDropletSplashSlot *)g_esp_cur_slot)->pos_x;
    query_pos[1] = ((EspDropletSplashSlot *)g_esp_cur_slot)->pos_y;
    query_pos[2] = ((EspDropletSplashSlot *)g_esp_cur_slot)->pos_z;
    surface_y = sca_query_floor_ceil_y(query_pos, 2, ESP_FLOOR_QUERY_RANGE, 1);
    if (surface_y < ((EspDropletSplashSlot *)g_esp_cur_slot)->pos_y) {
        EspDropletSplashSlot *p1, *p2;
        u32 off;
        ((EspDropletSplashSlot *)g_esp_cur_slot)->anim_frame = ESP_DROPLET_SPLASH_FRAME;
        off = ((EspDropletSplashSlot *)g_esp_cur_slot)->anim_frame * 8;
        tab = (u8 *)((EspDropletSplashSlot *)g_esp_cur_slot)->anim_seq_tbl;
        tab += off;
        ((EspDropletSplashSlot *)g_esp_cur_slot)->anim_timer = tab[2];
        p1 = (EspDropletSplashSlot *)g_esp_cur_slot; p1->cmd_id = 0; p1->active = 0;
        p2 = (EspDropletSplashSlot *)g_esp_cur_slot; p2->vel_flag = 0; p2->vel_y = 0;
        ((EspDropletSplashSlot *)g_esp_cur_slot)->pos_y = surface_y;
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
