/* game/esp/esp_cmd_core.c (17 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"

#define ESP_LIGHT_TYPE_DYNAMIC        0x11
#define ESP_SPAWN_WATER_SPLASH_ID     0x1A010000
#define ESP_ID_WATER_CALLBACK_KIND    0x1D
#define ESP_FLOOR_QUERY_RANGE         0x2000
#define ESP_SFX_ALT_IMPACT            0x031F0001
#define ESP_WIDTH_GROW_STEP           0x0100
#define ESP_STATUS_ACTIVE_RAND_VEL    0x8003
#define ESP_STATUS_SPRITE_ONLY        0xA003
#define ESP_RAND_VEL_Y_STEP           10
#define ESP_VEL_SCALE_DIVISOR         3000
#define ESP_TRAIL_SCALE_BASE          1000
#define ESP_TRAIL_CHILD_SCALE_RATIO   800
#define ESP_TRAIL_DECAY_SCALE_RATIO   980
#define ESP_TRAIL_MAX_DEPTH           10
#define ESP_TRAIL_SHRINK_DEPTH        6
#define ESP_TRAIL_DECAY_ANIM_IDX      19
#define ESP_TRAIL_STOP_VEL_ANIM_IDX   21
#define ESP_SFX_SPARK_SHOT            0x01100001
#define ESP_SPARK_WPN_HIT_FLAGS       0x3000E
#define ESP_SPARK_ARC_STEP_DIST_U     432U
#define ESP_SPARK_ARC_STEP_Y          0x01B0
#define ESP_SPARK_ARC_SPAWN_PARAM     0x06012600
#define ESP_SPARK_ARC_X_MOD_U         30U
#define ESP_SPARK_ARC_X_STEP          10
#define ESP_SPARK_ARC_X_BIAS          150
#define ESP_SPARK_ARC_Y_MOD_U         50U
#define ESP_SPARK_ARC_Y_STEP          40
#define ESP_SPARK_ARC_Y_BIAS          1000
#define ESP_SPARK_ARC_Z_MOD_U         20U
#define ESP_SPARK_ARC_Z_STEP          30
#define ESP_SPARK_ARC_Z_BASE          824
#define ESP_SPARK_FLASH_ALPHA         0x0100
#define ESP_SPARK_FLASH_COLOR_RGB555  0x8421
#define ESP_SPARK_FLASH_LEVEL_PEAK    0x2000
#define ESP_SPARK_FLASH_LEVEL_DIM1    0x1800
#define ESP_SPARK_FLASH_LEVEL_DIM2    0x1600
#define ESP_SPARK_FLASH_LEVEL_GLOW1   0x1400
#define ESP_SPARK_FLASH_LEVEL_GLOW2   0x1200

typedef enum EspSparkBeamPhase {
    ESP_SPARK_PHASE_FIRE_ARCS = 0,
    ESP_SPARK_PHASE_FLASH_DIM_1 = 1,
    ESP_SPARK_PHASE_FLASH_DIM_2 = 2,
    ESP_SPARK_PHASE_FLASH_OFF_1 = 3,
    ESP_SPARK_PHASE_AFTERGLOW_ON = 4,
    ESP_SPARK_PHASE_AFTERGLOW_DIM = 5,
    ESP_SPARK_PHASE_FINISH = 6,
    ESP_SPARK_PHASE_IDLE = 7
} EspSparkBeamPhase;

typedef struct {
    u8 raw0[2];
    u8 duration;
    u8 raw3[5];
} EspAnimPattern;
typedef struct {
    s32 header_word;
    s16 width;
    s16 height;
    s32 accel_word;
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 scale_x;
    s16 scale_y;
    s16 param_end;
} EspScriptFrame;
typedef struct {
    u8 cmd_id;
    u8 sub_cmd;
    u8 frame_start;
    u8 wait_timer;
    u16 width;
    u16 height;
    s8 acc_x;
    s8 acc_y;
    s8 acc_z;
    u8 script_step;
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    union {
        u16 word;
        struct {
            u8 hi;
            u8 lo;
        } bytes;
    } next_flags;
    u16 next_attr;
    u16 rand_range;
} EspScriptHeaderView;
typedef struct {
    s16 v[4];
} Pair8;

extern Re2GameLoopCtrl g_gameloop_ctrl;
extern s32 k_gte_identity_mtx;
typedef void (*k_esp_cmd_dispatch_table_PcFn)(s32);
extern RE2_FPTR_CELL(k_esp_cmd_dispatch_table_PcFn) k_esp_cmd_dispatch_table[];
extern s32 g_sca_query_hit_flags;
extern Pair8 k_esp_spark_shot_hitbox;
extern RE2_PTR_CELL(Re2Actor) g_player_target_actor;
extern RE2_PTR_CELL(void) g_esp_cur_slot;
extern u8 g_esp_slot_pool[];
extern u8 g_gameloop_muzzle_flash_flag[];

extern s32 camutil_bswap16(s32);
extern u32 actor_rand_u8(void);
extern u8 esp_spawn_deferred(u32, s32, void *, void *);
extern void sndmgr_queue_sfx_3d(u32, s32 *);
extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
extern s32 aot_get_water_height_at(s32, s32);
extern s32 esp_cmd_kill_on_wall_hit(void);
extern void fade_start_channel(s32, s32, s32, s32);
extern void fade_set_channel_rect(s32, s16, s32, u16 *);
extern void fade_stop_channel(s32);
extern u32 gte_sqrt_u32(s32);
extern void *wpn_check_box_hit_enemies(s32 *, s32, Pair8 *, u32);
extern s16 sndmgr_atan2_angle(s32, s32, s32, s32);

void esp_unpack_script_frame(EspScriptFrame *dst, EspScriptFrame *src) {
    dst->header_word = src->header_word;
    dst->width = camutil_bswap16(src->width);
    dst->height = camutil_bswap16(src->height);
    dst->accel_word = src->accel_word;
    dst->vel_x = camutil_bswap16(src->vel_x);
    dst->vel_y = camutil_bswap16(src->vel_y);
    dst->vel_z = camutil_bswap16(src->vel_z);
    dst->scale_x = camutil_bswap16(src->scale_x);
    dst->scale_y = camutil_bswap16(src->scale_y);
    dst->param_end = camutil_bswap16(src->param_end);
}

void esp_emit_dynamic_light(u8 r, u8 g, u8 b) {
    g_gameloop_ctrl.pos_x = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
    g_gameloop_ctrl.pos_y = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
    g_gameloop_ctrl.pos_z = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
    g_gameloop_ctrl.color_r = r;
    g_gameloop_ctrl.color_g = g;
    g_gameloop_ctrl.color_b = b;
    g_gameloop_ctrl.light_mode = 0;
    g_gameloop_ctrl.light_type = ESP_LIGHT_TYPE_DYNAMIC;
}

void esp_cmd_nop(void) {

}

void esp_cmd_next_keyframe(void) {
    u32 idx;
    EspAnimPattern *base;

    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->be_flg = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->attr_flags |= RE2_PTR_GET(g_esp_cur_slot, EspScriptHeaderView)->next_attr;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit;
    idx = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame;
    base = RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->keyframe_tbl, EspAnimPattern);
    base += idx;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->frame_wait = base->duration;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->script_idx += RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->life_cnt;
    esp_unpack_script_frame(RE2_PTR_GET(g_esp_cur_slot, EspScriptFrame), &RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->script_frames, EspScriptFrame)[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->script_idx]);
}

void esp_cmd_next_keyframe_rand(void) {
    u32 idx;
    EspAnimPattern *base;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->be_flg = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->attr_flags |= RE2_PTR_GET(g_esp_cur_slot, EspScriptHeaderView)->next_attr;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit + ((s32)(actor_rand_u8() & BYTE_MASK) % (s32)(RE2_PTR_GET(g_esp_cur_slot, EspScriptHeaderView)->rand_range + 1));
    idx = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame;
    base = RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->keyframe_tbl, EspAnimPattern);
    base += idx;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->frame_wait = base->duration;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->script_idx += RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->life_cnt;
    esp_unpack_script_frame(RE2_PTR_GET(g_esp_cur_slot, EspScriptFrame), &RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->script_frames, EspScriptFrame)[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->script_idx]);
}

void esp_cmd_wait_then_advance(void) {
    u8 timer;

    timer = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss;
    if (timer != 0) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss = timer - 1;
        return;
    }
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->script_idx += RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->life_cnt;
    esp_unpack_script_frame(RE2_PTR_GET(g_esp_cur_slot, EspScriptFrame), &RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->script_frames, EspScriptFrame)[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->script_idx]);
}

void esp_cmd_wait_then_keyframe(void) {
    u8 timer;

    timer = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss;
    if (timer != 0) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss = timer - 1;
        return;
    }
    esp_cmd_next_keyframe();
}

void esp_cmd_check_floor_water_hit(void) {
    s32 query_pos[3];
    s32 water_y;
    s32 res;
    Re2EspWork *p;

    water_y = aot_get_water_height_at(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z);
    if ((water_y != 0) && (water_y < RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y)) {
        esp_spawn_deferred(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale | ESP_SPAWN_WATER_SPLASH_ID, 0, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
        p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
        p->cmd_id_1 = 0;
        p->cmd_id = 0;
        p->be_flg = 0;
        if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->bank_id == ESP_ID_WATER_CALLBACK_KIND) {
            RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit], k_esp_cmd_dispatch_table_PcFn)((s32)RE2_PTR_ADDR(RE2_PTR_GET(g_esp_cur_slot, void)));
        }
    } else {
        query_pos[0] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
        query_pos[1] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
        query_pos[2] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
        res = sca_query_floor_ceil_y(query_pos, 2, ESP_FLOOR_QUERY_RANGE, 0);
        if (res < query_pos[1]) {
            RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit], k_esp_cmd_dispatch_table_PcFn)(res);
            return;
        }
        if (g_sca_query_hit_flags != 0) {
            if (res != RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->floor_y) {
                RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit], k_esp_cmd_dispatch_table_PcFn)(res);
            } else {
                RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss], k_esp_cmd_dispatch_table_PcFn)(res);
            }
            return;
        }
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->floor_y = res;
    }
}

void esp_cmd_countdown_kill(void) {
    Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
    if (p->sub_cmd_hit != 0) {
        p->sub_cmd_hit -= 1;
        return;
    }
    p->cmd_id_1 = 0;
    p->cmd_id = 0;
    p->be_flg = 0;
}

void esp_cmd_play_sfx_advance(void) {
    s32 sfx_pos[3];
    u32 id;
    Re2EspWork *p;

    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_id_flags += RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss;
    p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
    id = ((EspScriptHeaderView *)p)->rand_range;
    sfx_pos[0] = p->pos_x;
    sfx_pos[1] = p->pos_y;
    sfx_pos[2] = p->pos_z;
    id = (id << 16) + 1;
    if (p->sub_phase != 0) {
        sndmgr_queue_sfx_3d(ESP_SFX_ALT_IMPACT, sfx_pos);
    } else {
        sndmgr_queue_sfx_3d(id, sfx_pos);
        g_gameloop_muzzle_flash_flag[0] = 1;
    }
    esp_cmd_next_keyframe();
}

void esp_cmd_jitter_scale_and_pos(void) {
    esp_cmd_next_keyframe();
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_x += (u8)((u8)actor_rand_u8() % 5U) << 9;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame += actor_rand_u8() & 1;
    {
        u8 *q = (u8 *)RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->keyframe_tbl, EspAnimPattern);
        q += RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame * 8;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->frame_wait = q[2];
    }
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->local_x += (s8)RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->rel_y += (s8)RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->rel_z += (s8)RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->life_cnt;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->rot_x = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step + (u8)((u8)actor_rand_u8() % 5U) * 3;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->rot_y = RE2_PTR_GET(g_esp_cur_slot, EspScriptHeaderView)->next_attr + (u8)((u8)actor_rand_u8() % 5U) * 3;
}

void esp_cmd_grow_width_wall_kill(void) {
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_x += ESP_WIDTH_GROW_STEP;
    esp_cmd_kill_on_wall_hit();
}

void esp_cmd_set_anim_rand_vel(void) {
    Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
    u8 *q;
    p->anim_frame = ((EspScriptHeaderView *)p)->next_flags.bytes.lo;
    p->be_flg = ESP_STATUS_ACTIVE_RAND_VEL;
    q = RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->keyframe_tbl, u8);
    q += RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame * 8;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->frame_wait = q[2];
    if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_id_flags != 6) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_z = (actor_rand_u8() & 3) * 5;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y -= ((u8)(actor_rand_u8() & BYTE_MASK) % 3U) * ESP_RAND_VEL_Y_STEP;
    }
}

void esp_cmd_scale_vel_by_size(void) {
    esp_cmd_next_keyframe();
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_x = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_x * RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale) / ESP_VEL_SCALE_DIVISOR;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y * RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale) / ESP_VEL_SCALE_DIVISOR;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_z = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_z * RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale) / ESP_VEL_SCALE_DIVISOR;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_x = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_x * RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale) / ESP_VEL_SCALE_DIVISOR;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y * RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale) / ESP_VEL_SCALE_DIVISOR;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_z = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_z * RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale) / ESP_VEL_SCALE_DIVISOR;
}

void esp_cmd_trail_chain_spawn(void) {
    if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->life_cnt != 0) {
        if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase < ESP_TRAIL_MAX_DEPTH && RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame == RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit) {
            Re2EspWork *e;
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase++;
            e = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
            if (e->sub_phase >= ESP_TRAIL_SHRINK_DEPTH) {
                u8 id = esp_spawn_deferred((e->bank_id << 24) | (e->sub_id_flags << 16) | ((e->base_scale * ESP_TRAIL_CHILD_SCALE_RATIO) / ESP_TRAIL_SCALE_BASE), e->dir_y, RE2_PTR(void, e->parent_mtx), &e->local_x);
                if (id < INVALID_IDX_U8) {
                    do {
                        u32 off = id * sizeof(Re2EspWork);
                        u8 *base = g_esp_slot_pool;
                        Re2EspWork *dst = (Re2EspWork *)(base + off);
                        dst->owner_id = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->owner_id;
                        dst->sub_phase = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase;
                    } while (0);
                }
            } else {
                u8 id = esp_spawn_deferred((e->bank_id << 24) | (e->sub_id_flags << 16) | e->base_scale, e->dir_y, RE2_PTR(void, e->parent_mtx), &e->local_x);
                if (id < INVALID_IDX_U8) {
                    do {
                        u32 off = id * sizeof(Re2EspWork);
                        u8 *base = g_esp_slot_pool;
                        Re2EspWork *dst = (Re2EspWork *)(base + off);
                        dst->owner_id = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->owner_id;
                        dst->sub_phase = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase;
                    } while (0);
                }
            }
        }
        if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame >= ESP_TRAIL_DECAY_ANIM_IDX) {
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale * ESP_TRAIL_DECAY_SCALE_RATIO) / ESP_TRAIL_SCALE_BASE;
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y = 0;
        }
        if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame >= ESP_TRAIL_STOP_VEL_ANIM_IDX) {
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y = 0;
        }
    } else if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame == RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit) {
        u8 id = esp_spawn_deferred((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->bank_id << 24) | (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_id_flags << 16) | RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, RE2_PTR(void, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->parent_mtx), &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->local_x);
        if (id < INVALID_IDX_U8) {
            do {
                u32 off = id * sizeof(Re2EspWork);
                u8 *base = g_esp_slot_pool;
                Re2EspWork *dst = (Re2EspWork *)(base + off);
                dst->owner_id = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->owner_id;
                dst->sub_phase = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase;
            } while (0);
        }
    }
}

void esp_cmd_activate_sprite_only(void) {
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->be_flg = ESP_STATUS_SPRITE_ONLY;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id = 0;
}

void esp_cmd_spark_shot_beam(void) {
    u16 spawn_ofs[3];
    s32 beam_pos[3];
    Pair8 hitbox = k_esp_spark_shot_hitbox;
    Re2Actor *tgt;
    s32 dy, dx, dz, step_y;
    u32 dist, steps;
    s32 ang;

    switch (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit) {
        case ESP_SPARK_PHASE_FIRE_ARCS: {
            s32 ty, dy2;
            s16 tmp_ang;
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->be_flg = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step;
            g_gameloop_muzzle_flash_flag[0] = 1;
            beam_pos[0] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
            beam_pos[1] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
            beam_pos[2] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
            sndmgr_queue_sfx_3d(ESP_SFX_SPARK_SHOT, beam_pos);
            tgt = RE2_PTR_GET(g_player_target_actor, Re2Actor);
            wpn_check_box_hit_enemies(&tgt->col_x, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &hitbox, ESP_SPARK_WPN_HIT_FLAGS);
            ty = tgt->col_y;
            dy = 0;
            if (beam_pos[1] < ty) {
                dy = (ty - beam_pos[1]) / 5;
            } else if (ty < beam_pos[1]) {
                dy = (beam_pos[1] - ty) / 5;
            }
            dx = tgt->col_x - RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
            if (dx < 0) dx = -dx;
            beam_pos[0] = dx;
            dy2 = tgt->col_y - RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
            if (dy2 < 0) dy2 = -dy2;
            beam_pos[1] = dy2;
            dz = tgt->col_z - RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
            if (dz < 0) dz = -dz;
            beam_pos[2] = dz;
            {
                u32 d1 = gte_sqrt_u32(dx * dx + dz * dz);
                dist = gte_sqrt_u32(beam_pos[1] * beam_pos[1] + d1 * gte_sqrt_u32(beam_pos[0] * beam_pos[0] + beam_pos[2] * beam_pos[2]));
            }
            tmp_ang = sndmgr_atan2_angle(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z, tgt->col_x, tgt->col_z);
            steps = dist / ESP_SPARK_ARC_STEP_DIST_U;
            ang = tmp_ang - RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y;
            spawn_ofs[0] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->local_x;
            spawn_ofs[1] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->rel_y;
            spawn_ofs[2] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->rel_z;
            if (steps == 0) {
                steps = 1;
            }
            step_y = (u32)(tgt->col_y - RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y) / steps;
            do {
                u32 idx;
                steps--;
                idx = esp_spawn_deferred(ESP_SPARK_ARC_SPAWN_PARAM, (s16)ang, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->world_mtx_origin, spawn_ofs);
                if (idx < BYTE_MASK_U) {
                    Re2EspWork *e = &((Re2EspWork *)g_esp_slot_pool)[idx];
                    s32 r, v;
                    e->rot_x = ((u8)((actor_rand_u8() & BYTE_MASK_U) % ESP_SPARK_ARC_X_MOD_U)) * ESP_SPARK_ARC_X_STEP - ESP_SPARK_ARC_X_BIAS;
                    e->rot_y = ((u8)((actor_rand_u8() & BYTE_MASK_U) % ESP_SPARK_ARC_Y_MOD_U)) * ESP_SPARK_ARC_Y_STEP - ESP_SPARK_ARC_Y_BIAS;
                    r = ((u8)((actor_rand_u8() & BYTE_MASK_U) % ESP_SPARK_ARC_Z_MOD_U)) * ESP_SPARK_ARC_Z_STEP + ESP_SPARK_ARC_Z_BASE;
                    if (actor_rand_u8() & 2) {
                        s32 d = dy + ANGLE_180;
                        v = r + d;
                    } else {
                        v = r + dy;
                    }
                    e->rot_z = v;
                } else {
                    steps = 0;
                }
                spawn_ofs[1] += ESP_SPARK_ARC_STEP_Y;
                spawn_ofs[0] -= step_y;
            } while (steps != 0);
            fade_start_channel(ESP_SPARK_FLASH_ALPHA, 0, 7, 1);
            fade_set_channel_rect(0, ESP_SPARK_FLASH_LEVEL_PEAK, ESP_SPARK_FLASH_COLOR_RGB555, NULL);
            break;
        }
        case ESP_SPARK_PHASE_FLASH_DIM_1:
            fade_set_channel_rect(0, ESP_SPARK_FLASH_LEVEL_DIM1, ESP_SPARK_FLASH_COLOR_RGB555, NULL);
            break;
        case ESP_SPARK_PHASE_FLASH_DIM_2:
            fade_set_channel_rect(0, ESP_SPARK_FLASH_LEVEL_DIM2, ESP_SPARK_FLASH_COLOR_RGB555, NULL);
            break;
        case ESP_SPARK_PHASE_FLASH_OFF_1:
            fade_stop_channel(0);
            break;
        case ESP_SPARK_PHASE_AFTERGLOW_ON:
            fade_start_channel(ESP_SPARK_FLASH_ALPHA, 0, 7, 1);
            fade_set_channel_rect(0, ESP_SPARK_FLASH_LEVEL_GLOW1, ESP_SPARK_FLASH_COLOR_RGB555, NULL);
            break;
        case ESP_SPARK_PHASE_AFTERGLOW_DIM:
            fade_set_channel_rect(0, ESP_SPARK_FLASH_LEVEL_GLOW2, ESP_SPARK_FLASH_COLOR_RGB555, NULL);
            break;
        case ESP_SPARK_PHASE_FINISH: {
            Re2EspWork *w;
            fade_stop_channel(0);
            w = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
            w->cmd_id_1 = 0;
            w->cmd_id = 0;
            w->be_flg = 0;
            break;
        }
        case ESP_SPARK_PHASE_IDLE:
            break;
    }
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit++;
}
