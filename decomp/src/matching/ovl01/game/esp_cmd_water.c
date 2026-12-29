/* Merged Pure-C TU: ovl01/game/ovl01_mod_108 (14 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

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
    s32 parent_mtx;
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
    s32 parent_mtx;
} EspSparkBurstSlot;
typedef struct { u8 pad_0[2]; u8 frame_duration; u8 pad_end[5]; } EspAnimSeqEntry;
typedef struct {
    u8 active; u8 cmd_id; u8 pad2[7]; s8 vel_flag; u8 padA[4]; s16 vel_y;
    u8 pad10[0x10]; u8 anim_timer; u8 anim_frame; u8 pad22[0x12];
    s16 pos_x; s16 pos_y; s16 pos_z; u8 pad3A[0x36]; EspAnimSeqEntry *anim_seq_tbl;
} EspDropletSplashSlot;

extern s32 k_gte_identity_mtx;

extern u8 actor_rand_u8(void);
extern s32 aot_get_water_height_at(s32, s32);
extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);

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
    extern void esp_spawn_deferred(u32, s16, s32, s16 *);
    extern EspWaterGeyserSlot *g_esp_cur_slot;

    u8 st;
    u8 flags;

    st = g_esp_cur_slot->step;
    flags = g_esp_cur_slot->spawn_flags & 0xF8;
    switch (st) {
    case ESP_GEYSER_STEP_RISE_BASE:
        {
            EspWaterGeyserSlot *p = g_esp_cur_slot;
            p->step = 1;
            p->slot_flags = 0x8002;
        }
        g_esp_cur_slot->saved_pos_y = g_esp_cur_slot->pos_y;
        esp_spawn_deferred(((flags | 1) << 16) | 0x1A000000 | ((g_esp_cur_slot->scale * 180) / 100), g_esp_cur_slot->yaw_angle + (actor_rand_u8() % 30) * 400, g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->pos_x);
        g_esp_cur_slot->pos_y -= (g_esp_cur_slot->scale * 300) / 4096;
        esp_spawn_deferred(((flags | 1) << 16) | 0x1A000000 | ((g_esp_cur_slot->scale * 150) / 100), g_esp_cur_slot->yaw_angle + (actor_rand_u8() % 30) * 400, g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->pos_x);
        g_esp_cur_slot->pos_y -= (g_esp_cur_slot->scale * 290) / 4096;
        esp_spawn_deferred(((flags | 1) << 16) | 0x1A000000 | ((g_esp_cur_slot->scale * 120) / 100), g_esp_cur_slot->yaw_angle + (actor_rand_u8() % 30) * 400, g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->pos_x);
        break;
    case ESP_GEYSER_STEP_RISE_MID:
        g_esp_cur_slot->step = 2;
        g_esp_cur_slot->pos_y -= (g_esp_cur_slot->scale * 260) / 4096;
        esp_spawn_deferred(((flags | 1) << 16) | 0x1A000000 | ((g_esp_cur_slot->scale * 115) / 100), g_esp_cur_slot->yaw_angle + (actor_rand_u8() % 30) * 400, g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->pos_x);
        g_esp_cur_slot->pos_y -= (g_esp_cur_slot->scale * 230) / 4096;
        esp_spawn_deferred(((flags | 1) << 16) | 0x1A000000 | g_esp_cur_slot->scale, g_esp_cur_slot->yaw_angle + (actor_rand_u8() % 30) * 400, g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->pos_x);
        break;
    case ESP_GEYSER_STEP_PEAK:
        g_esp_cur_slot->step = 3;
        g_esp_cur_slot->pos_y -= (g_esp_cur_slot->scale * 190) / 4096;
        esp_spawn_deferred(((flags | 1) << 16) | 0x1A000000 | ((g_esp_cur_slot->scale * 90) / 100), g_esp_cur_slot->yaw_angle + (actor_rand_u8() % 30) * 400, g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->pos_x);
        break;
    case ESP_GEYSER_STEP_FALL_MID:
        g_esp_cur_slot->step = 4;
        g_esp_cur_slot->pos_y += (g_esp_cur_slot->scale * 190) / 4096;
        esp_spawn_deferred(((flags | 1) << 16) | 0x1A000000 | ((g_esp_cur_slot->scale * 90) / 100), g_esp_cur_slot->yaw_angle + (actor_rand_u8() % 30) * 400, g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->pos_x);
        g_esp_cur_slot->pos_y += (g_esp_cur_slot->scale * 230) / 4096;
        esp_spawn_deferred(((flags | 1) << 16) | 0x1A000000 | ((g_esp_cur_slot->scale * 105) / 100), g_esp_cur_slot->yaw_angle + (actor_rand_u8() % 30) * 400, g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->pos_x);
        break;
    case ESP_GEYSER_STEP_FALL_BASE_END:
        g_esp_cur_slot->pos_y += (g_esp_cur_slot->scale * 260) / 4096;
        esp_spawn_deferred(((flags + 1) << 16) | 0x1A000000 | ((g_esp_cur_slot->scale * 110) / 100), g_esp_cur_slot->yaw_angle + (actor_rand_u8() % 30) * 400, g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->pos_x);
        g_esp_cur_slot->pos_y += (g_esp_cur_slot->scale * 290) / 4096;
        esp_spawn_deferred(((flags + 1) << 16) | 0x1A000000 | ((g_esp_cur_slot->scale * 140) / 100), g_esp_cur_slot->yaw_angle + (actor_rand_u8() % 30) * 400, g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->pos_x);
        g_esp_cur_slot->pos_y += (g_esp_cur_slot->scale * 300) / 4096;
        esp_spawn_deferred(((flags + 1) << 16) | 0x1A000000 | ((g_esp_cur_slot->scale * 170) / 100), g_esp_cur_slot->yaw_angle + (actor_rand_u8() % 30) * 400, g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->pos_x);
        esp_spawn_deferred(((flags + 4) << 16) | 0x1A000000 | g_esp_cur_slot->scale, g_esp_cur_slot->yaw_angle, g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->pos_x);
        {
            EspWaterGeyserSlot *p = g_esp_cur_slot;
            p->cmd_id = 0;
            p->active = 0;
            p->slot_flags = 0;
        }
        break;
    }
}

void esp_cmd_water_hit_ring_kill(void) {
    extern void esp_spawn_deferred(u32, s32, void *, s16 *);
    extern EspWaterHitRingSlot *g_esp_cur_slot;

    s32 temp_v0;
    EspWaterHitRingSlot *p;

    temp_v0 = aot_get_water_height_at(g_esp_cur_slot->pos_x, g_esp_cur_slot->pos_z);
    if ((temp_v0 != 0) && (temp_v0 < g_esp_cur_slot->pos_y)) {
        esp_spawn_deferred(g_esp_cur_slot->scale | 0x1A050000, g_esp_cur_slot->yaw_angle, &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
    }
    p = g_esp_cur_slot;
    p->cmd_id = 0;
    p->active = 0;
    p->slot_flags = 0;
}

void esp_cmd_spawn_ripple_and_kill(void) {
    extern s32 esp_spawn_deferred();
    extern EspWaterRippleSlot *g_esp_cur_slot;

    EspWaterRippleSlot *p = g_esp_cur_slot;
    p->cmd_id = 0;
    p->active = 0;
    p->slot_flags = 0;
    esp_spawn_deferred(g_esp_cur_slot->scale | 0x14000000, 0, &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
}

void esp_cmd_periodic_droplet_emit(void) {
    extern s32 esp_spawn_deferred();
    extern s32 g_esp_cur_slot;

    if (!((*(u16 *)((s8 *)(g_esp_cur_slot) + (0x12))) & 3)) {
        esp_spawn_deferred((*(u16 *)((s8 *)(g_esp_cur_slot) + (0x3A))) | 0x1C020000, (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x22))), &k_gte_identity_mtx, g_esp_cur_slot + 0x2C);
    }
    (*(u16 *)((s8 *)(g_esp_cur_slot) + (0x12))) = (u16) ((*(u16 *)((s8 *)(g_esp_cur_slot) + (0x12))) + 1);
}

void esp_cmd_spark_burst_sequence(void) {
    extern void esp_spawn_deferred(s32, s16, s32, void *);
    extern EspSparkBurstSlot *g_esp_cur_slot;

    EspSparkBurstSlot *p;
    switch (g_esp_cur_slot->step) {
    case ESP_SPARK_STEP_INIT_SINGLE:
        esp_spawn_deferred(g_esp_cur_slot->scale | 0x02060000, g_esp_cur_slot->yaw_angle + (u8)(actor_rand_u8() % 30) * 400, g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->pos_vec);
        break;
    case ESP_SPARK_STEP_DOUBLE_A:
    case ESP_SPARK_STEP_DOUBLE_B:
        esp_spawn_deferred(g_esp_cur_slot->scale | 0x02060000, g_esp_cur_slot->yaw_angle + (u8)(actor_rand_u8() % 30) * 400, g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->pos_vec);
        esp_spawn_deferred(g_esp_cur_slot->scale | 0x02060000, g_esp_cur_slot->yaw_angle + (u8)(actor_rand_u8() % 30) * 400, g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->pos_vec);
        break;
    case ESP_SPARK_STEP_WAIT_A:
    case ESP_SPARK_STEP_WAIT_B:
    case ESP_SPARK_STEP_WAIT_C:
        break;
    case ESP_SPARK_STEP_FINAL_END:
        esp_spawn_deferred(g_esp_cur_slot->scale | 0x02060000, g_esp_cur_slot->yaw_angle + (u8)(actor_rand_u8() % 30) * 400, g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->pos_vec);
        p = g_esp_cur_slot;
        p->cmd_id = 0;
        p->active = 0;
        p->slot_flags = 0;
        break;
    }
    g_esp_cur_slot->step++;
}

void esp_cmd_droplet_floor_splash(void) {
    extern EspDropletSplashSlot *g_esp_cur_slot;

    s32 sp10[3];
    s32 var_a1;
    u8 *tab;
    var_a1 = aot_get_water_height_at(g_esp_cur_slot->pos_x, g_esp_cur_slot->pos_z);
    if (var_a1 != 0 && var_a1 < g_esp_cur_slot->pos_y) {
        EspDropletSplashSlot *p1, *p2;
        u32 off;
        g_esp_cur_slot->anim_frame = 8;
        off = g_esp_cur_slot->anim_frame * 8;
        tab = (u8 *)g_esp_cur_slot->anim_seq_tbl;
        tab += off;
        g_esp_cur_slot->anim_timer = tab[2];
        p1 = g_esp_cur_slot; p1->cmd_id = 0; p1->active = 0;
        p2 = g_esp_cur_slot; p2->vel_flag = 0; p2->vel_y = 0;
        g_esp_cur_slot->pos_y = var_a1;
        return;
    }
    sp10[0] = g_esp_cur_slot->pos_x;
    sp10[1] = g_esp_cur_slot->pos_y;
    sp10[2] = g_esp_cur_slot->pos_z;
    var_a1 = sca_query_floor_ceil_y(sp10, 2, 0x2000, 1);
    if (var_a1 < g_esp_cur_slot->pos_y) {
        EspDropletSplashSlot *p1, *p2;
        u32 off;
        g_esp_cur_slot->anim_frame = 8;
        off = g_esp_cur_slot->anim_frame * 8;
        tab = (u8 *)g_esp_cur_slot->anim_seq_tbl;
        tab += off;
        g_esp_cur_slot->anim_timer = tab[2];
        p1 = g_esp_cur_slot; p1->cmd_id = 0; p1->active = 0;
        p2 = g_esp_cur_slot; p2->vel_flag = 0; p2->vel_y = 0;
        g_esp_cur_slot->pos_y = var_a1;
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
