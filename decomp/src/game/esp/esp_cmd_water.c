/* game/esp/esp_cmd_water.c (14 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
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

extern s32 k_gte_identity_mtx;
extern RE2_PTR_CELL(void) g_esp_cur_slot;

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

    st = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->sub_cmd_hit;
    flags = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->sub_id_flags & ESP_GEYSER_FLAGS_MASK;
    switch (st) {
    case ESP_GEYSER_STEP_RISE_BASE:
        {
            Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
            p->sub_cmd_hit = ESP_GEYSER_STEP_RISE_MID;
            p->be_flg = ESP_GEYSER_SLOT_FLAGS;
        }
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->phase_step = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->rel_y;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale * ESP_GEYSER_RISE_PCT_0) / ESP_SCALE_PCT_DIV), (u16)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->dir_y + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, RE2_PTR(void, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->parent_mtx), &(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->local_x);
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->rel_y -= ((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale * ESP_GEYSER_DY_BASE) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale * ESP_GEYSER_RISE_PCT_1) / ESP_SCALE_PCT_DIV), (u16)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->dir_y + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, RE2_PTR(void, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->parent_mtx), &(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->local_x);
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->rel_y -= ((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale * ESP_GEYSER_DY_LOW) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale * ESP_GEYSER_RISE_PCT_2) / ESP_SCALE_PCT_DIV), (u16)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->dir_y + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, RE2_PTR(void, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->parent_mtx), &(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->local_x);
        break;
    case ESP_GEYSER_STEP_RISE_MID:
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->sub_cmd_hit = ESP_GEYSER_STEP_PEAK;
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->rel_y -= ((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale * ESP_GEYSER_DY_MID) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale * ESP_GEYSER_RISE_PCT_3) / ESP_SCALE_PCT_DIV), (u16)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->dir_y + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, RE2_PTR(void, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->parent_mtx), &(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->local_x);
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->rel_y -= ((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale * ESP_GEYSER_DY_HIGH) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale, (u16)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->dir_y + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, RE2_PTR(void, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->parent_mtx), &(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->local_x);
        break;
    case ESP_GEYSER_STEP_PEAK:
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->sub_cmd_hit = ESP_GEYSER_STEP_FALL_MID;
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->rel_y -= ((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale * ESP_GEYSER_DY_PEAK) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale * ESP_GEYSER_PEAK_PCT) / ESP_SCALE_PCT_DIV), (u16)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->dir_y + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, RE2_PTR(void, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->parent_mtx), &(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->local_x);
        break;
    case ESP_GEYSER_STEP_FALL_MID:
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->sub_cmd_hit = ESP_GEYSER_STEP_FALL_BASE_END;
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->rel_y += ((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale * ESP_GEYSER_DY_PEAK) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale * ESP_GEYSER_PEAK_PCT) / ESP_SCALE_PCT_DIV), (u16)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->dir_y + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, RE2_PTR(void, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->parent_mtx), &(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->local_x);
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->rel_y += ((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale * ESP_GEYSER_DY_HIGH) / FX_ONE;
        esp_spawn_deferred(((flags | 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale * ESP_GEYSER_FALL_PCT_1) / ESP_SCALE_PCT_DIV), (u16)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->dir_y + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, RE2_PTR(void, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->parent_mtx), &(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->local_x);
        break;
    case ESP_GEYSER_STEP_FALL_BASE_END:
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->rel_y += ((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale * ESP_GEYSER_DY_MID) / FX_ONE;
        esp_spawn_deferred(((flags + 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale * ESP_GEYSER_FALL_PCT_2) / ESP_SCALE_PCT_DIV), (u16)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->dir_y + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, RE2_PTR(void, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->parent_mtx), &(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->local_x);
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->rel_y += ((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale * ESP_GEYSER_DY_LOW) / FX_ONE;
        esp_spawn_deferred(((flags + 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale * ESP_GEYSER_FALL_PCT_3) / ESP_SCALE_PCT_DIV), (u16)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->dir_y + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, RE2_PTR(void, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->parent_mtx), &(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->local_x);
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->rel_y += ((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale * ESP_GEYSER_DY_BASE) / FX_ONE;
        esp_spawn_deferred(((flags + 1) << 16) | ESP_CMD_WATER_GEYSER_BASE | (((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale * ESP_GEYSER_FALL_PCT_4) / ESP_SCALE_PCT_DIV), (u16)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->dir_y + (actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, RE2_PTR(void, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->parent_mtx), &(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->local_x);
        esp_spawn_deferred(((flags + 4) << 16) | ESP_CMD_WATER_GEYSER_BASE | (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->dir_y, RE2_PTR(void, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->parent_mtx), &(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->local_x);
        {
            Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
            p->cmd_id_1 = 0;
            p->cmd_id = 0;
            p->be_flg = 0;
        }
        break;
    }
}

void esp_cmd_water_hit_ring_kill(void) {
    s32 water_y;
    Re2EspWork *p;

    water_y = aot_get_water_height_at((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->pos_x, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->pos_z);
    if ((water_y != 0) && (water_y < (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->pos_y)) {
        esp_spawn_deferred((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale | ESP_CMD_WATER_HIT_RING, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->dir_y, &k_gte_identity_mtx, &(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->pos_x);
    }
    p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
    p->cmd_id_1 = 0;
    p->cmd_id = 0;
    p->be_flg = 0;
}

void esp_cmd_spawn_ripple_and_kill(void) {
    Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
    p->cmd_id_1 = 0;
    p->cmd_id = 0;
    p->be_flg = 0;
    esp_spawn_deferred((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale | ESP_CMD_WATER_RIPPLE, 0, &k_gte_identity_mtx, &(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->pos_x);
}

void esp_cmd_periodic_droplet_emit(void) {
    if (!((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->phase_step & 3)) {
        esp_spawn_deferred((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale | ESP_CMD_PERIODIC_DROPLET, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->dir_y, &k_gte_identity_mtx, &(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->local_x);
    }
    (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->phase_step = (u16)((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->phase_step + 1);
}

void esp_cmd_spark_burst_sequence(void) {
    Re2EspWork *p;
    switch ((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->sub_cmd_hit) {
    case ESP_SPARK_STEP_INIT_SINGLE:
        esp_spawn_deferred((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale | ESP_CMD_SPARK_BURST, (u16)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->dir_y + (u8)(actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, RE2_PTR(void, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->parent_mtx), &(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->local_x);
        break;
    case ESP_SPARK_STEP_DOUBLE_A:
    case ESP_SPARK_STEP_DOUBLE_B:
        esp_spawn_deferred((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale | ESP_CMD_SPARK_BURST, (u16)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->dir_y + (u8)(actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, RE2_PTR(void, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->parent_mtx), &(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->local_x);
        esp_spawn_deferred((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale | ESP_CMD_SPARK_BURST, (u16)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->dir_y + (u8)(actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, RE2_PTR(void, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->parent_mtx), &(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->local_x);
        break;
    case ESP_SPARK_STEP_WAIT_A:
    case ESP_SPARK_STEP_WAIT_B:
    case ESP_SPARK_STEP_WAIT_C:
        break;
    case ESP_SPARK_STEP_FINAL_END:
        esp_spawn_deferred((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->base_scale | ESP_CMD_SPARK_BURST, (u16)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->dir_y + (u8)(actor_rand_u8() % ESP_RAND_YAW_MOD) * ESP_RAND_YAW_STEP, RE2_PTR(void, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->parent_mtx), &(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->local_x);
        p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
        p->cmd_id_1 = 0;
        p->cmd_id = 0;
        p->be_flg = 0;
        break;
    }
    (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->sub_cmd_hit++;
}

void esp_cmd_droplet_floor_splash(void) {
    s32 query_pos[3];
    s32 surface_y;
    u8 *tab;
    surface_y = aot_get_water_height_at((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->pos_x, (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->pos_z);
    if (surface_y != 0 && surface_y < (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->pos_y) {
        Re2EspWork *p1, *p2;
        u32 off;
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->anim_frame = ESP_DROPLET_SPLASH_FRAME;
        off = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->anim_frame * 8;
        tab = RE2_PTR_GET((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->keyframe_tbl, u8);
        tab += off;
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->frame_wait = tab[2];
        p1 = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork); p1->cmd_id_1 = 0; p1->cmd_id = 0;
        p2 = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork); p2->acc_y = 0; p2->vel_y = 0;
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->pos_y = surface_y;
        return;
    }
    query_pos[0] = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->pos_x;
    query_pos[1] = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->pos_y;
    query_pos[2] = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->pos_z;
    surface_y = sca_query_floor_ceil_y(query_pos, 2, ESP_FLOOR_QUERY_RANGE, 1);
    if (surface_y < (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->pos_y) {
        Re2EspWork *p1, *p2;
        u32 off;
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->anim_frame = ESP_DROPLET_SPLASH_FRAME;
        off = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->anim_frame * 8;
        tab = RE2_PTR_GET((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->keyframe_tbl, u8);
        tab += off;
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->frame_wait = tab[2];
        p1 = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork); p1->cmd_id_1 = 0; p1->cmd_id = 0;
        p2 = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork); p2->acc_y = 0; p2->vel_y = 0;
        (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork))->pos_y = surface_y;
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
