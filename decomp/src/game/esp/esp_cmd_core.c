/* game/esp/esp_cmd_core.c (17 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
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
    u8 pad[0x34];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
} EspLightPosView;
typedef struct {
    u8 active;
    u8 light_type;
    u8 light_mode;
    s8 color_r;
    s8 color_g;
    s8 color_b;
    u8 pad06[0x2a];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
} EspGameLoopLight;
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
    u8 pad0[2];
    u8 frame_start;
    u8 wait_timer;
    u8 pad1[7];
    u8 script_step;
    u8 pad2[6];
    u16 next_flags;
    u16 next_attr;
    u8 pad3[2];
    u16 status_flags;
    u8 pad4[5];
    u8 script_idx;
    u8 anim_timer;
    u8 anim_idx;
    u8 pad5[8];
    u16 attr_flags;
    u8 pad6[0x44];
    F5_PTR_CELL(EspAnimPattern) pattern_tbl;
    u8 pad7[4];
    F5_PTR_CELL(EspScriptFrame) script_frames;
} EspKeyframeSlot;
typedef struct {
    u8 pad0[2]; u8 frame_start; u8 pad3[8]; u8 script_step; u8 padC[6];
    u16 next_flags; u16 next_attr; u16 rand_range; u16 status_flags; u8 pad1A[5];
    u8 script_idx; u8 anim_timer; u8 anim_idx; u8 pad22[8]; u16 attr_flags; u8 pad2C[0x44];
    F5_PTR_CELL(EspAnimPattern) pattern_tbl; u8 pad74[4]; F5_PTR_CELL(EspScriptFrame) script_frames;
} EspRandKeyframeSlot;
typedef struct {
    s8 cmd_id;
    s8 sub_cmd;
    u8 hit_cmd;
    u8 same_floor_cmd;
    u8 pad4[0x10];
    s32 last_floor_y;
    s16 status_flags;
    u8 pad1A[2];
    u8 esp_id;
    u8 pad1D[0x17];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u16 scale;
} EspFloorCheckSlot;
typedef struct {
    s8 cmd_id;
    s8 sub_cmd;
    u8 timer;
    u8 pad3[0x15];
    u16 status_flags;
} EspCountdownSlot;
typedef struct {
    u8 pad0[3];
    u8 param_step;
    u8 pad4[0x12];
    u16 sfx_id;
    u8 pad18[3];
    s8 alt_sfx_flag;
    u8 pad1C[2];
    u8 param_idx;
    u8 pad1F[0x15];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
} EspSfxSlot;
typedef struct {
    u8 pad0[2];
    u8 duration;
    u8 pad3[5];
} EspJitterPattern;
typedef struct {
    u8 pad0[2];
    u8 ofs_x;
    u8 ofs_y;
    u16 width;
    u8 pad06[5];
    u8 ofs_z;
    u8 pad0C[6];
    u16 base_sx;
    u16 base_sy;
    u8 pad16[10];
    u8 anim_timer;
    u8 anim_idx;
    u8 pad22[10];
    u16 rel_x;
    u16 rel_y;
    u16 rel_z;
    u8 pad32[0x12];
    s16 scale_x;
    s16 scale_y;
    u8 pad48[0x28];
    F5_PTR_CELL(EspJitterPattern) pattern_tbl;
} EspJitterSlot;
typedef struct {
    u8 pad0[0xE];
    u16 vel_y;
    s16 vel_z;
    u8 pad1[1];
    u8 init_anim_idx;
    u8 pad2[4];
    u16 status_flags;
    u8 pad3[4];
    u8 variant;
    u8 pad4[1];
    u8 anim_timer;
    u8 anim_idx;
    u8 pad5[0x70 - 0x22];
    F5_PTR_CELL(u8) pattern_tbl;
} EspRandVelSlot;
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
    u16 scale;
} EspScaleVelSlot;
typedef struct {
    u8 cmd_id;
    u8 sub_cmd;
    u8 spawn_anim_idx;
    u8 pad3[6];
    s8 acc_y;
    u8 padA;
    u8 chain_mode;
    s16 vel_x;
    s16 vel_y;
    u8 pad10[0xB];
    s8 chain_depth;
    u8 esp_id;
    u8 owner_id;
    u8 variant;
    u8 pad1F[2];
    u8 anim_idx;
    s16 angle_y;
    u8 pad24[8];
    s16 rel_pos[3];
    u8 pad32[8];
    u16 scale;
    u8 pad3C[0x30];
    s32 parent_mtx;
    u8 pad70[0xC];
} EspTrailChainSlot;
typedef struct {
    u8 pad0[0x120];
    s32 x, y, z;
} Target3A;
typedef struct {
    u8 cmd_id;
    u8 sub_cmd;
    u8 phase;
    u8 timer;
    u8 pad4[0xE];
    u16 next_flags;
    u8 pad14[4];
    u16 status_flags;
    u8 pad1A[8];
    s16 angle_y;
    u8 pad24[8];
    u16 rel_x;
    u16 rel_y;
    u16 rel_z;
    u8 pad32[2];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u8 pad3A[0x12];
    u8 mtx_buf[0x30];
} EspSparkBeamSlot;
typedef struct {
    u8 pad0[0x44];
    s16 arc_x;
    s16 arc_y;
    s16 arc_z;
    u8 pad4A[0x32];
} EspSparkArcSlot;
typedef struct {
    s16 v[4];
} Pair8;

extern EspGameLoopLight g_gameloop_ctrl;
extern s32 k_gte_identity_mtx;
typedef void (*k_esp_cmd_dispatch_table_PcFn)(s32);
extern F5_FPTR_CELL(k_esp_cmd_dispatch_table_PcFn) k_esp_cmd_dispatch_table[];
extern s32 g_sca_query_hit_flags;
extern Pair8 k_esp_spark_shot_hitbox;
extern F5_PTR_CELL(Target3A) g_player_target_actor;
extern F5_PTR_CELL(void) g_esp_cur_slot;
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
    g_gameloop_ctrl.pos_x = F5_PTR_GET(g_esp_cur_slot, EspLightPosView)->pos_x;
    g_gameloop_ctrl.pos_y = F5_PTR_GET(g_esp_cur_slot, EspLightPosView)->pos_y;
    g_gameloop_ctrl.pos_z = F5_PTR_GET(g_esp_cur_slot, EspLightPosView)->pos_z;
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

    F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->status_flags = F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->next_flags;
    F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->attr_flags |= F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->next_attr;
    F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->anim_idx = F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->frame_start;
    idx = F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->anim_idx;
    base = F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->pattern_tbl, EspAnimPattern);
    base += idx;
    F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->anim_timer = base->duration;
    F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->script_idx += F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->script_step;
    esp_unpack_script_frame(F5_PTR_GET(g_esp_cur_slot, EspScriptFrame), &F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->script_frames, EspScriptFrame)[F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->script_idx]);
}

void esp_cmd_next_keyframe_rand(void) {
    u32 idx;
    EspAnimPattern *base;
    F5_PTR_GET(g_esp_cur_slot, EspRandKeyframeSlot)->status_flags = F5_PTR_GET(g_esp_cur_slot, EspRandKeyframeSlot)->next_flags;
    F5_PTR_GET(g_esp_cur_slot, EspRandKeyframeSlot)->attr_flags |= F5_PTR_GET(g_esp_cur_slot, EspRandKeyframeSlot)->next_attr;
    F5_PTR_GET(g_esp_cur_slot, EspRandKeyframeSlot)->anim_idx = F5_PTR_GET(g_esp_cur_slot, EspRandKeyframeSlot)->frame_start + ((s32)(actor_rand_u8() & BYTE_MASK) % (s32)(F5_PTR_GET(g_esp_cur_slot, EspRandKeyframeSlot)->rand_range + 1));
    idx = F5_PTR_GET(g_esp_cur_slot, EspRandKeyframeSlot)->anim_idx;
    base = F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspRandKeyframeSlot)->pattern_tbl, EspAnimPattern);
    base += idx;
    F5_PTR_GET(g_esp_cur_slot, EspRandKeyframeSlot)->anim_timer = base->duration;
    F5_PTR_GET(g_esp_cur_slot, EspRandKeyframeSlot)->script_idx += F5_PTR_GET(g_esp_cur_slot, EspRandKeyframeSlot)->script_step;
    esp_unpack_script_frame(F5_PTR_GET(g_esp_cur_slot, EspScriptFrame), &F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspRandKeyframeSlot)->script_frames, EspScriptFrame)[F5_PTR_GET(g_esp_cur_slot, EspRandKeyframeSlot)->script_idx]);
}

void esp_cmd_wait_then_advance(void) {
    u8 timer;

    timer = F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->wait_timer;
    if (timer != 0) {
        F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->wait_timer = timer - 1;
        return;
    }
    F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->script_idx += F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->script_step;
    esp_unpack_script_frame(F5_PTR_GET(g_esp_cur_slot, EspScriptFrame), &F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->script_frames, EspScriptFrame)[F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->script_idx]);
}

void esp_cmd_wait_then_keyframe(void) {
    u8 timer;

    timer = F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->wait_timer;
    if (timer != 0) {
        F5_PTR_GET(g_esp_cur_slot, EspKeyframeSlot)->wait_timer = timer - 1;
        return;
    }
    esp_cmd_next_keyframe();
}

void esp_cmd_check_floor_water_hit(void) {
    s32 query_pos[3];
    s32 water_y;
    s32 res;
    EspFloorCheckSlot *p;

    water_y = aot_get_water_height_at(F5_PTR_GET(g_esp_cur_slot, EspFloorCheckSlot)->pos_x, F5_PTR_GET(g_esp_cur_slot, EspFloorCheckSlot)->pos_z);
    if ((water_y != 0) && (water_y < F5_PTR_GET(g_esp_cur_slot, EspFloorCheckSlot)->pos_y)) {
        esp_spawn_deferred(F5_PTR_GET(g_esp_cur_slot, EspFloorCheckSlot)->scale | ESP_SPAWN_WATER_SPLASH_ID, 0, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspFloorCheckSlot)->pos_x);
        p = F5_PTR_GET(g_esp_cur_slot, EspFloorCheckSlot);
        p->sub_cmd = 0;
        p->cmd_id = 0;
        p->status_flags = 0;
        if (F5_PTR_GET(g_esp_cur_slot, EspFloorCheckSlot)->esp_id == ESP_ID_WATER_CALLBACK_KIND) {
            F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspFloorCheckSlot)->hit_cmd], k_esp_cmd_dispatch_table_PcFn)((s32)F5_PTR_ADDR(F5_PTR_GET(g_esp_cur_slot, void)));
        }
    } else {
        query_pos[0] = F5_PTR_GET(g_esp_cur_slot, EspFloorCheckSlot)->pos_x;
        query_pos[1] = F5_PTR_GET(g_esp_cur_slot, EspFloorCheckSlot)->pos_y;
        query_pos[2] = F5_PTR_GET(g_esp_cur_slot, EspFloorCheckSlot)->pos_z;
        res = sca_query_floor_ceil_y(query_pos, 2, ESP_FLOOR_QUERY_RANGE, 0);
        if (res < query_pos[1]) {
            F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspFloorCheckSlot)->hit_cmd], k_esp_cmd_dispatch_table_PcFn)(res);
            return;
        }
        if (g_sca_query_hit_flags != 0) {
            if (res != F5_PTR_GET(g_esp_cur_slot, EspFloorCheckSlot)->last_floor_y) {
                F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspFloorCheckSlot)->hit_cmd], k_esp_cmd_dispatch_table_PcFn)(res);
            } else {
                F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspFloorCheckSlot)->same_floor_cmd], k_esp_cmd_dispatch_table_PcFn)(res);
            }
            return;
        }
        F5_PTR_GET(g_esp_cur_slot, EspFloorCheckSlot)->last_floor_y = res;
    }
}

void esp_cmd_countdown_kill(void) {
    EspCountdownSlot *p = F5_PTR_GET(g_esp_cur_slot, EspCountdownSlot);
    if (p->timer != 0) {
        p->timer -= 1;
        return;
    }
    p->sub_cmd = 0;
    p->cmd_id = 0;
    p->status_flags = 0;
}

void esp_cmd_play_sfx_advance(void) {
    s32 sfx_pos[3];
    u32 id;
    EspSfxSlot *p;

    F5_PTR_GET(g_esp_cur_slot, EspSfxSlot)->param_idx += F5_PTR_GET(g_esp_cur_slot, EspSfxSlot)->param_step;
    p = F5_PTR_GET(g_esp_cur_slot, EspSfxSlot);
    id = p->sfx_id;
    sfx_pos[0] = p->pos_x;
    sfx_pos[1] = p->pos_y;
    sfx_pos[2] = p->pos_z;
    id = (id << 16) + 1;
    if (p->alt_sfx_flag != 0) {
        sndmgr_queue_sfx_3d(ESP_SFX_ALT_IMPACT, sfx_pos);
    } else {
        sndmgr_queue_sfx_3d(id, sfx_pos);
        g_gameloop_muzzle_flash_flag[0] = 1;
    }
    esp_cmd_next_keyframe();
}

void esp_cmd_jitter_scale_and_pos(void) {
    esp_cmd_next_keyframe();
    F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->width += (u8)((u8)actor_rand_u8() % 5U) << 9;
    F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->anim_idx += actor_rand_u8() & 1;
    {
        u8 *q = (u8 *)F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->pattern_tbl, EspJitterPattern);
        q += F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->anim_idx * 8;
        F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->anim_timer = q[2];
    }
    F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->rel_x += (s8)F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->ofs_x;
    F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->rel_y += (s8)F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->ofs_y;
    F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->rel_z += (s8)F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->ofs_z;
    F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->scale_x = F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->base_sx + (u8)((u8)actor_rand_u8() % 5U) * 3;
    F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->scale_y = F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->base_sy + (u8)((u8)actor_rand_u8() % 5U) * 3;
}

void esp_cmd_grow_width_wall_kill(void) {
    F5_PTR_GET(g_esp_cur_slot, EspJitterSlot)->width += ESP_WIDTH_GROW_STEP;
    esp_cmd_kill_on_wall_hit();
}

void esp_cmd_set_anim_rand_vel(void) {
    EspRandVelSlot *p = F5_PTR_GET(g_esp_cur_slot, EspRandVelSlot);
    u8 *q;
    p->anim_idx = p->init_anim_idx;
    p->status_flags = ESP_STATUS_ACTIVE_RAND_VEL;
    q = F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspRandVelSlot)->pattern_tbl, u8);
    q += F5_PTR_GET(g_esp_cur_slot, EspRandVelSlot)->anim_idx * 8;
    F5_PTR_GET(g_esp_cur_slot, EspRandVelSlot)->anim_timer = q[2];
    if (F5_PTR_GET(g_esp_cur_slot, EspRandVelSlot)->variant != 6) {
        F5_PTR_GET(g_esp_cur_slot, EspRandVelSlot)->vel_z = (actor_rand_u8() & 3) * 5;
        F5_PTR_GET(g_esp_cur_slot, EspRandVelSlot)->vel_y -= ((u8)(actor_rand_u8() & BYTE_MASK) % 3U) * ESP_RAND_VEL_Y_STEP;
    }
}

void esp_cmd_scale_vel_by_size(void) {
    esp_cmd_next_keyframe();
    F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->acc_x = (F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->acc_x * F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->scale) / ESP_VEL_SCALE_DIVISOR;
    F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->acc_y = (F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->acc_y * F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->scale) / ESP_VEL_SCALE_DIVISOR;
    F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->acc_z = (F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->acc_z * F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->scale) / ESP_VEL_SCALE_DIVISOR;
    F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->vel_x = (F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->vel_x * F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->scale) / ESP_VEL_SCALE_DIVISOR;
    F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->vel_y = (F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->vel_y * F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->scale) / ESP_VEL_SCALE_DIVISOR;
    F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->vel_z = (F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->vel_z * F5_PTR_GET(g_esp_cur_slot, EspScaleVelSlot)->scale) / ESP_VEL_SCALE_DIVISOR;
}

void esp_cmd_trail_chain_spawn(void) {
    if (F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->chain_mode != 0) {
        if (F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->chain_depth < ESP_TRAIL_MAX_DEPTH && F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->anim_idx == F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->spawn_anim_idx) {
            EspTrailChainSlot *e;
            F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->chain_depth++;
            e = F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot);
            if (e->chain_depth >= ESP_TRAIL_SHRINK_DEPTH) {
                u8 id = esp_spawn_deferred((e->esp_id << 24) | (e->variant << 16) | ((e->scale * ESP_TRAIL_CHILD_SCALE_RATIO) / ESP_TRAIL_SCALE_BASE), e->angle_y, F5_PTR(void, e->parent_mtx), e->rel_pos);
                if (id < INVALID_IDX_U8) {
                    do {
                        u32 off = id * sizeof(EspTrailChainSlot);
                        u8 *base = g_esp_slot_pool;
                        EspTrailChainSlot *dst = (EspTrailChainSlot *)(base + off);
                        dst->owner_id = F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->owner_id;
                        dst->chain_depth = F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->chain_depth;
                    } while (0);
                }
            } else {
                u8 id = esp_spawn_deferred((e->esp_id << 24) | (e->variant << 16) | e->scale, e->angle_y, F5_PTR(void, e->parent_mtx), e->rel_pos);
                if (id < INVALID_IDX_U8) {
                    do {
                        u32 off = id * sizeof(EspTrailChainSlot);
                        u8 *base = g_esp_slot_pool;
                        EspTrailChainSlot *dst = (EspTrailChainSlot *)(base + off);
                        dst->owner_id = F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->owner_id;
                        dst->chain_depth = F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->chain_depth;
                    } while (0);
                }
            }
        }
        if (F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->anim_idx >= ESP_TRAIL_DECAY_ANIM_IDX) {
            F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->scale = (F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->scale * ESP_TRAIL_DECAY_SCALE_RATIO) / ESP_TRAIL_SCALE_BASE;
            F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->acc_y = 0;
        }
        if (F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->anim_idx >= ESP_TRAIL_STOP_VEL_ANIM_IDX) {
            F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->vel_y = 0;
        }
    } else if (F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->anim_idx == F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->spawn_anim_idx) {
        u8 id = esp_spawn_deferred((F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->esp_id << 24) | (F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->variant << 16) | F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->scale, F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->angle_y, F5_PTR(void, F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->parent_mtx), F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->rel_pos);
        if (id < INVALID_IDX_U8) {
            do {
                u32 off = id * sizeof(EspTrailChainSlot);
                u8 *base = g_esp_slot_pool;
                EspTrailChainSlot *dst = (EspTrailChainSlot *)(base + off);
                dst->owner_id = F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->owner_id;
                dst->chain_depth = F5_PTR_GET(g_esp_cur_slot, EspTrailChainSlot)->chain_depth;
            } while (0);
        }
    }
}

void esp_cmd_activate_sprite_only(void) {
    F5_PTR_GET(g_esp_cur_slot, EspCountdownSlot)->status_flags = ESP_STATUS_SPRITE_ONLY;
    F5_PTR_GET(g_esp_cur_slot, EspCountdownSlot)->cmd_id = 0;
}

void esp_cmd_spark_shot_beam(void) {
    u16 spawn_ofs[3];
    s32 beam_pos[3];
    Pair8 hitbox = k_esp_spark_shot_hitbox;
    Target3A *tgt;
    s32 dy, dx, dz, step_y;
    u32 dist, steps;
    s32 ang;

    switch (F5_PTR_GET(g_esp_cur_slot, EspSparkBeamSlot)->phase) {
        case ESP_SPARK_PHASE_FIRE_ARCS: {
            s32 ty, dy2;
            s16 tmp_ang;
            F5_PTR_GET(g_esp_cur_slot, EspSparkBeamSlot)->status_flags = F5_PTR_GET(g_esp_cur_slot, EspSparkBeamSlot)->next_flags;
            g_gameloop_muzzle_flash_flag[0] = 1;
            beam_pos[0] = F5_PTR_GET(g_esp_cur_slot, EspSparkBeamSlot)->pos_x;
            beam_pos[1] = F5_PTR_GET(g_esp_cur_slot, EspSparkBeamSlot)->pos_y;
            beam_pos[2] = F5_PTR_GET(g_esp_cur_slot, EspSparkBeamSlot)->pos_z;
            sndmgr_queue_sfx_3d(ESP_SFX_SPARK_SHOT, beam_pos);
            tgt = F5_PTR_GET(g_player_target_actor, Target3A);
            wpn_check_box_hit_enemies(&tgt->x, F5_PTR_GET(g_esp_cur_slot, EspSparkBeamSlot)->angle_y, &hitbox, ESP_SPARK_WPN_HIT_FLAGS);
            ty = tgt->y;
            dy = 0;
            if (beam_pos[1] < ty) {
                dy = (ty - beam_pos[1]) / 5;
            } else if (ty < beam_pos[1]) {
                dy = (beam_pos[1] - ty) / 5;
            }
            dx = tgt->x - F5_PTR_GET(g_esp_cur_slot, EspSparkBeamSlot)->pos_x;
            if (dx < 0) dx = -dx;
            beam_pos[0] = dx;
            dy2 = tgt->y - F5_PTR_GET(g_esp_cur_slot, EspSparkBeamSlot)->pos_y;
            if (dy2 < 0) dy2 = -dy2;
            beam_pos[1] = dy2;
            dz = tgt->z - F5_PTR_GET(g_esp_cur_slot, EspSparkBeamSlot)->pos_z;
            if (dz < 0) dz = -dz;
            beam_pos[2] = dz;
            {
                u32 d1 = gte_sqrt_u32(dx * dx + dz * dz);
                dist = gte_sqrt_u32(beam_pos[1] * beam_pos[1] + d1 * gte_sqrt_u32(beam_pos[0] * beam_pos[0] + beam_pos[2] * beam_pos[2]));
            }
            tmp_ang = sndmgr_atan2_angle(F5_PTR_GET(g_esp_cur_slot, EspSparkBeamSlot)->pos_x, F5_PTR_GET(g_esp_cur_slot, EspSparkBeamSlot)->pos_z, tgt->x, tgt->z);
            steps = dist / ESP_SPARK_ARC_STEP_DIST_U;
            ang = tmp_ang - F5_PTR_GET(g_esp_cur_slot, EspSparkBeamSlot)->angle_y;
            spawn_ofs[0] = F5_PTR_GET(g_esp_cur_slot, EspSparkBeamSlot)->rel_x;
            spawn_ofs[1] = F5_PTR_GET(g_esp_cur_slot, EspSparkBeamSlot)->rel_y;
            spawn_ofs[2] = F5_PTR_GET(g_esp_cur_slot, EspSparkBeamSlot)->rel_z;
            if (steps == 0) {
                steps = 1;
            }
            step_y = (u32)(tgt->y - F5_PTR_GET(g_esp_cur_slot, EspSparkBeamSlot)->pos_y) / steps;
            do {
                u32 idx;
                steps--;
                idx = esp_spawn_deferred(ESP_SPARK_ARC_SPAWN_PARAM, (s16)ang, F5_PTR_GET(g_esp_cur_slot, EspSparkBeamSlot)->mtx_buf, spawn_ofs);
                if (idx < BYTE_MASK_U) {
                    EspSparkArcSlot *e = &((EspSparkArcSlot *)g_esp_slot_pool)[idx];
                    s32 r, v;
                    e->arc_x = ((u8)((actor_rand_u8() & BYTE_MASK_U) % ESP_SPARK_ARC_X_MOD_U)) * ESP_SPARK_ARC_X_STEP - ESP_SPARK_ARC_X_BIAS;
                    e->arc_y = ((u8)((actor_rand_u8() & BYTE_MASK_U) % ESP_SPARK_ARC_Y_MOD_U)) * ESP_SPARK_ARC_Y_STEP - ESP_SPARK_ARC_Y_BIAS;
                    r = ((u8)((actor_rand_u8() & BYTE_MASK_U) % ESP_SPARK_ARC_Z_MOD_U)) * ESP_SPARK_ARC_Z_STEP + ESP_SPARK_ARC_Z_BASE;
                    if (actor_rand_u8() & 2) {
                        s32 d = dy + ANGLE_180;
                        v = r + d;
                    } else {
                        v = r + dy;
                    }
                    e->arc_z = v;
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
            EspSparkBeamSlot *w;
            fade_stop_channel(0);
            w = F5_PTR_GET(g_esp_cur_slot, EspSparkBeamSlot);
            w->sub_cmd = 0;
            w->cmd_id = 0;
            w->status_flags = 0;
            break;
        }
        case ESP_SPARK_PHASE_IDLE:
            break;
    }
    F5_PTR_GET(g_esp_cur_slot, EspSparkBeamSlot)->phase++;
}
