/* ovl01/game/esp_cmd_core.c (17 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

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
    u8 data[0x18];
} EspScriptFrame;
typedef struct {
    u8 pad0[2];
    u8 frame_start;
    u8 pad1[8];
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
    EspAnimPattern *pattern_tbl;
    u8 pad7[4];
    EspScriptFrame *script_frames;
} EspKeyframeSlot;
typedef struct {
    u8 pad0[2]; u8 frame_start; u8 pad3[8]; u8 script_step; u8 padC[6];
    u16 next_flags; u16 next_attr; u16 rand_range; u16 status_flags; u8 pad1A[5];
    u8 script_idx; u8 anim_timer; u8 anim_idx; u8 pad22[8]; u16 attr_flags; u8 pad2C[0x44];
    EspAnimPattern *pattern_tbl; u8 pad74[4]; EspScriptFrame *script_frames;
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
    s16 status_flags;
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
    EspJitterPattern *pattern_tbl;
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
    u8 *pattern_tbl;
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
extern void (*k_esp_cmd_dispatch_table[])(s32);
extern s32 g_sca_query_hit_flags;
extern Pair8 k_esp_spark_shot_hitbox;
extern Target3A *g_player_target_actor;
extern void *g_esp_cur_slot;
extern u8 g_esp_slot_pool[];
extern u8 g_gameloop_muzzle_flash_flag[];

extern s32 camutil_bswap16();
extern u32 actor_rand_u8(void);
extern u8 esp_spawn_deferred(u32, s32, void *, void *);
extern void sndmgr_queue_sfx_3d(u32, s32 *);
extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
extern s32 aot_get_water_height_at(s32, s32);
extern s32 esp_cmd_kill_on_wall_hit();
extern void fade_start_channel(s32, s32, s32, s32);
extern void fade_set_channel_rect(s32, s32, s32, s32);
extern void fade_stop_channel(s32);
extern u32 gte_sqrt_u32(s32);
extern void wpn_check_box_hit_enemies(s32 *, s32, Pair8 *, s32);
extern s16 sndmgr_atan2_angle(s32, s32, s32, s32);

void esp_unpack_script_frame(void *arg0, void *arg1) {
    (*(s32 *)(arg0)) = (s32) (*(s32 *)(arg1));
    (*(s16 *)((s8 *)(arg0) + (4))) = camutil_bswap16((*(s16 *)((s8 *)(arg1) + (4))));
    (*(s16 *)((s8 *)(arg0) + (6))) = camutil_bswap16((*(s16 *)((s8 *)(arg1) + (6))));
    (*(s32 *)((s8 *)(arg0) + (8))) = (s32) (*(s32 *)((s8 *)(arg1) + (8)));
    (*(s16 *)((s8 *)(arg0) + (0xC))) = camutil_bswap16((*(s16 *)((s8 *)(arg1) + (0xC))));
    (*(s16 *)((s8 *)(arg0) + (0xE))) = camutil_bswap16((*(s16 *)((s8 *)(arg1) + (0xE))));
    (*(s16 *)((s8 *)(arg0) + (0x10))) = camutil_bswap16((*(s16 *)((s8 *)(arg1) + (0x10))));
    (*(s16 *)((s8 *)(arg0) + (0x12))) = camutil_bswap16((*(s16 *)((s8 *)(arg1) + (0x12))));
    (*(s16 *)((s8 *)(arg0) + (0x14))) = camutil_bswap16((*(s16 *)((s8 *)(arg1) + (0x14))));
    (*(s16 *)((s8 *)(arg0) + (0x16))) = camutil_bswap16((*(s16 *)((s8 *)(arg1) + (0x16))));
}

void esp_emit_dynamic_light(u8 arg0, u8 arg1, u8 arg2) {
    g_gameloop_ctrl.pos_x = ((EspLightPosView *)g_esp_cur_slot)->pos_x;
    g_gameloop_ctrl.pos_y = ((EspLightPosView *)g_esp_cur_slot)->pos_y;
    g_gameloop_ctrl.pos_z = ((EspLightPosView *)g_esp_cur_slot)->pos_z;
    g_gameloop_ctrl.color_r = arg0;
    g_gameloop_ctrl.color_g = arg1;
    g_gameloop_ctrl.color_b = arg2;
    g_gameloop_ctrl.light_mode = 0;
    g_gameloop_ctrl.light_type = 0x11;
}

void esp_cmd_nop(void) {

}

void esp_cmd_next_keyframe(void) {
    u32 off;
    EspAnimPattern *base;

    ((EspKeyframeSlot *)g_esp_cur_slot)->status_flags = ((EspKeyframeSlot *)g_esp_cur_slot)->next_flags;
    ((EspKeyframeSlot *)g_esp_cur_slot)->attr_flags |= ((EspKeyframeSlot *)g_esp_cur_slot)->next_attr;
    ((EspKeyframeSlot *)g_esp_cur_slot)->anim_idx = ((EspKeyframeSlot *)g_esp_cur_slot)->frame_start;
    off = ((EspKeyframeSlot *)g_esp_cur_slot)->anim_idx * 8;
    base = ((EspKeyframeSlot *)g_esp_cur_slot)->pattern_tbl;
    ((EspKeyframeSlot *)g_esp_cur_slot)->anim_timer = ((EspAnimPattern *)((u8 *)base + off))->duration;
    ((EspKeyframeSlot *)g_esp_cur_slot)->script_idx += ((EspKeyframeSlot *)g_esp_cur_slot)->script_step;
    esp_unpack_script_frame(g_esp_cur_slot, &((EspKeyframeSlot *)g_esp_cur_slot)->script_frames[((EspKeyframeSlot *)g_esp_cur_slot)->script_idx]);
}

void esp_cmd_next_keyframe_rand(void) {
    u32 off;
    EspAnimPattern *base;
    ((EspRandKeyframeSlot *)g_esp_cur_slot)->status_flags = ((EspRandKeyframeSlot *)g_esp_cur_slot)->next_flags;
    ((EspRandKeyframeSlot *)g_esp_cur_slot)->attr_flags |= ((EspRandKeyframeSlot *)g_esp_cur_slot)->next_attr;
    ((EspRandKeyframeSlot *)g_esp_cur_slot)->anim_idx = ((EspRandKeyframeSlot *)g_esp_cur_slot)->frame_start + ((s32)(actor_rand_u8() & 0xFF) % (s32)(((EspRandKeyframeSlot *)g_esp_cur_slot)->rand_range + 1));
    off = ((EspRandKeyframeSlot *)g_esp_cur_slot)->anim_idx * 8;
    base = ((EspRandKeyframeSlot *)g_esp_cur_slot)->pattern_tbl;
    ((EspRandKeyframeSlot *)g_esp_cur_slot)->anim_timer = ((EspAnimPattern *)((u8 *)base + off))->duration;
    ((EspRandKeyframeSlot *)g_esp_cur_slot)->script_idx += ((EspRandKeyframeSlot *)g_esp_cur_slot)->script_step;
    esp_unpack_script_frame(g_esp_cur_slot, &((EspRandKeyframeSlot *)g_esp_cur_slot)->script_frames[((EspRandKeyframeSlot *)g_esp_cur_slot)->script_idx]);
}

void esp_cmd_wait_then_advance(void) {
    u8 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(g_esp_cur_slot) + (3)));
    if (temp_v0 != 0) {
        (*(u8 *)((s8 *)(g_esp_cur_slot) + (3))) = (u8) (temp_v0 - 1);
        return;
    }
    (*(u8 *)((s8 *)(g_esp_cur_slot) + (0x1F))) = (u8) ((*(u8 *)((s8 *)(g_esp_cur_slot) + (0x1F))) + (*(u8 *)((s8 *)(g_esp_cur_slot) + (0xB))));
    esp_unpack_script_frame(g_esp_cur_slot, (void *)((*(s32 *)((s8 *)(g_esp_cur_slot) + (0x78))) + ((*(u8 *)((s8 *)(g_esp_cur_slot) + (0x1F))) * 0x18)));
}

void esp_cmd_wait_then_keyframe(void) {
    u8 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(g_esp_cur_slot) + (3)));
    if (temp_v0 != 0) {
        (*(u8 *)((s8 *)(g_esp_cur_slot) + (3))) = (u8) (temp_v0 - 1);
        return;
    }
    esp_cmd_next_keyframe();
}

void esp_cmd_check_floor_water_hit(void) {
    s32 sp10[3];
    s32 temp_v0;
    s32 res;
    EspFloorCheckSlot *p;

    temp_v0 = aot_get_water_height_at(((EspFloorCheckSlot *)g_esp_cur_slot)->pos_x, ((EspFloorCheckSlot *)g_esp_cur_slot)->pos_z);
    if ((temp_v0 != 0) && (temp_v0 < ((EspFloorCheckSlot *)g_esp_cur_slot)->pos_y)) {
        esp_spawn_deferred(((EspFloorCheckSlot *)g_esp_cur_slot)->scale | 0x1A010000, 0, &k_gte_identity_mtx, &((EspFloorCheckSlot *)g_esp_cur_slot)->pos_x);
        p = (EspFloorCheckSlot *)g_esp_cur_slot;
        p->sub_cmd = 0;
        p->cmd_id = 0;
        p->status_flags = 0;
        if (((EspFloorCheckSlot *)g_esp_cur_slot)->esp_id == 0x1D) {
            k_esp_cmd_dispatch_table[((EspFloorCheckSlot *)g_esp_cur_slot)->hit_cmd]((s32)g_esp_cur_slot);
        }
    } else {
        sp10[0] = ((EspFloorCheckSlot *)g_esp_cur_slot)->pos_x;
        sp10[1] = ((EspFloorCheckSlot *)g_esp_cur_slot)->pos_y;
        sp10[2] = ((EspFloorCheckSlot *)g_esp_cur_slot)->pos_z;
        res = sca_query_floor_ceil_y(sp10, 2, 0x2000, 0);
        if (res < sp10[1]) {
            k_esp_cmd_dispatch_table[((EspFloorCheckSlot *)g_esp_cur_slot)->hit_cmd](res);
            return;
        }
        if (g_sca_query_hit_flags != 0) {
            if (res != ((EspFloorCheckSlot *)g_esp_cur_slot)->last_floor_y) {
                k_esp_cmd_dispatch_table[((EspFloorCheckSlot *)g_esp_cur_slot)->hit_cmd](res);
            } else {
                k_esp_cmd_dispatch_table[((EspFloorCheckSlot *)g_esp_cur_slot)->same_floor_cmd](res);
            }
            return;
        }
        ((EspFloorCheckSlot *)g_esp_cur_slot)->last_floor_y = res;
    }
}

void esp_cmd_countdown_kill(void) {
    EspCountdownSlot *p = (EspCountdownSlot *)g_esp_cur_slot;
    if (p->timer != 0) {
        p->timer -= 1;
        return;
    }
    p->sub_cmd = 0;
    p->cmd_id = 0;
    p->status_flags = 0;
}

void esp_cmd_play_sfx_advance(void) {
    s32 sp10[3];
    u32 id;
    EspSfxSlot *p;

    ((EspSfxSlot *)g_esp_cur_slot)->param_idx += ((EspSfxSlot *)g_esp_cur_slot)->param_step;
    p = (EspSfxSlot *)g_esp_cur_slot;
    id = p->sfx_id;
    sp10[0] = p->pos_x;
    sp10[1] = p->pos_y;
    sp10[2] = p->pos_z;
    id = (id << 16) + 1;
    if (p->alt_sfx_flag != 0) {
        sndmgr_queue_sfx_3d(0x031F0001, sp10);
    } else {
        sndmgr_queue_sfx_3d(id, sp10);
        g_gameloop_muzzle_flash_flag[0] = 1;
    }
    esp_cmd_next_keyframe();
}

void esp_cmd_jitter_scale_and_pos(void) {
    esp_cmd_next_keyframe();
    ((EspJitterSlot *)g_esp_cur_slot)->width += (u8)((u8)actor_rand_u8() % 5U) << 9;
    ((EspJitterSlot *)g_esp_cur_slot)->anim_idx += actor_rand_u8() & 1;
    {
        u8 *q = (u8 *)((EspJitterSlot *)g_esp_cur_slot)->pattern_tbl;
        q += ((EspJitterSlot *)g_esp_cur_slot)->anim_idx * 8;
        ((EspJitterSlot *)g_esp_cur_slot)->anim_timer = q[2];
    }
    ((EspJitterSlot *)g_esp_cur_slot)->rel_x += (s8)((EspJitterSlot *)g_esp_cur_slot)->ofs_x;
    ((EspJitterSlot *)g_esp_cur_slot)->rel_y += (s8)((EspJitterSlot *)g_esp_cur_slot)->ofs_y;
    ((EspJitterSlot *)g_esp_cur_slot)->rel_z += (s8)((EspJitterSlot *)g_esp_cur_slot)->ofs_z;
    ((EspJitterSlot *)g_esp_cur_slot)->scale_x = ((EspJitterSlot *)g_esp_cur_slot)->base_sx + (u8)((u8)actor_rand_u8() % 5U) * 3;
    ((EspJitterSlot *)g_esp_cur_slot)->scale_y = ((EspJitterSlot *)g_esp_cur_slot)->base_sy + (u8)((u8)actor_rand_u8() % 5U) * 3;
}

void esp_cmd_grow_width_wall_kill(void) {
    (*(u16 *)((s8 *)(g_esp_cur_slot) + (4))) = (u16) ((*(u16 *)((s8 *)(g_esp_cur_slot) + (4))) + 0x100);
    esp_cmd_kill_on_wall_hit();
}

void esp_cmd_set_anim_rand_vel(void) {
    EspRandVelSlot *p = (EspRandVelSlot *)g_esp_cur_slot;
    u8 *q;
    p->anim_idx = p->init_anim_idx;
    p->status_flags = 0x8003;
    q = ((EspRandVelSlot *)g_esp_cur_slot)->pattern_tbl;
    q += ((EspRandVelSlot *)g_esp_cur_slot)->anim_idx * 8;
    ((EspRandVelSlot *)g_esp_cur_slot)->anim_timer = q[2];
    if (((EspRandVelSlot *)g_esp_cur_slot)->variant != 6) {
        ((EspRandVelSlot *)g_esp_cur_slot)->vel_z = (actor_rand_u8() & 3) * 5;
        ((EspRandVelSlot *)g_esp_cur_slot)->vel_y -= ((u8)(actor_rand_u8() & 0xFF) % 3U) * 10;
    }
}

void esp_cmd_scale_vel_by_size(void) {
    esp_cmd_next_keyframe();
    ((EspScaleVelSlot *)g_esp_cur_slot)->acc_x = (((EspScaleVelSlot *)g_esp_cur_slot)->acc_x * ((EspScaleVelSlot *)g_esp_cur_slot)->scale) / 3000;
    ((EspScaleVelSlot *)g_esp_cur_slot)->acc_y = (((EspScaleVelSlot *)g_esp_cur_slot)->acc_y * ((EspScaleVelSlot *)g_esp_cur_slot)->scale) / 3000;
    ((EspScaleVelSlot *)g_esp_cur_slot)->acc_z = (((EspScaleVelSlot *)g_esp_cur_slot)->acc_z * ((EspScaleVelSlot *)g_esp_cur_slot)->scale) / 3000;
    ((EspScaleVelSlot *)g_esp_cur_slot)->vel_x = (((EspScaleVelSlot *)g_esp_cur_slot)->vel_x * ((EspScaleVelSlot *)g_esp_cur_slot)->scale) / 3000;
    ((EspScaleVelSlot *)g_esp_cur_slot)->vel_y = (((EspScaleVelSlot *)g_esp_cur_slot)->vel_y * ((EspScaleVelSlot *)g_esp_cur_slot)->scale) / 3000;
    ((EspScaleVelSlot *)g_esp_cur_slot)->vel_z = (((EspScaleVelSlot *)g_esp_cur_slot)->vel_z * ((EspScaleVelSlot *)g_esp_cur_slot)->scale) / 3000;
}

void esp_cmd_trail_chain_spawn(void) {
    if (((EspTrailChainSlot *)g_esp_cur_slot)->chain_mode != 0) {
        if (((EspTrailChainSlot *)g_esp_cur_slot)->chain_depth < 10 && ((EspTrailChainSlot *)g_esp_cur_slot)->anim_idx == ((EspTrailChainSlot *)g_esp_cur_slot)->spawn_anim_idx) {
            EspTrailChainSlot *e;
            ((EspTrailChainSlot *)g_esp_cur_slot)->chain_depth++;
            e = (EspTrailChainSlot *)g_esp_cur_slot;
            if (e->chain_depth >= 6) {
                u8 id = esp_spawn_deferred((e->esp_id << 24) | (e->variant << 16) | ((e->scale * 800) / 1000), e->angle_y, (void *)e->parent_mtx, e->rel_pos);
                if (id < 255) {
                    do {
                        u32 off = id * sizeof(EspTrailChainSlot);
                        u8 *base = g_esp_slot_pool;
                        EspTrailChainSlot *dst = (EspTrailChainSlot *)(base + off);
                        dst->owner_id = ((EspTrailChainSlot *)g_esp_cur_slot)->owner_id;
                        dst->chain_depth = ((EspTrailChainSlot *)g_esp_cur_slot)->chain_depth;
                    } while (0);
                }
            } else {
                u8 id = esp_spawn_deferred((e->esp_id << 24) | (e->variant << 16) | e->scale, e->angle_y, (void *)e->parent_mtx, e->rel_pos);
                if (id < 255) {
                    do {
                        u32 off = id * sizeof(EspTrailChainSlot);
                        u8 *base = g_esp_slot_pool;
                        EspTrailChainSlot *dst = (EspTrailChainSlot *)(base + off);
                        dst->owner_id = ((EspTrailChainSlot *)g_esp_cur_slot)->owner_id;
                        dst->chain_depth = ((EspTrailChainSlot *)g_esp_cur_slot)->chain_depth;
                    } while (0);
                }
            }
        }
        if (((EspTrailChainSlot *)g_esp_cur_slot)->anim_idx >= 19) {
            ((EspTrailChainSlot *)g_esp_cur_slot)->scale = (((EspTrailChainSlot *)g_esp_cur_slot)->scale * 980) / 1000;
            ((EspTrailChainSlot *)g_esp_cur_slot)->acc_y = 0;
        }
        if (((EspTrailChainSlot *)g_esp_cur_slot)->anim_idx >= 21) {
            ((EspTrailChainSlot *)g_esp_cur_slot)->vel_y = 0;
        }
    } else if (((EspTrailChainSlot *)g_esp_cur_slot)->anim_idx == ((EspTrailChainSlot *)g_esp_cur_slot)->spawn_anim_idx) {
        u8 id = esp_spawn_deferred((((EspTrailChainSlot *)g_esp_cur_slot)->esp_id << 24) | (((EspTrailChainSlot *)g_esp_cur_slot)->variant << 16) | ((EspTrailChainSlot *)g_esp_cur_slot)->scale, ((EspTrailChainSlot *)g_esp_cur_slot)->angle_y, (void *)((EspTrailChainSlot *)g_esp_cur_slot)->parent_mtx, ((EspTrailChainSlot *)g_esp_cur_slot)->rel_pos);
        if (id < 255) {
            do {
                u32 off = id * sizeof(EspTrailChainSlot);
                u8 *base = g_esp_slot_pool;
                EspTrailChainSlot *dst = (EspTrailChainSlot *)(base + off);
                dst->owner_id = ((EspTrailChainSlot *)g_esp_cur_slot)->owner_id;
                dst->chain_depth = ((EspTrailChainSlot *)g_esp_cur_slot)->chain_depth;
            } while (0);
        }
    }
}

void esp_cmd_activate_sprite_only(void) {
    (*(u16 *)((s8 *)(g_esp_cur_slot) + (0x18))) = 0xA003;
    (*(s8 *)(g_esp_cur_slot)) = 0;
}

void esp_cmd_spark_shot_beam(void) {
    u16 sp10[3];
    s32 sp18[3];
    Pair8 sp28 = k_esp_spark_shot_hitbox;
    Target3A *tgt;
    s32 dy, dx, dz, step_y;
    u32 dist, steps;
    s32 ang;

    switch (((EspSparkBeamSlot *)g_esp_cur_slot)->phase) {
        case ESP_SPARK_PHASE_FIRE_ARCS: {
            s32 ty, dy2;
            s16 tmp_ang;
            ((EspSparkBeamSlot *)g_esp_cur_slot)->status_flags = ((EspSparkBeamSlot *)g_esp_cur_slot)->next_flags;
            g_gameloop_muzzle_flash_flag[0] = 1;
            sp18[0] = ((EspSparkBeamSlot *)g_esp_cur_slot)->pos_x;
            sp18[1] = ((EspSparkBeamSlot *)g_esp_cur_slot)->pos_y;
            sp18[2] = ((EspSparkBeamSlot *)g_esp_cur_slot)->pos_z;
            sndmgr_queue_sfx_3d(0x01100001, sp18);
            tgt = g_player_target_actor;
            wpn_check_box_hit_enemies(&tgt->x, ((EspSparkBeamSlot *)g_esp_cur_slot)->angle_y, &sp28, 0x3000E);
            ty = tgt->y;
            dy = 0;
            if (sp18[1] < ty) {
                dy = (ty - sp18[1]) / 5;
            } else if (ty < sp18[1]) {
                dy = (sp18[1] - ty) / 5;
            }
            dx = tgt->x - ((EspSparkBeamSlot *)g_esp_cur_slot)->pos_x;
            if (dx < 0) dx = -dx;
            sp18[0] = dx;
            dy2 = tgt->y - ((EspSparkBeamSlot *)g_esp_cur_slot)->pos_y;
            if (dy2 < 0) dy2 = -dy2;
            sp18[1] = dy2;
            dz = tgt->z - ((EspSparkBeamSlot *)g_esp_cur_slot)->pos_z;
            if (dz < 0) dz = -dz;
            sp18[2] = dz;
            {
                u32 d1 = gte_sqrt_u32(dx * dx + dz * dz);
                dist = gte_sqrt_u32(sp18[1] * sp18[1] + d1 * gte_sqrt_u32(sp18[0] * sp18[0] + sp18[2] * sp18[2]));
            }
            tmp_ang = sndmgr_atan2_angle(((EspSparkBeamSlot *)g_esp_cur_slot)->pos_x, ((EspSparkBeamSlot *)g_esp_cur_slot)->pos_z, tgt->x, tgt->z);
            steps = dist / 432U;
            ang = tmp_ang - ((EspSparkBeamSlot *)g_esp_cur_slot)->angle_y;
            sp10[0] = ((EspSparkBeamSlot *)g_esp_cur_slot)->rel_x;
            sp10[1] = ((EspSparkBeamSlot *)g_esp_cur_slot)->rel_y;
            sp10[2] = ((EspSparkBeamSlot *)g_esp_cur_slot)->rel_z;
            if (steps == 0) {
                steps = 1;
            }
            step_y = (u32)(tgt->y - ((EspSparkBeamSlot *)g_esp_cur_slot)->pos_y) / steps;
            do {
                u32 idx;
                steps--;
                idx = esp_spawn_deferred(0x06012600, (s16)ang, ((EspSparkBeamSlot *)g_esp_cur_slot)->mtx_buf, sp10);
                if (idx < 0xFFU) {
                    EspSparkArcSlot *e = &((EspSparkArcSlot *)g_esp_slot_pool)[idx];
                    s32 r, v;
                    e->arc_x = ((u8)((actor_rand_u8() & 0xFFU) % 30U)) * 0xA - 0x96;
                    e->arc_y = ((u8)((actor_rand_u8() & 0xFFU) % 50U)) * 0x28 - 0x3E8;
                    r = ((u8)((actor_rand_u8() & 0xFFU) % 20U)) * 0x1E + 0x338;
                    if (actor_rand_u8() & 2) {
                        s32 d = dy + 0x800;
                        v = r + d;
                    } else {
                        v = r + dy;
                    }
                    e->arc_z = v;
                } else {
                    steps = 0;
                }
                sp10[1] += 0x1B0;
                sp10[0] -= step_y;
            } while (steps != 0);
            fade_start_channel(0x100, 0, 7, 1);
            fade_set_channel_rect(0, 0x2000, 0x8421, 0);
            break;
        }
        case ESP_SPARK_PHASE_FLASH_DIM_1:
            fade_set_channel_rect(0, 0x1800, 0x8421, 0);
            break;
        case ESP_SPARK_PHASE_FLASH_DIM_2:
            fade_set_channel_rect(0, 0x1600, 0x8421, 0);
            break;
        case ESP_SPARK_PHASE_FLASH_OFF_1:
            fade_stop_channel(0);
            break;
        case ESP_SPARK_PHASE_AFTERGLOW_ON:
            fade_start_channel(0x100, 0, 7, 1);
            fade_set_channel_rect(0, 0x1400, 0x8421, 0);
            break;
        case ESP_SPARK_PHASE_AFTERGLOW_DIM:
            fade_set_channel_rect(0, 0x1200, 0x8421, 0);
            break;
        case ESP_SPARK_PHASE_FINISH: {
            EspSparkBeamSlot *w;
            fade_stop_channel(0);
            w = (EspSparkBeamSlot *)g_esp_cur_slot;
            w->sub_cmd = 0;
            w->cmd_id = 0;
            w->status_flags = 0;
            break;
        }
        case ESP_SPARK_PHASE_IDLE:
            break;
    }
    ((EspSparkBeamSlot *)g_esp_cur_slot)->phase++;
}
