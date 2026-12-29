/* Merged Pure-C TU: ovl01/game/ovl01_mod_107 (33 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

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
    u8 pad3;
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
    u8 pad3;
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
    u32 keyframe_tbl;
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

extern EspExplosionHitboxPair k_esp_explosion_hitboxes;
extern s32 k_gte_identity_mtx;
extern void (*k_esp_cmd_dispatch_table[])(void);
extern s32 g_sca_query_hit_flags;
extern SVECTOR k_esp_gas_hit_box;
extern EspFlamethrowerHitbox k_esp_flamethrower_hitbox;
extern s32 g_common_flags;

extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern s32 esp_cmd_init_floor_tracker();
extern s32 col_point_vs_actors(s16 *, s32, s32);
extern void esp_step_active_slot(s32);
extern s32 bitflag_test(void *, s32);

void esp_cmd_acid_round_explosion(void) {
    extern void esp_spawn_deferred(s32, s32, void *, s16 *);
    extern void wpn_check_box_hit_enemies(VECTOR *, s32, void *, s32);
    extern void sndmgr_queue_sfx_3d(s32, VECTOR *);
    extern EspAcidExplodeSlot *g_esp_cur_slot;

    VECTOR pos;
    EspExplosionHitboxPair buf = k_esp_explosion_hitboxes;
    void *ptr;

    pos.x = g_esp_cur_slot->pos_x;
    pos.y = g_esp_cur_slot->pos_y;
    pos.z = g_esp_cur_slot->pos_z;

    switch (g_esp_cur_slot->phase_step) {
    case ESP_ACID_EXPLODE_IMPACT:
        g_esp_cur_slot->phase_step = 1;
        g_esp_cur_slot->be_flg = 0x8403;
        g_esp_cur_slot->cmd_wait = 0;
        g_esp_cur_slot->cmd_id = 0x31;
        sndmgr_queue_sfx_3d(0x01130001, &pos);
        if (!(g_esp_cur_slot->be_flg & 0x80)) {
            wpn_check_box_hit_enemies(&pos, g_esp_cur_slot->dir_y, buf.raw[0], 0x1002000B);
            pos.y += 0x708;
            wpn_check_box_hit_enemies(&pos, g_esp_cur_slot->dir_y, buf.raw[0], 0x1002000B);
        } else {
            wpn_check_box_hit_enemies(&pos, g_esp_cur_slot->dir_y, buf.raw[1], 0x1002000B);
            pos.y += 0x708;
            wpn_check_box_hit_enemies(&pos, g_esp_cur_slot->dir_y, buf.raw[1], 0x1002000B);
        }
        {
            EspAcidExplodeSlot *p = g_esp_cur_slot;
            if (p->mode_flag == 0xFF) {
                p->vel_y = 0xF0;
                p->acc_x = 0;
                p->vel_x = 0;
                p->pos_y -= 0x1D6;
                g_esp_cur_slot->acc_y = 0;
            } else {
                p->acc_x = -0x17;
                p->vel_x = 0;
                p->vel_y = 0xF0;
                g_esp_cur_slot->acc_y = 0;
            }
        }
        esp_spawn_deferred(0x030F2000, g_esp_cur_slot->dir_y, &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
        esp_spawn_deferred(0x040C2000, g_esp_cur_slot->dir_y, &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
        esp_spawn_deferred(0x041D1800, g_esp_cur_slot->dir_y, &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
        break;
    case ESP_ACID_EXPLODE_BURST_1:
        g_esp_cur_slot->phase_step = 2;
        if (g_esp_cur_slot->mode_flag == 0xFF) {
            g_esp_cur_slot->pos_y -= 0x258;
        }
        esp_spawn_deferred(0x031F2000, g_esp_cur_slot->dir_y, &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
        if (g_esp_cur_slot->mode_flag == 0xFF) {
            g_esp_cur_slot->pos_y -= 0x1D6;
        }
        break;
    case ESP_ACID_EXPLODE_BURST_2:
        g_esp_cur_slot->phase_step = 3;
        if (g_esp_cur_slot->mode_flag == 0xFF) {
            g_esp_cur_slot->pos_y -= 0x258;
        }
        esp_spawn_deferred(0x03142000, g_esp_cur_slot->dir_y, &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
        break;
    case ESP_ACID_EXPLODE_BURST_3:
        g_esp_cur_slot->phase_step = 4;
        if (g_esp_cur_slot->mode_flag == 0xFF) {
            g_esp_cur_slot->pos_y -= 0x258;
        }
        esp_spawn_deferred(0x040D2800, g_esp_cur_slot->dir_y, &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
        break;
    case ESP_ACID_EXPLODE_FINISH:
        if (g_esp_cur_slot->mode_flag == 0xFF) {
            g_esp_cur_slot->pos_y -= 0x258;
        }
        esp_spawn_deferred(0x030F2000, g_esp_cur_slot->dir_y, &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
        {
            EspAcidExplodeSlot *p = g_esp_cur_slot;
            p->cmd_id = 0;
            p->cmd_wait = 0;
            p->be_flg = 0;
        }
        break;
    }
}

void esp_cmd_stop_flame_pool_hit(void) {
    extern EspFlamePoolSlot *g_esp_cur_slot;

    EspFlamePoolSlot *p;
    g_esp_cur_slot->sub_cmd_hit = 0x40;
    p = g_esp_cur_slot;
    p->acc_x = 0;
    p->sub_cmd_miss = 0;
    p->vel_x = 0;
    g_esp_cur_slot->phase_step &= ~2;
}

void esp_cmd_acid_drop_impact(void) {
    extern s32 esp_spawn_deferred();
    extern f32 sndmgr_queue_sfx_3d();
    extern EspAcidDropSlot *g_esp_cur_slot;

    s32 sp10[3];
    EspAcidDropSlot *p;
    sp10[0] = g_esp_cur_slot->pos_x;
    sp10[1] = g_esp_cur_slot->pos_y;
    sp10[2] = g_esp_cur_slot->pos_z;
    sndmgr_queue_sfx_3d(0x03060001, sp10);
    esp_spawn_deferred(0x030F1400, 0, &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
    p = g_esp_cur_slot;
    p->acc_y = 0;
    p->acc_x = 0;
    g_esp_cur_slot->vel_y = 0;
    g_esp_cur_slot->vel_x = 0;
    g_esp_cur_slot->cmd_header = 0;
}

void esp_cmd_acid_splash_settle(void) {
    extern s32 esp_spawn_deferred();
    extern f32 sndmgr_queue_sfx_3d();
    extern EspAcidSplashSlot *g_esp_cur_slot;

    s32 sp10[3];
    sp10[0] = g_esp_cur_slot->pos_x;
    sp10[1] = g_esp_cur_slot->pos_y;
    sp10[2] = g_esp_cur_slot->pos_z;
    sndmgr_queue_sfx_3d(0x03040001, sp10);
    g_esp_cur_slot->anim_frame = 0xD;
    g_esp_cur_slot->frame_wait = 2;
    esp_spawn_deferred(0x030F2800, 0, &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
    g_esp_cur_slot->acc_x = g_esp_cur_slot->acc_y = 0;
    g_esp_cur_slot->vel_y = 0;
    g_esp_cur_slot->vel_x = 0;
    g_esp_cur_slot->be_flg = 0xB001;
    g_esp_cur_slot->cmd_header = 0;
}

void esp_cmd_acid_proj_fly_check(void) {
    extern EspHitActor *wpn_check_radius_hit_players(s32 *, s32, s32);
    extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
    extern s32 aot_get_water_height_at(s32, s32);
    extern void sndmgr_queue_sfx_3d(s32, s32 *);
    extern EspAcidProjSlot *g_esp_cur_slot;

    s32 sp10[3];
    s32 v;
    EspHitActor *hit;

    sp10[0] = g_esp_cur_slot->pos_x;
    sp10[1] = g_esp_cur_slot->pos_y;
    sp10[2] = g_esp_cur_slot->pos_z;
    v = aot_get_water_height_at(g_esp_cur_slot->pos_x, g_esp_cur_slot->pos_z);
    if (v != 0 && v < g_esp_cur_slot->pos_y) {
        k_esp_cmd_dispatch_table[g_esp_cur_slot->sub_cmd_hit]();
        return;
    }
    v = sca_query_floor_ceil_y(sp10, 2, 0x2000, 0);
    hit = wpn_check_radius_hit_players(sp10, 0x1F4, 5);
    if (hit != NULL) {
        s32 a0 = 0x03060000;
        if (hit->be_flg & 0x2000) {
            a0 = 0x03160000;
        }
        sndmgr_queue_sfx_3d(a0 | 1, sp10);
        if (hit->actor_id < 0x10U) {
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(0xE, 0xB4, 0x3C, 0);
        }
    } else {
        if (v < sp10[1]) {
            k_esp_cmd_dispatch_table[g_esp_cur_slot->sub_cmd_hit]();
            return;
        }
        if (g_sca_query_hit_flags != 0) {
            if (v != g_esp_cur_slot->prev_floor_y) {
                k_esp_cmd_dispatch_table[g_esp_cur_slot->sub_cmd_hit]();
            } else {
                k_esp_cmd_dispatch_table[g_esp_cur_slot->sub_cmd_miss]();
            }
        }
        g_esp_cur_slot->prev_floor_y = v;
    }
}

void esp_cmd_init_acid_floor_track(void) {
    extern s32 g_esp_cur_slot;

    esp_cmd_init_floor_tracker();
    (*(s8 *)((s8 *)(g_esp_cur_slot) + (1))) = 0x38;
    (*(u16 *)((s8 *)(g_esp_cur_slot) + (0x46))) = (u16) (*(u16 *)((s8 *)(g_esp_cur_slot) + (0x12)));
}

void esp_cmd_stretch_tall_narrow(void) {
    extern EspStretchSlot *g_esp_cur_slot;

    EspStretchSlot *p = g_esp_cur_slot;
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
    extern void esp_spawn_deferred(s32, s32, void *, s16 *);
    extern EspGlobHitActor *wpn_check_radius_hit_players(s32 *, s32, s32);
    extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
    extern s32 aot_get_water_height_at(s32, s32);
    extern EspPoisonGameState g_game_state;
    extern EspAcidGlobSlot *g_esp_cur_slot;

    s32 sp10[3];
    s32 pad[1];
    EspGlobHitActor *hit;
    s32 y;
    (void)&pad;

    sp10[0] = g_esp_cur_slot->pos_x;
    sp10[1] = g_esp_cur_slot->pos_y;
    sp10[2] = g_esp_cur_slot->pos_z;
    hit = wpn_check_radius_hit_players(sp10, 0x258, 0x14);
    if (hit != NULL) {
        if (hit->actor_id < 0x10U) {
            if (g_esp_cur_slot->sub_id_flags & 8) {
                g_game_state.player_poison_timer = 0x1518;
                g_game_state.player_poison_tick = 0x1E;
                g_game_state.player_invuln_flg |= 0x80;
            }
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(0xE, 0xB4, 0x3C, 0);
        } else if (g_esp_cur_slot->sub_id_flags & 8) {
            g_game_state.partner_poison_flg |= 1;
        }
        k_esp_cmd_dispatch_table[g_esp_cur_slot->sub_cmd_hit]();
        return;
    }
    y = aot_get_water_height_at(g_esp_cur_slot->pos_x, g_esp_cur_slot->pos_z);
    if (y != 0 && y < g_esp_cur_slot->pos_y) {
        esp_spawn_deferred(0x030F2800, 0, &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
        k_esp_cmd_dispatch_table[g_esp_cur_slot->sub_cmd_hit]();
        return;
    }
    sp10[0] = g_esp_cur_slot->pos_x;
    sp10[1] = g_esp_cur_slot->pos_y + 700;
    sp10[2] = g_esp_cur_slot->pos_z;
    y = sca_query_floor_ceil_y(sp10, 2, 0x2000, 0);
    if (y < sp10[1]) {
        esp_spawn_deferred(0x030F2800, 0, &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
        k_esp_cmd_dispatch_table[g_esp_cur_slot->sub_cmd_hit]();
        return;
    }
    if (g_sca_query_hit_flags != 0) {
        if (y != g_esp_cur_slot->prev_floor_y) {
            k_esp_cmd_dispatch_table[g_esp_cur_slot->sub_cmd_hit]();
        } else {
            k_esp_cmd_dispatch_table[g_esp_cur_slot->sub_cmd_miss]();
        }
    }
    g_esp_cur_slot->prev_floor_y = y;
}

void esp_cmd_acid_puddle_shrink(void) {
    extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
    extern s32 aot_get_water_height_at(s32, s32);
    extern EspAcidPuddleSlot *g_esp_cur_slot;

    s32 sp10[3];
    s32 pad[1];
    s32 v;
    (void)&pad;

    v = aot_get_water_height_at(g_esp_cur_slot->pos_x, g_esp_cur_slot->pos_z);
    if (v != 0 && v < g_esp_cur_slot->pos_y) {
        g_esp_cur_slot->acc_y = 0;
        g_esp_cur_slot->vel_y = 0;
        g_esp_cur_slot->pos_y = v;
    }
    sp10[0] = g_esp_cur_slot->pos_x;
    sp10[1] = g_esp_cur_slot->pos_y;
    sp10[2] = g_esp_cur_slot->pos_z;
    if (sca_query_floor_ceil_y(sp10, 2, 0x2000, 0) < sp10[1]) {
        g_esp_cur_slot->acc_y = 0;
        g_esp_cur_slot->vel_y = 0;
    }
    if (g_esp_cur_slot->scale_y >= 0x1001U) {
        EspAcidPuddleSlot *p;
        s32 v4;
        s32 v6;
        g_esp_cur_slot->cmd_wait = 0;
        g_esp_cur_slot->cmd_id = 0x39;
        p = g_esp_cur_slot;
        v4 = p->scale_x;
        v6 = p->scale_y;
        p->scale_x = v4 + v4 / 10;
        p->scale_y = v6 - (v6 * 300) / 1000;
    } else {
        EspAcidPuddleSlot *p = g_esp_cur_slot;
        s32 v3a = p->base_scale;
        p->scale_x = 0x1100;
        p->scale_y = 0xA00;
        p->base_scale = v3a + (v3a * 30) / 100;
        esp_cmd_acid_splash_settle();
    }
}

void esp_cmd_smoke_puff_lifecycle(void) {
    extern u8 actor_rand_u8(void);
    extern EspSmokePuffSlot *g_esp_cur_slot;

    switch (g_esp_cur_slot->sub_phase) {
    case ESP_SMOKE_PUFF_KILL:
        g_esp_cur_slot->be_flg = g_esp_cur_slot->cmd_wait = 0;
        break;
    case ESP_SMOKE_PUFF_SHRINK:
        if (g_esp_cur_slot->phase_timer != 0) {
            g_esp_cur_slot->phase_timer--;
            g_esp_cur_slot->scale_x = (g_esp_cur_slot->scale_x * 880) / 1000;
            g_esp_cur_slot->scale_y = (g_esp_cur_slot->scale_y * 800) / 1000;
        } else {
            g_esp_cur_slot->sub_phase = 0;
        }
        break;
    case ESP_SMOKE_PUFF_GROW:
        if (g_esp_cur_slot->phase_timer != 0) {
            g_esp_cur_slot->phase_timer--;
            g_esp_cur_slot->scale_x = (g_esp_cur_slot->scale_x * 1010) / 1000;
            g_esp_cur_slot->scale_y = (g_esp_cur_slot->scale_y * 1007) / 1000;
        } else {
            g_esp_cur_slot->sub_phase = 1;
            g_esp_cur_slot->phase_timer = (actor_rand_u8() & 1) + 2;
        }
        break;
    }
}

void esp_cmd_init_smoke_puff_timer(void) {
    extern s32 actor_rand_u8();
    extern s32 esp_cmd_next_keyframe_rand();
    extern s32 g_esp_cur_slot;

    esp_cmd_next_keyframe_rand();
    (*(s8 *)((s8 *)(g_esp_cur_slot) + (0x1B))) = 2;
    (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x42))) = (s16) ((actor_rand_u8() & 3) + 0xA);
}

void esp_cmd_grow_scale_step(void) {
    extern s32 g_esp_cur_slot;

    (*(u16 *)((s8 *)(g_esp_cur_slot) + (0x3A))) = (u16) ((*(u16 *)((s8 *)(g_esp_cur_slot) + (0x3A))) + 0x87);
}

void esp_cmd_gas_hit_player_check(void) {
    extern void esp_spawn_deferred(s32, s32, void *, s16 *);
    extern EspGasHitActor *wpn_check_radius_hit_players(EspGasVec3i *, s32, s32);
    extern void sndmgr_queue_sfx_3d(s32, EspGasVec3i *);
    extern EspGasCloudSlot *g_esp_cur_slot;

    EspGasVec3i v;
    SVECTOR s = k_esp_gas_hit_box;
    EspGasHitActor *p;

    if (g_esp_cur_slot->anim_frame >= 6) {
        v.vx = g_esp_cur_slot->pos_x;
        v.vy = g_esp_cur_slot->pos_y;
        v.vz = g_esp_cur_slot->pos_z;
        p = wpn_check_radius_hit_players(&v, 500, 5);
        if (p != NULL) {
            sndmgr_queue_sfx_3d(0x031D0001, &v);
            esp_spawn_deferred(0x030F2000, g_esp_cur_slot->dir_y, &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
            if (p->actor_id < 16) {
                pad_rumble_add_small(8, 0);
                pad_rumble_add_ramp(14, 180, 60, 0);
            }
        }
    }
}

void esp_cmd_spawn_electric_column(void) {
    extern u8 actor_rand_u8(void);
    extern u8 esp_spawn_deferred(s32, s32, void *, EspElecVec3s *);
    extern EspElecColumnSlot *g_esp_cur_slot;
    extern EspElecPoolSlot g_esp_slot_pool[];
    extern u8 g_gameloop_muzzle_flash_flag[1];

    EspElecVec3s pos;
    s32 pad[4];
    s32 i;
    EspElecPoolSlot *p;
    u32 idx;

    g_gameloop_muzzle_flash_flag[0] = 1;
    pos.vx = g_esp_cur_slot->local_x;
    pos.vy = g_esp_cur_slot->local_y;
    pos.vz = g_esp_cur_slot->local_z;
    i = 19;
    do {
        i--;
        idx = esp_spawn_deferred(0x06042000, g_esp_cur_slot->dir_y, &g_esp_cur_slot->world_mtx_origin, &pos);
        if (idx < 0xFFU) {
            p = &g_esp_slot_pool[idx];
            p->rot_y = (u8)(actor_rand_u8() % 50U) * 40 - 1000;
            p->rot_z = (actor_rand_u8() & 2) ? 0x400 : 0xC00;
        } else {
            i = 0;
        }
        pos.vy += 432;
    } while (i != 0);
    g_esp_cur_slot->be_flg = g_esp_cur_slot->cmd_wait = g_esp_cur_slot->cmd_id = 0;
}

void esp_cmd_hide_on_wall_hit(void) {
    extern s32 sca_query_floor_ceil_y();
    extern s32 g_esp_cur_slot;

    s32 sp10[3];
    sp10[0] = (s32) (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x34)));
    sp10[1] = (s32) (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x36)));
    sp10[2] = (s32) (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x38)));
    sca_query_floor_ceil_y(sp10, 2, 0x80, 1);
    if (g_sca_query_hit_flags != 0) {
        (*(u16 *)((s8 *)(g_esp_cur_slot) + (0x18))) = (u16) ((*(u16 *)((s8 *)(g_esp_cur_slot) + (0x18))) & 0xDFFF);
    }
}

void esp_cmd_stop_vertical_motion(void) {
    extern EspVertStopSlot *g_esp_cur_slot;

    EspVertStopSlot *p = g_esp_cur_slot;
    p->acc_y = 0;
    p->sub_cmd_hit = 0;
    p->vel_y = 0;
    p->pos_y = p->floor_y_cap;
    g_esp_cur_slot->cmd_id = 0;
    g_esp_cur_slot->phase_step &= 0xFFFE;
}

void esp_cmd_periodic_drip_cycle(void) {
    extern u8 actor_rand_u8(void);
    extern EspDripCycleSlot *g_esp_cur_slot;

    if (g_esp_cur_slot->sub_cmd_miss != 0) {
        g_esp_cur_slot->sub_cmd_miss--;
        if (g_esp_cur_slot->sub_cmd_miss == 0) {
            g_esp_cur_slot->be_flg |= 0x2003;
            g_esp_cur_slot->scale_x = g_esp_cur_slot->scale_y = g_esp_cur_slot->base_scale - (u8)(actor_rand_u8() % 10U) * 10;
        }
    } else if (g_esp_cur_slot->anim_frame == g_esp_cur_slot->sub_cmd_hit) {
        g_esp_cur_slot->anim_frame = g_esp_cur_slot->mode_flag;
        g_esp_cur_slot->frame_wait = ((EspKeyframeEntry *)((u32)g_esp_cur_slot->keyframe_tbl + (u32)(g_esp_cur_slot->anim_frame << 3)))->duration;
        g_esp_cur_slot->be_flg &= ~0x2003;
        g_esp_cur_slot->sub_cmd_miss = (actor_rand_u8() % 50U) + 50;
    }
}

void esp_cmd_check_player_y_stretch(void) {
    extern EspPlayerHeightGameState g_game_state;
    extern EspPlayerYStretchSlot *g_esp_cur_slot;

    s32 pad[1];
    s32 v;

    if (g_game_state.player_pos_y + g_game_state.player_height_ofs - 1000 < g_esp_cur_slot->pos_y) {
        k_esp_cmd_dispatch_table[g_esp_cur_slot->sub_cmd_hit]();
        return;
    }
    if (g_esp_cur_slot->sub_phase < 20) {
        g_esp_cur_slot->scale_x += (g_esp_cur_slot->scale_x * 38) / 1000;
        g_esp_cur_slot->sub_phase++;
    } else {
        u16 t = g_esp_cur_slot->scale_x;
        if (((u32)t << 1) & 1U) {
            g_esp_cur_slot->scale_x = t;
            k_esp_cmd_dispatch_table[0]();
        }
    }
    v = g_esp_cur_slot->scale_y;
    g_esp_cur_slot->scale_y = v + v / 200;
}

void esp_cmd_surface_splash_spawn(void) {
    extern u8 esp_spawn_deferred(s32, s32, void *, void *);
    extern s32 aot_get_water_height_at(s32, s32);
    extern EspSurfaceSplashSlot *g_esp_cur_slot;
    extern EspSurfaceSplashPoolSlot g_esp_slot_pool[];

    s32 y = aot_get_water_height_at(g_esp_cur_slot->pos_x, g_esp_cur_slot->pos_z);
    s32 idx;

    if (g_esp_cur_slot->pos_y < y) {
        EspSurfaceSplashSlot *p = g_esp_cur_slot;
        p->cmd_id = 0;
        p->cmd_wait = 0;
        p->be_flg = 0;
        idx = esp_spawn_deferred(((g_esp_cur_slot->base_scale * 0x8C) / 100) | 0x0F010000, g_esp_cur_slot->dir_y, &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
        if (idx < 0xFF) {
            g_esp_slot_pool[idx].sub_cmd_hit = 3;
        }
    }
}

#define SET_ANIM(id) \
    g_esp_cur_slot->anim_frame = (id); \
    _t70 = (EspWaterKeyframe *)g_esp_cur_slot->keyframe_tbl; \
    _t70 += g_esp_cur_slot->anim_frame; \
    g_esp_cur_slot->frame_wait = _t70->duration;
static __inline__ s16 sub_s16(u16 a, s32 b) {
    return a - b;
}

static __inline__ s16 add_s16(u16 a, s32 b) {
    return a + b;
}

void esp_cmd_water_drop_actor_hit(void) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_deferred(u32, s16, void *, s16 *);
    extern s32 sca_query_floor_ceil_y(EspWaterVec3i *, s32, s32, s32);
    extern s32 aot_get_water_height_at(s16, s16);
    extern EspWaterDropSlot *g_esp_cur_slot;

    EspWaterVec3i vec;
    s32 y;
    EspWaterKeyframe *_t70;

    if (g_esp_cur_slot->anim_frame == 10) {
        SET_ANIM(6);
    }
    if (col_point_vs_actors(&g_esp_cur_slot->pos_x, 150, 1 << (s16)(g_esp_cur_slot->pos_y / -1800)) != 0) {
        if (y == 2) {
            pad_rumble_add_ramp(4, 120, 20, 0);
        }
        SET_ANIM(11);
        {
            EspWaterDropSlot *p = g_esp_cur_slot;
            p->cmd_id = 0;
            p->cmd_wait = 0;
            p->scale_y = 0x1000;
        }
        g_esp_cur_slot->vel_y = 0;
        g_esp_cur_slot->acc_y = 0;
        {
            u32 a = (g_esp_cur_slot->base_scale + ((actor_rand_u8() & 7) << 7)) | 0x1A000000;
            u32 r = actor_rand_u8();
            esp_spawn_deferred(a, sub_s16(g_esp_cur_slot->dir_y, (u8)((u8)r % 10) * 12 - 624), &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
        }
        {
            u32 a = (g_esp_cur_slot->base_scale + ((actor_rand_u8() & 7) << 7)) | 0x1A000000;
            u32 r = actor_rand_u8();
            esp_spawn_deferred(a, add_s16(g_esp_cur_slot->dir_y, (u8)((u8)r % 10) * 12 + 3472), &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
        }
    } else {
        g_esp_cur_slot->scale_y += 120;
        y = aot_get_water_height_at(g_esp_cur_slot->pos_x, g_esp_cur_slot->pos_z);
        if (y != 0 && y < g_esp_cur_slot->pos_y) {
            SET_ANIM(11);
            {
                EspWaterDropSlot *p = g_esp_cur_slot;
                p->cmd_id = 0;
                p->cmd_wait = 0;
                p->scale_y = 0x1000;
            }
            g_esp_cur_slot->vel_y = 0;
            g_esp_cur_slot->acc_y = 0;
        }
        vec.vx = g_esp_cur_slot->pos_x;
        vec.vy = g_esp_cur_slot->pos_y;
        vec.vz = g_esp_cur_slot->pos_z;
        y = sca_query_floor_ceil_y(&vec, 2, 0x2000, 1);
        if (y < g_esp_cur_slot->pos_y) {
            SET_ANIM(8);
            {
                EspWaterDropSlot *p = g_esp_cur_slot;
                p->cmd_id = 0;
                p->cmd_wait = 0;
            }
            g_esp_cur_slot->vel_y = 0;
            g_esp_cur_slot->acc_y = 0;
            g_esp_cur_slot->pos_y = y;
        }
    }
}

static inline u32 bit_or(u32 a, u32 b) { return a | b; }

void esp_cmd_continuous_blood_spray(void) {
    extern u8 actor_rand_u8(void);
    extern void esp_spawn_deferred(u32, s32, s32, void *);
    extern EspBloodSpraySlot *g_esp_cur_slot;

    u8 s4 = g_esp_cur_slot->sub_id_flags & 0xF8;
    EspBloodSpraySlot *p;
    u32 id;

    switch (g_esp_cur_slot->sub_cmd_hit) {
    case ESP_BLOOD_SPRAY_INIT:
        g_esp_cur_slot->be_flg = 0x8002;
        g_esp_cur_slot->sub_cmd_hit = 1;
        g_esp_cur_slot->sub_cmd_miss = 0x5A;
    case ESP_BLOOD_SPRAY_EMIT:
        p = g_esp_cur_slot;
        if (p->sub_cmd_miss != 0) {
            esp_spawn_deferred(bit_or((((u8)(actor_rand_u8() % 3U)) + s4) << 16, g_esp_cur_slot->base_scale | 0x26000000), (s16)(g_esp_cur_slot->dir_y + ((u8)(actor_rand_u8() % 30U)) * 0x190), g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->local_x);
            esp_spawn_deferred(bit_or((((u8)(actor_rand_u8() % 3U)) + s4) << 16, g_esp_cur_slot->base_scale | 0x26000000), (s16)(g_esp_cur_slot->dir_y + ((u8)(actor_rand_u8() % 30U)) * 0x190), g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->local_x);
            esp_spawn_deferred(bit_or((((u8)(actor_rand_u8() % 3U)) + s4) << 16, g_esp_cur_slot->base_scale | 0x26000000), (s16)(g_esp_cur_slot->dir_y + ((u8)(actor_rand_u8() % 30U)) * 0x190), g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->local_x);
            if (g_esp_cur_slot->sub_cmd_miss < 0x41) {
                g_esp_cur_slot->base_scale = (g_esp_cur_slot->base_scale * 955) / 1000;
            }
            g_esp_cur_slot->sub_cmd_miss--;
        } else {
            p->cmd_id = 0;
            p->cmd_wait = 0;
            p->be_flg = 0;
        }
        break;
    }
}

void esp_cmd_flamethrower_jet_hit(void) {
    extern s32 actor_rand_u8(void);
    extern void esp_spawn_deferred(s32, s32, void *, s16 *);
    extern s32 wpn_check_box_hit_enemies(VECTOR *, s32, EspFlamethrowerHitbox *, s32);
    extern s32 sca_query_floor_ceil_y(VECTOR *, s32, s32, s32);
    extern s32 aot_get_water_height_at(s32, s32);
    extern EspFlameHitGameState g_game_state;
    extern EspFlameJetSlot *g_esp_cur_slot;
    extern u8 g_gameloop_muzzle_flash_flag;

    VECTOR pos;
    EspFlamethrowerHitbox buf = k_esp_flamethrower_hitbox;
    s32 hit;
    s32 y;

    g_gameloop_muzzle_flash_flag = 1;
    g_esp_cur_slot->sub_cmd_hit--;
    if (g_esp_cur_slot->sub_cmd_hit == 0) {
        g_esp_cur_slot->acc_y = -10;
    }
    if (g_esp_cur_slot->sub_cmd_miss != 0) {
        if (g_esp_cur_slot->sub_cmd_hit == 3) {
            esp_spawn_deferred(0x040C2000, 0, &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
            if (hit == 2) {
                esp_spawn_deferred(((((u8)actor_rand_u8() % 5U) & 0xFF) * 100 + 0x2100) | 0x05060000, 0, &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
            }
        }
        return;
    }
    pos.x = g_esp_cur_slot->pos_x;
    pos.y = g_esp_cur_slot->pos_y;
    pos.z = g_esp_cur_slot->pos_z;
    hit = 0;
    y = aot_get_water_height_at(g_esp_cur_slot->pos_x, g_esp_cur_slot->pos_x);
    if (y != 0 && y < g_esp_cur_slot->pos_y) {
        g_esp_cur_slot->base_scale = (g_esp_cur_slot->base_scale * 65) / 100;
        esp_spawn_deferred(0x030F2000, hit, &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
        hit = 3;
    }
    if (wpn_check_box_hit_enemies(&pos, g_esp_cur_slot->dir_y, &buf, 0x20010) != 0) {
        g_game_state.flame_hit_x = g_esp_cur_slot->pos_x;
        g_game_state.flame_hit_y = g_esp_cur_slot->pos_y;
        g_game_state.flame_hit_z = g_esp_cur_slot->pos_z;
        hit = 2;
    }
    if (sca_query_floor_ceil_y(&pos, 2, 0x2000, 0) < pos.y) {
        hit = 1;
    }
    if (g_sca_query_hit_flags != 0) {
        g_esp_cur_slot->base_scale = (g_esp_cur_slot->base_scale * 70) / 100;
        hit = 1;
    }
    if (hit != 0) {
        g_esp_cur_slot->acc_x = g_esp_cur_slot->vel_x = 0;
        g_esp_cur_slot->acc_y = 0;
        g_esp_cur_slot->anim_frame = 12;
        { u8 *t = (u8 *)g_esp_cur_slot->keyframe_tbl + (g_esp_cur_slot->anim_frame << 3); g_esp_cur_slot->frame_wait = t[2]; }
        g_esp_cur_slot->vel_y = 20;
        g_esp_cur_slot->sub_cmd_hit = 6;
        g_esp_cur_slot->sub_cmd_miss = 1;
    }
}

void esp_cmd_water_stream_prewarm(void) {
    extern u32 esp_spawn_deferred(u32, s32, void *, void *);
    extern void esp_cmd_next_keyframe(void);
    extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
    extern s32 aot_get_water_height_at(s32, s32);
    extern EspWaterStreamSlot *g_esp_cur_slot;
    extern EspWaterStreamSlot g_esp_slot_pool[];

    s32 sp10[3];
    EspWaterStreamSlot *saved;
    s32 i;
    s32 j;
    u32 idx;
    s32 h1;
    s32 h2;

    esp_cmd_next_keyframe();
    saved = g_esp_cur_slot;
    i = 1;
    do {
        i++;
        if (!(i & 3)) {
            idx = esp_spawn_deferred(saved->base_scale | 0x1C020000, saved->dir_y, &k_gte_identity_mtx, saved->local_x) & 0xFF;
            if (idx < 0xFF) {
                g_esp_cur_slot = &g_esp_slot_pool[idx];
                j = i;
                do {
                    esp_step_active_slot(1);
                    g_esp_cur_slot->phase_step = 0;
                    j--;
                } while (j != 0);
                g_esp_cur_slot->be_flg = 0xB003;
                g_esp_cur_slot->phase_step = 6;
                g_esp_cur_slot->cmd_wait = 0;
                g_esp_cur_slot->cmd_id = 0x44;
                sp10[0] = g_esp_cur_slot->pos_x;
                sp10[1] = g_esp_cur_slot->pos_y;
                sp10[2] = g_esp_cur_slot->pos_z;
                h1 = aot_get_water_height_at(g_esp_cur_slot->pos_x, g_esp_cur_slot->pos_z);
                h2 = sca_query_floor_ceil_y(sp10, 2, 0x2000, 1);
                if (h1 != 0) {
                    if (h1 < g_esp_cur_slot->pos_y) {
                        EspWaterStreamSlot *p;
                        g_esp_cur_slot->anim_frame = 10;
                        p = g_esp_cur_slot;
                        p->cmd_id = 0;
                        p->cmd_wait = 0;
                        p->scale_y = 0x1000;
                        g_esp_cur_slot->vel_y = 0;
                        g_esp_cur_slot->acc_y = 0;
                        i = 0;
                    }
                } else {
                    if (h2 < g_esp_cur_slot->pos_y) {
                        EspWaterStreamSlot *p;
                        g_esp_cur_slot->anim_frame = 10;
                        p = g_esp_cur_slot;
                        p->cmd_id = 0;
                        p->cmd_wait = 0;
                        p->scale_y = 0x1000;
                        g_esp_cur_slot->vel_y = 0;
                        g_esp_cur_slot->acc_y = 0;
                        i = 0;
                    }
                }
            } else {
                i = 0;
            }
        }
    } while (i != 0);
    g_esp_cur_slot = saved;
    saved->cmd_wait = 0x55;
    saved->be_flg = 0x8000;
    g_esp_cur_slot->cmd_id = 0;
}

void esp_cmd_jitter_scale_and_rot(void) {
    extern u8 actor_rand_u8(void);
    extern void esp_cmd_next_keyframe(void);
    extern EspJitterSlot *g_esp_cur_slot;

    esp_cmd_next_keyframe();
    g_esp_cur_slot->scale_x += (u8)(actor_rand_u8() % 5) << 9;
    g_esp_cur_slot->anim_frame += actor_rand_u8() & 1;
    g_esp_cur_slot->frame_wait = *(u8 *)(g_esp_cur_slot->keyframe_tbl + (g_esp_cur_slot->anim_frame << 3) + 2);
    g_esp_cur_slot->rot_x = g_esp_cur_slot->phase_step + (u8)(actor_rand_u8() % 5) * 3;
    g_esp_cur_slot->rot_y = g_esp_cur_slot->prev_floor_y + (u8)(actor_rand_u8() % 5) * 3;
    g_esp_cur_slot->sub_cmd_hit = 4;
}

void esp_cmd_slow_down_at_frame(void) {
    extern EspSlowDownSlot *g_esp_cur_slot;

    if (g_esp_cur_slot->anim_frame == g_esp_cur_slot->sub_cmd_hit) {
        EspSlowDownSlot *p;
        g_esp_cur_slot->acc_y = -1;
        g_esp_cur_slot->acc_x = -3;
        p = g_esp_cur_slot;
        p->cmd_wait = 0;
        p->vel_x /= 2;
    }
}

void esp_cmd_radial_splash_burst_10(void) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_deferred(u32, s16, s32, void *);
    extern EspRadialBurstSlot *g_esp_cur_slot;

    s32 i = 10;
    u32 flags;
    EspRadialBurstSlot *p;

    flags = (g_esp_cur_slot->sub_id_flags & 0xF8) << 16;
    do {
        u8 r;
        EspRadialBurstSlot *q;
        u32 a0;
        i--;
        p = g_esp_cur_slot;
        do {
        } while (0);
        r = (actor_rand_u8() & 0xFF) % 30U;
        q = g_esp_cur_slot;
        a0 = q->base_scale | 0x1A000000;
        esp_spawn_deferred(
            flags | a0,
            q->dir_y + (s16)(r * 400),
            q->parent_mtx,
            &q->local_x
        );
    } while (i != 0);
    p = g_esp_cur_slot;
    p->cmd_id = 0;
    p->cmd_wait = 0;
    p->be_flg = 0;
}

void esp_cmd_room_flag_steam_jet(void) {
    extern u8 esp_spawn_deferred(u32, s16, s32, void *);
    extern EspSteamJetSlot *g_esp_cur_slot;
    extern EspSteamJetSlot g_esp_slot_pool[];

    u32 id;
    EspSteamJetSlot *e;

    if (bitflag_test(&g_common_flags, 0x76) != 0) {
        if (++g_esp_cur_slot->prev_floor_y >= 0x5B) {
            EspSteamJetSlot *p = g_esp_cur_slot;
            p->cmd_id = 0;
            p->cmd_wait = 0;
            p->be_flg = 0;
        } else if ((u16)(g_esp_cur_slot->phase_step % 5) == 0) {
            g_esp_cur_slot->scale_x = (g_esp_cur_slot->scale_x * 80) / 100;
            id = esp_spawn_deferred((g_esp_cur_slot->esp_id << 24) | 0x10000 | g_esp_cur_slot->base_scale, g_esp_cur_slot->dir_y, g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->local_x);
            if (id < 0xFF) {
                e = (EspSteamJetSlot *)((u32)(id * sizeof(EspSteamJetSlot)) + (u32)g_esp_slot_pool);
                e->be_flg = 0xB803;
                e->scale_x = g_esp_cur_slot->scale_x;
            }
        }
    } else {
        g_esp_cur_slot->be_flg = 0x8000;
        if ((u16)(g_esp_cur_slot->phase_step % 5) == 0) {
            u32 id2 = esp_spawn_deferred((g_esp_cur_slot->esp_id << 24) | 0x10000 | g_esp_cur_slot->base_scale, g_esp_cur_slot->dir_y, g_esp_cur_slot->parent_mtx, &g_esp_cur_slot->local_x);
            if (id2 < 0xFF) {
                e = (EspSteamJetSlot *)((u32)(id2 * sizeof(EspSteamJetSlot)) + (u32)g_esp_slot_pool);
                e->be_flg = 0xB803;
            }
        }
    }
    g_esp_cur_slot->phase_step++;
}

void esp_cmd_poison_aura_hit_check(void) {
    extern void esp_spawn_deferred(s32, s32, void *, s16 *);
    extern u8 *wpn_check_radius_hit_players(s32 *, s32, s32);
    extern EspAuraGameState g_game_state;
    extern EspPoisonAuraSlot *g_esp_cur_slot;

    s32 sp10[3];
    u8 *p;

    sp10[0] = g_esp_cur_slot->pos[0];
    sp10[1] = g_esp_cur_slot->pos[1];
    sp10[2] = g_esp_cur_slot->pos[2];
    p = wpn_check_radius_hit_players(sp10, 0x12C, 5);
    if (p != NULL) {
        if (p[8] < 0x10U) {
            g_game_state.player_poison_timer = 0x1518;
            g_game_state.player_poison_tick = 0x1E;
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(0xE, 0xB4, 0x3C, 0);
        } else {
            g_game_state.partner_poison_flg |= 1;
        }
        esp_spawn_deferred(0x030F2000, g_esp_cur_slot->dir_y, &k_gte_identity_mtx, g_esp_cur_slot->pos);
    }
}

void esp_cmd_tiered_splash_burst_6(void) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_deferred(s32, s16, void *, s16 *);
    extern EspTieredBurstSlot *g_esp_cur_slot;

    s16 pos[4];
    u32 base_hi;
    s32 off;

    base_hi = g_esp_cur_slot->sub_id_flags & 0xF8;
    pos[0] = g_esp_cur_slot->local_x;
    pos[1] = g_esp_cur_slot->local_y;
    pos[2] = g_esp_cur_slot->local_z;

    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p;
        s32 q;
        base_hi <<= 16;
        p = (((s32)(g_esp_cur_slot->base_scale * 60) / 100) + r) | 0x1A000000;
        q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) - 0x270;
        esp_spawn_deferred(q, (s16)(g_esp_cur_slot->dir_y - off), g_esp_cur_slot->parent_mtx, pos);
    }
    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (((s32)(g_esp_cur_slot->base_scale * 60) / 100) + r) | 0x1A000000;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) + 0xD90;
        esp_spawn_deferred(q, (s16)(g_esp_cur_slot->dir_y + off), g_esp_cur_slot->parent_mtx, pos);
    }

    {
        s32 tmp = g_esp_cur_slot->base_scale;
        pos[1] += tmp / 15;
    }

    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (((s32)(g_esp_cur_slot->base_scale * 80) / 100) + r) | 0x1A000000;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) - 0x270;
        esp_spawn_deferred(q, (s16)(g_esp_cur_slot->dir_y - off), g_esp_cur_slot->parent_mtx, pos);
    }
    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (((s32)(g_esp_cur_slot->base_scale * 80) / 100) + r) | 0x1A000000;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) + 0xD90;
        esp_spawn_deferred(q, (s16)(g_esp_cur_slot->dir_y + off), g_esp_cur_slot->parent_mtx, pos);
    }

    {
        s32 tmp = g_esp_cur_slot->base_scale;
        pos[1] += tmp / 15;
    }

    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (g_esp_cur_slot->base_scale + r) | 0x1A000000;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) - 0x270;
        esp_spawn_deferred(q, (s16)(g_esp_cur_slot->dir_y - off), g_esp_cur_slot->parent_mtx, pos);
    }
    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (g_esp_cur_slot->base_scale + r) | 0x1A000000;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) + 0xD90;
        esp_spawn_deferred(q, (s16)(g_esp_cur_slot->dir_y + off), g_esp_cur_slot->parent_mtx, pos);
    }

    {
        EspTieredBurstSlot *obj = g_esp_cur_slot;
        obj->cmd_id = 0;
        obj->cmd_wait = 0;
        obj->be_flg = 0;
    }
}

void esp_cmd_rand_keyframe_scale_vel(void) {
    extern void esp_cmd_next_keyframe_rand(void);
    extern EspScaleVelSlot *g_esp_cur_slot;

    esp_cmd_next_keyframe_rand();
    g_esp_cur_slot->acc_x = (g_esp_cur_slot->acc_x * g_esp_cur_slot->base_scale) / 3000;
    g_esp_cur_slot->acc_y = (g_esp_cur_slot->acc_y * g_esp_cur_slot->base_scale) / 3000;
    g_esp_cur_slot->acc_z = (g_esp_cur_slot->acc_z * g_esp_cur_slot->base_scale) / 3000;
    g_esp_cur_slot->vel_x = (g_esp_cur_slot->vel_x * g_esp_cur_slot->base_scale) / 3000;
    g_esp_cur_slot->vel_y = (g_esp_cur_slot->vel_y * g_esp_cur_slot->base_scale) / 3000;
    g_esp_cur_slot->vel_z = (g_esp_cur_slot->vel_z * g_esp_cur_slot->base_scale) / 3000;
}

void esp_cmd_moth_dust_hit_check(void) {
    extern void esp_spawn_deferred(u32, s32, void *, EspDustVec3s *);
    extern EspDustHitActor *wpn_check_radius_hit_players(EspDustVec3i *, s32, s32);
    extern void sndmgr_queue_sfx_3d(u32, EspDustVec3i *);
    extern EspMothDustHitSlot *g_esp_cur_slot;

    EspDustVec3i vec;
    EspDustVec3s sv;
    EspDustHitActor *hit;

    if (g_esp_cur_slot->sub_phase == 3) {
        g_esp_cur_slot->scale_x = (g_esp_cur_slot->scale_x * 93) / 100;
        g_esp_cur_slot->scale_y = (g_esp_cur_slot->scale_y * 98) / 100;
        return;
    }
    g_esp_cur_slot->scale_x = (g_esp_cur_slot->scale_x * 103) / 100;
    vec.vx = g_esp_cur_slot->hit_x;
    vec.vy = g_esp_cur_slot->hit_y;
    vec.vz = g_esp_cur_slot->hit_z;
    hit = wpn_check_radius_hit_players(&vec, 600, 5);
    if (hit != NULL) {
        if (g_esp_cur_slot->sub_phase == 0) {
            g_esp_cur_slot->sub_phase |= 0x80;
            vec.vx = g_esp_cur_slot->pos_x;
            vec.vy = g_esp_cur_slot->pos_y;
            vec.vz = g_esp_cur_slot->pos_z;
            sndmgr_queue_sfx_3d(0x031D0001, &vec);
            sv.vx = (s16)vec.vx - hit->pos_x_lo;
            sv.vy = (s16)vec.vy - hit->pos_y_lo;
            sv.vz = (s16)vec.vz - hit->pos_z_lo;
            esp_spawn_deferred(0x030F1000, 0, hit->rot_mtx_raw, &sv);
        }
        {
            EspMothDustHitSlot *p = g_esp_cur_slot;
            p->cmd_id = 0;
            p->cmd_wait = 0;
            p->be_flg = 0;
        }
        if (hit->actor_id < 16) {
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(14, 180, 60, 0);
        }
    }
}

void esp_cmd_moth_dust_settle(void) {
    extern void esp_spawn_deferred(s32, s32, void *, void *);
    extern void sndmgr_queue_sfx_3d(s32, EspDustSettleVec3i *);
    extern EspMothDustSettleSlot *g_esp_cur_slot;

    EspDustSettleVec3i v1;
    EspDustSettleVec3i v2;

    g_esp_cur_slot->scale_x = 0x1000;
    g_esp_cur_slot->scale_y = 0x1000;
    g_esp_cur_slot->anim_frame = 10;
    g_esp_cur_slot->frame_wait = ((EspKeyframeEntry *)((u32)g_esp_cur_slot->keyframe_tbl + (u32)(g_esp_cur_slot->anim_frame << 3)))->duration;
    g_esp_cur_slot->vel_x = g_esp_cur_slot->acc_x = 0;
    g_esp_cur_slot->vel_y = g_esp_cur_slot->acc_y = 0;
    g_esp_cur_slot->cmd_id = 0;
    switch (g_esp_cur_slot->sub_phase & 0x7F) {
    case ESP_MOTH_DUST_CENTER:
        g_esp_cur_slot->sub_phase = 3;
        g_esp_cur_slot->rot_z = 0;
        if (!(g_esp_cur_slot->sub_phase & 0x80)) {
            v1.vx = g_esp_cur_slot->pos_x;
            v1.vy = g_esp_cur_slot->pos_y;
            v1.vz = g_esp_cur_slot->pos_z;
            v2.vx = g_esp_cur_slot->ofs_x;
            v2.vy = g_esp_cur_slot->ofs_y;
            v2.vz = g_esp_cur_slot->ofs_z;
            sndmgr_queue_sfx_3d(0x031D0001, &v1);
            esp_spawn_deferred(0x04091800, g_esp_cur_slot->dir_y, &k_gte_identity_mtx, &g_esp_cur_slot->pos_x);
        }
        break;
    case ESP_MOTH_DUST_LEFT:
        g_esp_cur_slot->sub_phase = 3;
        g_esp_cur_slot->rot_x = 0x400;
        g_esp_cur_slot->rot_y = 0x800;
        g_esp_cur_slot->rot_z = 0;
        break;
    case ESP_MOTH_DUST_RIGHT:
        g_esp_cur_slot->sub_phase = 3;
        g_esp_cur_slot->rot_x = 0xC00;
        g_esp_cur_slot->rot_y = 0x800;
        g_esp_cur_slot->rot_z = 0;
        break;
    }
}

void esp_cmd_spawn_dual_wing_dust(void) {
    extern s32 esp_spawn_deferred();
    extern s32 esp_cmd_next_keyframe();
    extern s32 g_esp_cur_slot;
    extern s32 g_esp_slot_pool;

    u32 temp_a0;
    u32 temp_a0_2;
    void *temp_v1;
    void *temp_v1_2;

    esp_cmd_next_keyframe();
    (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x46))) = 0x800;
    (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x48))) = 0x82;
    temp_a0 = esp_spawn_deferred(((*(u8 *)((s8 *)(g_esp_cur_slot) + (0x1C))) << 0x18) | ((*(u8 *)((s8 *)(g_esp_cur_slot) + (0x1E))) << 0x10) | (*(u16 *)((s8 *)(g_esp_cur_slot) + (0x3A))), (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x22))), (*(s32 *)((s8 *)(g_esp_cur_slot) + (0x6C))), g_esp_cur_slot + 0x2C) & 0xFF;
    if (temp_a0 < 0xFFU) {
        temp_v1 = (s32 *)((unsigned char *)&g_esp_slot_pool + (temp_a0 * 0x7C));
        (*(s8 *)(temp_v1)) = 1;
        (*(s8 *)((s8 *)(temp_v1) + (0x1B))) = 1;
        (*(s16 *)((s8 *)(temp_v1) + (0x44))) = 0x400;
        (*(s16 *)((s8 *)(temp_v1) + (0x46))) = 0x768;
        (*(s16 *)((s8 *)(temp_v1) + (0x48))) = 0xFC4;
    }
    temp_a0_2 = esp_spawn_deferred(((*(u8 *)((s8 *)(g_esp_cur_slot) + (0x1C))) << 0x18) | ((*(u8 *)((s8 *)(g_esp_cur_slot) + (0x1E))) << 0x10) | (*(u16 *)((s8 *)(g_esp_cur_slot) + (0x3A))), (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x22))), (*(s32 *)((s8 *)(g_esp_cur_slot) + (0x6C))), g_esp_cur_slot + 0x2C) & 0xFF;
    if (temp_a0_2 < 0xFFU) {
        temp_v1_2 = (s32 *)((unsigned char *)&g_esp_slot_pool + (temp_a0_2 * 0x7C));
        (*(s8 *)(temp_v1_2)) = 1;
        (*(s8 *)((s8 *)(temp_v1_2) + (0x1B))) = 2;
        (*(s16 *)((s8 *)(temp_v1_2) + (0x44))) = 0xC00;
        (*(s16 *)((s8 *)(temp_v1_2) + (0x46))) = 0x898;
        (*(s16 *)((s8 *)(temp_v1_2) + (0x48))) = 0xFC4;
    }
}
