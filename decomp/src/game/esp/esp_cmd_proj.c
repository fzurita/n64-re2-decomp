/* game/esp/esp_cmd_proj.c (32 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef enum EspFlameLifePhase {
    ESP_FLAME_PHASE_KILL   = 0,
    ESP_FLAME_PHASE_SHRINK = 1,
    ESP_FLAME_PHASE_GROW   = 2,
    ESP_FLAME_PHASE_BURN   = 3
} EspFlameLifePhase;

typedef struct {
    u8 b[8];
} EspHitbox8;
typedef struct {
    u8 pad_0[2];
    u8 on_hit_cmd;
    u8 on_wall_cmd;
    u8 pad_4[4];
    u8 acc_x;
    u8 acc_y;
    u8 acc_z;
    u8 life_cnt;
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad_12[2];
    s32 floor_y;
    u16 be_flg;
    u8 pad_1A;
    s8 phase;
    u8 pad_1C[6];
    s16 rot_y;
    s16 local_x;
    s16 local_y;
    s16 local_z;
    u8 pad_2A[0xA];
    s16 world_x;
    s16 world_y;
    s16 world_z;
} EspGrenadeFlySlot;
typedef struct {
    u8 pad_0[0x19A4C];
    s32 hit_pos_x;
    s32 hit_pos_y;
    s32 hit_pos_z;
} EspGameStateHitPos;
typedef struct {
    u8 pad0[0x19C2A];
    u16 equip_wpn_id;
} EspGameStateEquip;
typedef struct {
    u8 cmd_id;
    u8 sub_cmd_id;
    u8 aux_byte;
    u8 wall_or_blink;
    u8 pad4[4];
} EspKeyframeEntry;
typedef struct {
    u8 cmd_id;
    u8 sub_cmd_id;
    u8 pad2[9];
    u8 life_cnt;
    u8 padC[0xC];
    u16 be_flg;
    u8 pad1A;
    u8 phase;
    u8 pad1C[4];
    u8 frame_wait;
    u8 frame_idx;
    u8 pad22[8];
    u16 draw_flg;
    u8 pad2C[0x44];
    EspKeyframeEntry *kf_tbl;
} EspGrenadeInitSlot;
typedef struct {
    s8 cmd_id;
    u8 pad01[3];
    u16 scale_x;
    u16 scale_y;
    u8 pad08[0xE];
    u16 burn_tick;
    s16 be_flg;
    u8 pad1A[1];
    s8 phase;
    u8 pad1C[0x26];
    s16 phase_timer;
    u8 pad44[6];
    s16 damage_enable;
} EspFlameLifeSlot;
typedef struct EspWallKillSlot { s8 cmd_id; u8 pad_0[0x17]; s16 be_flg; } EspWallKillSlot;
typedef struct EspProjFullSlot {
    u8 cmd_id;
    u8 sub_cmd_id;
    u8 on_hit_cmd;
    u8 on_wall_cmd;
    u16 scale_x;
    u16 scale_y;
    s8 acc_x;
    s8 acc_y;
    s8 acc_z;
    u8 life_cnt;
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u16 sfx_or_flg;
    union {
        s32 floor_y;
        struct {
            u16 scale_dy;
            u16 burn_tick;
        } s;
    } u14;
    u16 be_flg;
    u8 pad_2[0x1];
    s8 phase;
    u8 pad_3[0x2];
    u8 effect_flg;
    u8 sub_flg;
    u8 frame_wait;
    u8 frame_idx;
    s16 rot_y;
    u8 pad_4[0x6];
    u16 draw_flg;
    u16 ofs_x;
    u16 ofs_y;
    u16 ofs_z;
    u8 pad_5[0x2];
    s16 world_x;
    s16 world_y;
    s16 world_z;
    u16 base_scale;
    u8 pad_6[0x6];
    s16 phase_timer;
    u8 pad_7[0x2];
    u16 param_a;
    u16 param_b;
    s16 damage_enable;
    u8 pad_8[0x14];
    s32 ext_a;
    s32 ext_b;
    u8 pad_9[0x4];
    s32 owner_mtx_ptr;
    s32 kf_tbl_addr;
    u8 pad_A[0x4];
    s32 ext_c;
} EspProjFullSlot;
typedef struct {
    u8 cmd_id;
    u8 sub_cmd_id;
    u8 on_hit_cmd;
    u8 on_wall_cmd;
    u16 scale_x;
    u16 scale_y;
    u8 acc_x;
    u8 acc_y;
    u8 acc_z;
    u8 life_cnt;
    u16 vel_x;
    u16 vel_y;
    u16 vel_z;
    u16 sfx_or_flg;
    s32 floor_y;
    u16 be_flg;
    u8 pad1A[8];
    s16 rot_y;
    u16 local_x;
    u16 local_y;
    u16 local_z;
    u8 pad2A[0xA];
    s16 world_x;
    s16 world_y;
    s16 world_z;
    u16 base_scale;
} EspRocketFlySlot;
typedef struct {
    u8 pad0[0x19A4C];
    s32 hit_pos_x;
    s32 hit_pos_y;
    s32 hit_pos_z;
} EspGameStateRocketHit;
typedef struct {
    s8 cmd_id;
    u8 pad1[0x17];
    s16 be_flg;
    u8 pad1A[0x1A];
    s16 world_x;
    s16 world_y;
    s16 world_z;
} EspWaterKillSlot;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    u8 cmd_id;
    u8 sub_cmd_id;
    u8 aux_byte;
    u8 pad3[5];
} EspEmberKeyframe;
typedef struct {
    u8 cmd_id;
    u8 sub_cmd_id;
    u8 pad2[0x12];
    s32 floor_y;
    u16 be_flg;
    u8 pad1A;
    s8 phase;
    u8 pad1C[4];
    u8 frame_wait;
    u8 frame_idx;
    u8 pad22[8];
    u16 draw_flg;
    u8 pad2C[8];
    s16 world_x;
    s16 world_y;
    s16 world_z;
    u8 pad3A[8];
    s16 phase_timer;
    u8 pad44[0x2C];
    EspEmberKeyframe *kf_tbl;
} EspEmberInitSlot;
typedef struct {
    s8 cmd_id;
    u8 pad1;
    u8 aux_byte;
    u8 wall_or_blink;
    u8 pad4[4];
    s8 acc_x;
    u8 pad9[3];
    s16 vel_x;
    u8 padE[6];
    s32 floor_y;
    s16 be_flg;
    u8 pad1A[0x1A];
    s16 world_x;
    s16 world_y;
    s16 world_z;
} EspEmberBounceSlot;
typedef struct {
    u8 pad0[2];
    u8 aux_byte;
    u8 wall_or_blink;
    u8 pad4[4];
    s8 acc_x;
    u8 pad9[3];
    s16 vel_x;
    u8 padE[0x14];
    s16 rot_y;
    u8 pad24[0x10];
    s16 world_x;
    s16 world_y;
    s16 world_z;
    u16 base_scale;
} EspFireTrailSlot;
typedef struct {
    u8 pad0[0x4A];
    s16 damage_enable;
    u8 pad4C[0x30];
} EspPoolDamageSlot;
typedef struct {
    u8 pad0[0x1B];
    s8 phase;
    u8 pad1[2];
    u8 effect_flg;
    u8 pad2[0x42 - 0x1F];
    s16 phase_timer;
} EspFireTimerSlot;
typedef struct {
    u8 pad0[1];
    s8 sub_cmd_id;
    u8 pad2[0x19];
    s8 phase;
    u8 pad1C[6];
    s16 rot_y;
    u8 pad24[8];
    u8 offset_vec[0xE];
    u16 base_scale;
    u8 pad3C[6];
    s16 phase_timer;
    u8 pad44[0x28];
    s32 owner_mtx_ptr;
    u8 pad70[0xC];
} EspPoisonChainSlot;
typedef struct {
    u8 pad0[2];
    u8 on_hit_cmd;
    u8 pad03;
    u16 scale_x;
    u16 scale_y;
    u8 pad08[0x13];
    s8 phase;
    u8 pad1C[2];
    u8 effect_flg;
    u8 pad1F[0x15];
    s16 world_x;
    s16 world_y;
    s16 world_z;
} EspPoisonCloudSlot;
typedef struct {
    u8 pad0[8];
    u8 acc_x;
} EspHitActor;
typedef struct {
    u8 pad0[0x19CEF];
    u8 pl_status_flg;
    u8 pad19CF0[0x44];
    s16 pl_poison_timer;
    s8 pl_poison_tick;
    u8 pad19D37[0x7C28];
    u8 partner_poison_flg;
} EspGameStatePoison;
typedef struct {
    u8 pad0[3]; u8 wall_or_blink; u8 pad4[0x14]; u16 be_flg; u8 pad1A[6]; u8 frame_wait; u8 frame_idx; u8 pad22[0x4E]; EspKeyframeEntry *kf_tbl;
} EspSparkBlinkSlot;
typedef struct {
    u8 pad0[0xC];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u16 sfx_or_flg;
    u8 pad14[0x2E];
    s16 phase_timer;
    u8 pad44[6];
    s16 damage_enable;
} EspZigzagUpdateSlot;
typedef struct {
    s8 cmd_id;
    u8 pad[0x17];
    s16 be_flg;
} EspKillSelfSlot;
typedef struct {
    u8 pad0[0xC];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad12[0x34 - 0x12];
    s32 world_x;
    u16 world_z;
    u16 pad3A;
    s32 origin_xy;
    u16 origin_z;
    union {
        s16 phase_timer;
        struct {
            s8 pad42;
            s8 drift_dir;
        } b;
    } u42;
    u8 pad44[6];
    s16 damage_enable;
} EspZigzagInitSlot;
typedef struct {
    u8 pad[2];
    u8 aux_byte;
    u8 pad3[5];
} EspStopKeyframe;
typedef struct {
    s32 cmd_id;
    u8 pad4[4];
    s8 acc_x;
    s8 acc_y;
    u8 padA[2];
    s16 vel_x;
    s16 vel_y;
    u8 pad10[8];
    u16 be_flg;
    u8 pad1A[6];
    u8 frame_wait;
    u8 frame_idx;
    u8 pad22[0x4E];
    EspStopKeyframe *kf_tbl;
} EspStopFrame6Slot;
typedef struct {
    u8 pad0[3];
    s8 wall_or_blink;
    u8 pad4[4];
    s8 acc_x;
    u8 pad9[3];
    s16 vel_x;
} EspClearVelSlot;
typedef struct {
    u8 v[8];
} EspFlamePoolHitbox;
typedef struct {
    u8 pad0[0x22];
    s16 rot_y;
    u8 pad24[0x10];
    s16 world_x;
    s16 world_y;
    s16 world_z;
} EspFlameDamageSlot;
typedef struct {
    u8 pad0[2];
    u8 aux_byte;
    u8 pad3[5];
} EspStickKeyframe;
typedef struct {
    s8 cmd_id;
    s8 sub_cmd_id;
    u8 pad2[0x14];
    u16 burn_tick;
    u16 be_flg;
    u8 pad1A[6];
    u8 frame_wait;
    u8 frame_idx;
    u8 pad22[0x14];
    u16 world_y;
    u8 pad38[0x38];
    EspStickKeyframe *kf_tbl;
} EspStickFloorSlot;
typedef struct {
    s32 vx, vy, vz;
} EspSfxVec3;
typedef struct {
    u8 pad0[2];
    u8 aux_byte;
    u8 pad3[9];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u16 sfx_or_flg;
    u8 pad14[0x20];
    s16 world_x;
    s16 world_y;
    s16 world_z;
} EspShellBounceSlot;
typedef struct {
    s8 cmd_id;
    s8 sub_cmd_id;
    s8 aux_byte;
    u8 pad3[5];
    s8 acc_x;
    s8 acc_y;
    u8 padA[2];
    s16 vel_x;
    s16 vel_y;
    u8 pad10[2];
    u16 sfx_or_flg;
    u8 pad14[0x2E];
    s16 phase_timer;
} EspSparkArcSlot;

extern const EspHitbox8 k_esp_grenade_fly_hitbox;
extern s32 k_gte_identity_mtx;
extern s32 g_sca_query_hit_flags;
extern EspFlamePoolHitbox k_esp_flame_pool_hitbox;

extern void esp_update_world_pos(void);
extern s32 aot_get_water_height_at(s32, s32);
extern void esp_cmd_next_keyframe_rand(void);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern EspHitActor *wpn_check_radius_hit_players(s32 *, s32, s32);
extern void esp_cmd_stop_flame_pool_hit(void);
void esp_cmd_flame_pool_damage(void);

typedef void (*EspCmdDispatchFn)();

extern u8 *g_esp_cur_slot;
extern u8 g_esp_slot_pool[];
extern u8 g_game_state[];
extern EspCmdDispatchFn k_esp_cmd_dispatch_table[];
extern u8 actor_rand_u8(void);
extern void esp_emit_dynamic_light(s32, s32, s32);
extern u8 esp_spawn_deferred();
extern s32 sca_query_floor_ceil_y(void *, s32, s32, s32);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern s32 wpn_check_box_hit_enemies(void *, s32, void *, s32);

void esp_cmd_grenade_fly_check(void) {

    s32 query_pos[3];
    EspHitbox8 hitbox = k_esp_grenade_fly_hitbox;
    s32 h;
    s32 hit;

    h = aot_get_water_height_at(((EspGrenadeFlySlot *)g_esp_cur_slot)->world_x, ((EspGrenadeFlySlot *)g_esp_cur_slot)->world_z);
    if (h != 0) {
        do { if (h < ((EspGrenadeFlySlot *)g_esp_cur_slot)->world_y) goto hit_top; } while (0);
    }
    goto do_else;
hit_top:
    {
        ((EspGrenadeFlySlot *)g_esp_cur_slot)->world_y += 500;
        esp_spawn_deferred(0x1A051C00, ((EspGrenadeFlySlot *)g_esp_cur_slot)->rot_y, &k_gte_identity_mtx, &((EspGrenadeFlySlot *)g_esp_cur_slot)->world_x);
        k_esp_cmd_dispatch_table[((EspGrenadeFlySlot *)g_esp_cur_slot)->on_hit_cmd + ((EspGrenadeFlySlot *)g_esp_cur_slot)->phase](((EspGrenadeFlySlot *)g_esp_cur_slot)->phase);
    } return;
do_else:
    {
    ((EspGrenadeFlySlot *)g_esp_cur_slot)->life_cnt--;
    query_pos[0] = ((EspGrenadeFlySlot *)g_esp_cur_slot)->world_x;
    query_pos[1] = ((EspGrenadeFlySlot *)g_esp_cur_slot)->world_y;
    query_pos[2] = ((EspGrenadeFlySlot *)g_esp_cur_slot)->world_z;
    esp_emit_dynamic_light(0xA0, 0x82, 0x3C);
    ((EspGrenadeFlySlot *)g_esp_cur_slot)->floor_y = sca_query_floor_ceil_y(query_pos, 2, 0x2000, 0) - 10;
    query_pos[1] += 1000;
    hit = wpn_check_box_hit_enemies(query_pos, ((EspGrenadeFlySlot *)g_esp_cur_slot)->rot_y, &hitbox, ((EspGrenadeFlySlot *)g_esp_cur_slot)->phase + 0x30009);
    query_pos[1] -= 2000;
    hit += wpn_check_box_hit_enemies(query_pos, ((EspGrenadeFlySlot *)g_esp_cur_slot)->rot_y, &hitbox, ((EspGrenadeFlySlot *)g_esp_cur_slot)->phase + 0x30009);
    if (hit != 0 || ((EspGrenadeFlySlot *)g_esp_cur_slot)->life_cnt == 0) {
        ((EspGrenadeFlySlot *)g_esp_cur_slot)->be_flg |= 0x80;
        ((EspGameStateHitPos *)g_game_state)->hit_pos_x = ((EspGrenadeFlySlot *)g_esp_cur_slot)->world_x;
        ((EspGameStateHitPos *)g_game_state)->hit_pos_y = ((EspGrenadeFlySlot *)g_esp_cur_slot)->world_y;
        ((EspGameStateHitPos *)g_game_state)->hit_pos_z = ((EspGrenadeFlySlot *)g_esp_cur_slot)->world_z;
        k_esp_cmd_dispatch_table[((EspGrenadeFlySlot *)g_esp_cur_slot)->on_hit_cmd + ((EspGrenadeFlySlot *)g_esp_cur_slot)->phase](((EspGrenadeFlySlot *)g_esp_cur_slot)->phase);
    } else if (g_sca_query_hit_flags != 0) {
        ((EspGrenadeFlySlot *)g_esp_cur_slot)->vel_x -= (s8)((EspGrenadeFlySlot *)g_esp_cur_slot)->acc_x;
        ((EspGrenadeFlySlot *)g_esp_cur_slot)->vel_y -= (s8)((EspGrenadeFlySlot *)g_esp_cur_slot)->acc_y;
        ((EspGrenadeFlySlot *)g_esp_cur_slot)->vel_z -= (s8)((EspGrenadeFlySlot *)g_esp_cur_slot)->acc_z;
        ((EspGrenadeFlySlot *)g_esp_cur_slot)->local_x -= ((EspGrenadeFlySlot *)g_esp_cur_slot)->vel_x;
        ((EspGrenadeFlySlot *)g_esp_cur_slot)->local_y -= ((EspGrenadeFlySlot *)g_esp_cur_slot)->vel_y;
        ((EspGrenadeFlySlot *)g_esp_cur_slot)->local_z -= ((EspGrenadeFlySlot *)g_esp_cur_slot)->vel_z;
        ((EspGrenadeFlySlot *)g_esp_cur_slot)->vel_x -= (s8)((EspGrenadeFlySlot *)g_esp_cur_slot)->acc_x;
        ((EspGrenadeFlySlot *)g_esp_cur_slot)->vel_y -= (s8)((EspGrenadeFlySlot *)g_esp_cur_slot)->acc_y;
        ((EspGrenadeFlySlot *)g_esp_cur_slot)->vel_z -= (s8)((EspGrenadeFlySlot *)g_esp_cur_slot)->acc_z;
        ((EspGrenadeFlySlot *)g_esp_cur_slot)->local_x -= ((EspGrenadeFlySlot *)g_esp_cur_slot)->vel_x / 3;
        ((EspGrenadeFlySlot *)g_esp_cur_slot)->local_y -= ((EspGrenadeFlySlot *)g_esp_cur_slot)->vel_y / 3;
        ((EspGrenadeFlySlot *)g_esp_cur_slot)->local_z -= ((EspGrenadeFlySlot *)g_esp_cur_slot)->vel_z / 3;
        esp_update_world_pos();
        k_esp_cmd_dispatch_table[((EspGrenadeFlySlot *)g_esp_cur_slot)->on_wall_cmd + ((EspGrenadeFlySlot *)g_esp_cur_slot)->phase](((EspGrenadeFlySlot *)g_esp_cur_slot)->phase);
    }
    }
}

void esp_cmd_init_floor_tracker(void) {

    s32 query_pos[3];
    query_pos[0] = (s32) ((EspProjFullSlot *)g_esp_cur_slot)->world_x;
    query_pos[1] = (s32) ((EspProjFullSlot *)g_esp_cur_slot)->world_y;
    query_pos[2] = (s32) ((EspProjFullSlot *)g_esp_cur_slot)->world_z;
    ((EspProjFullSlot *)g_esp_cur_slot)->u14.floor_y = sca_query_floor_ceil_y(query_pos, 2, 0x2000, 0);
    ((EspProjFullSlot *)g_esp_cur_slot)->cmd_id = ((EspProjFullSlot *)g_esp_cur_slot)->life_cnt;
    ((EspProjFullSlot *)g_esp_cur_slot)->sub_cmd_id = 5;
}

void esp_cmd_init_grenade_round(void) {

    s32 pad[6];

    ((EspGrenadeInitSlot *)g_esp_cur_slot)->phase = (u8)((EspGameStateEquip *)g_game_state)->equip_wpn_id - 9;
    ((EspGrenadeInitSlot *)g_esp_cur_slot)->cmd_id = 0x16;
    ((EspGrenadeInitSlot *)g_esp_cur_slot)->sub_cmd_id = 0xF;
    ((EspGrenadeInitSlot *)g_esp_cur_slot)->be_flg = 0xB403;
    ((EspGrenadeInitSlot *)g_esp_cur_slot)->draw_flg |= 0x20;
    ((EspGrenadeInitSlot *)g_esp_cur_slot)->frame_idx = 0x12;
    ((EspGrenadeInitSlot *)g_esp_cur_slot)->frame_wait = ((EspKeyframeEntry *)((u32)((EspGrenadeInitSlot *)g_esp_cur_slot)->kf_tbl + (u32)(((EspGrenadeInitSlot *)g_esp_cur_slot)->frame_idx << 3)))->aux_byte;
    if ((((EspGameStateEquip *)g_game_state)->equip_wpn_id & 0x1F) == 9) {
        ((EspGrenadeInitSlot *)g_esp_cur_slot)->life_cnt = (actor_rand_u8() % 3U) + 10;
    } else {
        EspGrenadeInitSlot *p0 = ((EspGrenadeInitSlot *)g_esp_cur_slot);
        p0->life_cnt = 0xF;
        if (((u32)p0 << 1) & 1U) {
            ((EspGrenadeInitSlot *)g_esp_cur_slot)->life_cnt = (u8)((EspGameStateEquip *)g_game_state)->equip_wpn_id;
        }
    }
    esp_cmd_grenade_fly_check();
}

void esp_cmd_expand_width_step(void) {

    ((EspProjFullSlot *)g_esp_cur_slot)->scale_x = (u16)(((EspProjFullSlot *)g_esp_cur_slot)->scale_x + 0x100);
}

void esp_cmd_fire_flame_lifecycle(void) {

    if (((EspFlameLifeSlot *)g_esp_cur_slot)->damage_enable != 0) {
        if (((EspFlameLifeSlot *)g_esp_cur_slot)->burn_tick >= 16 && ((EspFlameLifeSlot *)g_esp_cur_slot)->scale_x > 0x1000) {
            esp_cmd_flame_pool_damage();
        }
        ((EspFlameLifeSlot *)g_esp_cur_slot)->burn_tick++;
    }
    switch (((EspFlameLifeSlot *)g_esp_cur_slot)->phase) {
    case ESP_FLAME_PHASE_KILL:
        {
            EspFlameLifeSlot *p = ((EspFlameLifeSlot *)g_esp_cur_slot);
            p->cmd_id = 0;
            p->be_flg = 0;
        }
        return;
    case ESP_FLAME_PHASE_SHRINK:
        if (((EspFlameLifeSlot *)g_esp_cur_slot)->phase_timer != 0) {
            ((EspFlameLifeSlot *)g_esp_cur_slot)->phase_timer--;
            ((EspFlameLifeSlot *)g_esp_cur_slot)->scale_x = (((EspFlameLifeSlot *)g_esp_cur_slot)->scale_x * 990) / 1000;
            ((EspFlameLifeSlot *)g_esp_cur_slot)->scale_y = (((EspFlameLifeSlot *)g_esp_cur_slot)->scale_y * 980) / 1000;
            return;
        }
        ((EspFlameLifeSlot *)g_esp_cur_slot)->phase = 0;
        return;
    case ESP_FLAME_PHASE_GROW:
        if (((EspFlameLifeSlot *)g_esp_cur_slot)->phase_timer != 0) {
            ((EspFlameLifeSlot *)g_esp_cur_slot)->phase_timer--;
            ((EspFlameLifeSlot *)g_esp_cur_slot)->scale_x = (((EspFlameLifeSlot *)g_esp_cur_slot)->scale_x * 1009) / 1000;
            ((EspFlameLifeSlot *)g_esp_cur_slot)->scale_y = (((EspFlameLifeSlot *)g_esp_cur_slot)->scale_y * 1002) / 1000;
            return;
        }
        ((EspFlameLifeSlot *)g_esp_cur_slot)->phase = 1;
        ((EspFlameLifeSlot *)g_esp_cur_slot)->phase_timer = (u8)((u8)actor_rand_u8() % 11U) + 90;
        return;
    case ESP_FLAME_PHASE_BURN:
        if (((EspFlameLifeSlot *)g_esp_cur_slot)->phase_timer != 0) {
            ((EspFlameLifeSlot *)g_esp_cur_slot)->phase_timer--;
            return;
        }
        ((EspFlameLifeSlot *)g_esp_cur_slot)->phase = 2;
        ((EspFlameLifeSlot *)g_esp_cur_slot)->phase_timer = (actor_rand_u8() & 7) + 30;
        return;
    }
}

s32 esp_cmd_kill_on_wall_hit(void) {

    s32 query_pos[3];
    EspWallKillSlot *hit_slot;
    query_pos[0] = (s32) ((EspProjFullSlot *)g_esp_cur_slot)->world_x;
    query_pos[1] = (s32) ((EspProjFullSlot *)g_esp_cur_slot)->world_y;
    query_pos[2] = (s32) ((EspProjFullSlot *)g_esp_cur_slot)->world_z;
    sca_query_floor_ceil_y((s32) query_pos, 2, 0x2000, 0);
    hit_slot = g_sca_query_hit_flags;
    if (hit_slot != 0) {
        hit_slot = (s32) ((EspProjFullSlot *)g_esp_cur_slot);
        hit_slot->cmd_id = 0;
        hit_slot->be_flg = 0;
    }
    return hit_slot;
}

void esp_cmd_emit_smoke_trail(void) {

    u8 smoke_timer;

    smoke_timer = ((EspProjFullSlot *)g_esp_cur_slot)->on_hit_cmd;
    if (smoke_timer != 0) {
        if (!(smoke_timer & 1)) {
            if ((((EspProjFullSlot *)g_esp_cur_slot)->world_x + ((EspProjFullSlot *)g_esp_cur_slot)->world_y + ((EspProjFullSlot *)g_esp_cur_slot)->world_z) != 0) {
                esp_spawn_deferred((((EspProjFullSlot *)g_esp_cur_slot)->base_scale + 0xB00) | 0x03090000, 0, &k_gte_identity_mtx, &((EspProjFullSlot *)g_esp_cur_slot)->world_x);
            }
        }
        ((EspProjFullSlot *)g_esp_cur_slot)->on_hit_cmd = (u8)(((EspProjFullSlot *)g_esp_cur_slot)->on_hit_cmd - 1);
    }
}

void esp_cmd_spawn_hit_burst_a(void) {

    esp_spawn_deferred(((((EspProjFullSlot *)g_esp_cur_slot)->base_scale * 0x96) / 100) | 0x030B0000, 0, &k_gte_identity_mtx, &((EspProjFullSlot *)g_esp_cur_slot)->world_x);
}

void esp_cmd_spawn_hit_burst_b(void) {

    esp_spawn_deferred(0x030A1800, 0, &k_gte_identity_mtx, &((EspProjFullSlot *)g_esp_cur_slot)->world_x);
}

void esp_cmd_rocket_fly_check(void) {

    s32 query_pos[3];
    s16 hitbox[4] = { -800, 0, 400, 200 };
    s32 floor_y;

    {
        EspRocketFlySlot *p = ((EspRocketFlySlot *)g_esp_cur_slot);
        if (p->world_x > 32000 || p->world_z > 32000) {
            p->cmd_id = 0;
            p->be_flg = 0;
        }
    }
    {
        EspRocketFlySlot *p = ((EspRocketFlySlot *)g_esp_cur_slot);
        if (p->world_x < -32000 || p->world_z < -32000) {
            p->cmd_id = 0;
            p->be_flg = 0;
        }
    }
    query_pos[0] = ((EspRocketFlySlot *)g_esp_cur_slot)->world_x;
    query_pos[1] = ((EspRocketFlySlot *)g_esp_cur_slot)->world_y;
    query_pos[2] = ((EspRocketFlySlot *)g_esp_cur_slot)->world_z;
    esp_emit_dynamic_light(0xA0, 0x82, 0x3C);
    if (wpn_check_box_hit_enemies(query_pos, ((EspRocketFlySlot *)g_esp_cur_slot)->rot_y, hitbox, 0x30011) != 0) {
        ((EspGameStateRocketHit *)g_game_state)->hit_pos_x = ((EspRocketFlySlot *)g_esp_cur_slot)->world_x;
        ((EspGameStateRocketHit *)g_game_state)->hit_pos_y = ((EspRocketFlySlot *)g_esp_cur_slot)->world_y;
        ((EspGameStateRocketHit *)g_game_state)->hit_pos_z = ((EspRocketFlySlot *)g_esp_cur_slot)->world_z;
        k_esp_cmd_dispatch_table[((EspRocketFlySlot *)g_esp_cur_slot)->on_hit_cmd]();
        return;
    }
    floor_y = sca_query_floor_ceil_y(query_pos, 2, 0x2000, 0);
    query_pos[1] = floor_y;
    ((EspRocketFlySlot *)g_esp_cur_slot)->floor_y = floor_y - 10;
    if (wpn_check_box_hit_enemies(query_pos, ((EspRocketFlySlot *)g_esp_cur_slot)->rot_y, hitbox, 0x20011) != 0) {
        k_esp_cmd_dispatch_table[((EspRocketFlySlot *)g_esp_cur_slot)->on_hit_cmd]();
        return;
    }
    if (g_sca_query_hit_flags != 0) {
        EspRocketFlySlot *p = ((EspRocketFlySlot *)g_esp_cur_slot);
        p->vel_x -= (s8)p->acc_x;
        p->vel_y -= (s8)p->acc_y;
        p->vel_z -= (s8)p->acc_z;
        p->local_x -= p->vel_x;
        p->local_y -= p->vel_y;
        p->local_z -= p->vel_z;
        p->vel_x -= (s8)p->acc_x;
        p->vel_y -= (s8)p->acc_y;
        p->vel_z -= (s8)p->acc_z;
        p->local_x -= (s16)p->vel_x / 3;
        p->local_y -= (s16)p->vel_y / 3;
        p->local_z -= (s16)p->vel_z / 3;
        esp_update_world_pos();
        k_esp_cmd_dispatch_table[((EspRocketFlySlot *)g_esp_cur_slot)->on_wall_cmd]();
    }
}

void esp_cmd_kill_below_water(void) {

    s32 water_y;
    EspWaterKillSlot *p;

    water_y = aot_get_water_height_at(((EspWaterKillSlot *)g_esp_cur_slot)->world_x, ((EspWaterKillSlot *)g_esp_cur_slot)->world_z);
    if (water_y != 0) {
        p = ((EspWaterKillSlot *)g_esp_cur_slot);
        if (water_y < p->world_y) {
            p->cmd_id = 0;
            p->be_flg = 0;
        }
    }
}

void esp_cmd_add_scale_delta(void) {

    ((EspProjFullSlot *)g_esp_cur_slot)->scale_x = (u16)(((EspProjFullSlot *)g_esp_cur_slot)->scale_x + ((EspProjFullSlot *)g_esp_cur_slot)->sfx_or_flg);
    ((EspProjFullSlot *)g_esp_cur_slot)->scale_y = (u16)(((EspProjFullSlot *)g_esp_cur_slot)->scale_y + ((EspProjFullSlot *)g_esp_cur_slot)->u14.s.scale_dy);
}

void esp_cmd_init_burning_ember(void) {

    VECTOR vec;

    ((EspEmberInitSlot *)g_esp_cur_slot)->be_flg = 0xB003;
    ((EspEmberInitSlot *)g_esp_cur_slot)->draw_flg |= 0x20;
    ((EspEmberInitSlot *)g_esp_cur_slot)->frame_idx = actor_rand_u8() % 3U;
    ((EspEmberInitSlot *)g_esp_cur_slot)->frame_wait = ((EspEmberKeyframe *)((u32)((EspEmberInitSlot *)g_esp_cur_slot)->kf_tbl + (u32)(((EspEmberInitSlot *)g_esp_cur_slot)->frame_idx << 3)))->aux_byte;
    vec.vx = ((EspEmberInitSlot *)g_esp_cur_slot)->world_x;
    vec.vy = ((EspEmberInitSlot *)g_esp_cur_slot)->world_y;
    vec.vz = ((EspEmberInitSlot *)g_esp_cur_slot)->world_z;
    ((EspEmberInitSlot *)g_esp_cur_slot)->floor_y = sca_query_floor_ceil_y(&vec, 2, 0x2000, 0);
    ((EspEmberInitSlot *)g_esp_cur_slot)->cmd_id = 0x3A;
    ((EspEmberInitSlot *)g_esp_cur_slot)->sub_cmd_id = 0x1C;
    ((EspEmberInitSlot *)g_esp_cur_slot)->phase = 2;
    ((EspEmberInitSlot *)g_esp_cur_slot)->phase_timer = (u8)(actor_rand_u8() % 3U) + 8;
}

void esp_cmd_ember_bounce_check(void) {

    s32 vec[3];
    s32 h;

    h = aot_get_water_height_at(((EspEmberBounceSlot *)g_esp_cur_slot)->world_x, ((EspEmberBounceSlot *)g_esp_cur_slot)->world_z);
    if (h != 0 && h < ((EspEmberBounceSlot *)g_esp_cur_slot)->world_y) {
        ((EspEmberBounceSlot *)g_esp_cur_slot)->be_flg = ((EspEmberBounceSlot *)g_esp_cur_slot)->cmd_id = 0;
    }
    if (((EspEmberBounceSlot *)g_esp_cur_slot)->vel_x < 0) {
        ((EspEmberBounceSlot *)g_esp_cur_slot)->vel_x = ((EspEmberBounceSlot *)g_esp_cur_slot)->acc_x = 0;
    }
    vec[0] = ((EspEmberBounceSlot *)g_esp_cur_slot)->world_x;
    vec[1] = ((EspEmberBounceSlot *)g_esp_cur_slot)->world_y - 900;
    vec[2] = ((EspEmberBounceSlot *)g_esp_cur_slot)->world_z;
    h = sca_query_floor_ceil_y(vec, 2, 0x2000, 0);
    vec[1] += 900;
    if (h < vec[1]) {
        k_esp_cmd_dispatch_table[((EspEmberBounceSlot *)g_esp_cur_slot)->aux_byte]();
        return;
    }
    if (g_sca_query_hit_flags != 0) {
        if (h != ((EspEmberBounceSlot *)g_esp_cur_slot)->floor_y) {
            k_esp_cmd_dispatch_table[((EspEmberBounceSlot *)g_esp_cur_slot)->aux_byte]();
        } else {
            k_esp_cmd_dispatch_table[((EspEmberBounceSlot *)g_esp_cur_slot)->wall_or_blink]();
        }
    }
    ((EspEmberBounceSlot *)g_esp_cur_slot)->floor_y = h;
}

void esp_cmd_fire_drop_trail(void) {

    VECTOR vec;
    s16 v;
    u8 idx;

    v = ((EspFireTrailSlot *)g_esp_cur_slot)->vel_x;
    if (v <= 0) {
        ((EspFireTrailSlot *)g_esp_cur_slot)->vel_x = ((EspFireTrailSlot *)g_esp_cur_slot)->acc_x = 0;
    } else if (v >= 0x3D) {
        if ((u8)(((EspFireTrailSlot *)g_esp_cur_slot)->aux_byte % 15U) == 0) {
            idx = esp_spawn_deferred((((s32)(((EspFireTrailSlot *)g_esp_cur_slot)->base_scale * 4)) / 5) | 0x05040000, ((EspFireTrailSlot *)g_esp_cur_slot)->rot_y, &k_gte_identity_mtx, &((EspFireTrailSlot *)g_esp_cur_slot)->world_x);
            if (idx < 0xFF) {
                ((EspPoolDamageSlot *)g_esp_slot_pool)[idx].damage_enable = 1;
            }
        }
    }
    ((EspFireTrailSlot *)g_esp_cur_slot)->aux_byte++;
    vec.vx = ((EspFireTrailSlot *)g_esp_cur_slot)->world_x;
    vec.vy = ((EspFireTrailSlot *)g_esp_cur_slot)->world_y - 100;
    vec.vz = ((EspFireTrailSlot *)g_esp_cur_slot)->world_z;
    sca_query_floor_ceil_y(&vec, 2, 0x2000, 0);
    if (g_sca_query_hit_flags != 0) {
        k_esp_cmd_dispatch_table[((EspFireTrailSlot *)g_esp_cur_slot)->wall_or_blink]();
    }
}

void esp_cmd_init_fire_pool_timer(void) {

    esp_cmd_next_keyframe_rand();
    if (((EspFireTimerSlot *)g_esp_cur_slot)->effect_flg == 4) {
        ((EspFireTimerSlot *)g_esp_cur_slot)->phase = 2;
        ((EspFireTimerSlot *)g_esp_cur_slot)->phase_timer = (actor_rand_u8() & 7) + 2;
    } else {
        ((EspFireTimerSlot *)g_esp_cur_slot)->phase = 3;
        ((EspFireTimerSlot *)g_esp_cur_slot)->phase_timer = ((u8)(actor_rand_u8() & 0xFF) % 6U) * 50 + 700;
    }
}

void esp_cmd_spawn_poison_chain(void) {

    if (((EspPoisonChainSlot *)g_esp_cur_slot)->phase_timer >= 4) {
        if (((EspPoisonChainSlot *)g_esp_cur_slot)->phase != 0) {
            if (((EspPoisonChainSlot *)g_esp_cur_slot)->phase < 3) {
                u8 id = esp_spawn_deferred(((EspPoisonChainSlot *)g_esp_cur_slot)->base_scale | 0x0A000000, ((EspPoisonChainSlot *)g_esp_cur_slot)->rot_y, ((EspPoisonChainSlot *)g_esp_cur_slot)->owner_mtx_ptr, ((EspPoisonChainSlot *)g_esp_cur_slot)->offset_vec);
                if (id < 0xFFU) {
                    ((EspPoisonChainSlot *)g_esp_slot_pool)[id].phase = ((EspPoisonChainSlot *)g_esp_cur_slot)->phase + 1;
                }
            }
        } else {
            u8 id = esp_spawn_deferred(((EspPoisonChainSlot *)g_esp_cur_slot)->base_scale | 0x0A000000, ((EspPoisonChainSlot *)g_esp_cur_slot)->rot_y, ((EspPoisonChainSlot *)g_esp_cur_slot)->owner_mtx_ptr, ((EspPoisonChainSlot *)g_esp_cur_slot)->offset_vec);
            if (id < 0xFFU) {
                ((EspPoisonChainSlot *)g_esp_slot_pool)[id].phase = 1;
                ((EspPoisonChainSlot *)g_esp_slot_pool)[id].phase_timer = 1;
            }
        }
        esp_cmd_init_floor_tracker();
        ((EspPoisonChainSlot *)g_esp_cur_slot)->sub_cmd_id = 0x35;
    } else {
        ((EspPoisonChainSlot *)g_esp_cur_slot)->phase_timer++;
    }
}

void esp_cmd_poison_cloud_hit(void) {

    s32 cloud_pos[3];
    s32 pad[1];
    EspHitActor *hit;
    (void)&pad;

    cloud_pos[0] = ((EspPoisonCloudSlot *)g_esp_cur_slot)->world_x;
    cloud_pos[1] = ((EspPoisonCloudSlot *)g_esp_cur_slot)->world_y;
    cloud_pos[2] = ((EspPoisonCloudSlot *)g_esp_cur_slot)->world_z;
    hit = wpn_check_radius_hit_players(cloud_pos, 0x320, 0x14);
    if (hit != NULL) {
        if (hit->acc_x < 0x10U) {
            if (((EspPoisonCloudSlot *)g_esp_cur_slot)->effect_flg & 8) {
                ((EspGameStatePoison *)g_game_state)->pl_poison_timer = 0x1518;
                ((EspGameStatePoison *)g_game_state)->pl_poison_tick = 0x1E;
                ((EspGameStatePoison *)g_game_state)->pl_status_flg |= 0x80;
            }
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(0xE, 0xB4, 0x3C, 0);
        } else if (((EspPoisonCloudSlot *)g_esp_cur_slot)->effect_flg & 8) {
            ((EspGameStatePoison *)g_game_state)->partner_poison_flg |= 1;
        }
        k_esp_cmd_dispatch_table[((EspPoisonCloudSlot *)g_esp_cur_slot)->on_hit_cmd]();
        return;
    }
    if (((EspPoisonCloudSlot *)g_esp_cur_slot)->phase < 20) {
        EspPoisonCloudSlot *p = ((EspPoisonCloudSlot *)g_esp_cur_slot);
        s32 v4 = p->scale_x;
        p->scale_x = v4 + (v4 * 38) / 1000;
        p->phase++;
    } else {
        ((EspPoisonCloudSlot *)g_esp_cur_slot)->scale_x += 0;
    }
    {
        EspPoisonCloudSlot *p = ((EspPoisonCloudSlot *)g_esp_cur_slot);
        s32 v6 = p->scale_y;
        p->scale_y = v6 + v6 / 200;
    }
}

void esp_cmd_periodic_spark_blink(void) {

    if (((EspSparkBlinkSlot *)g_esp_cur_slot)->wall_or_blink != 0) {
        EspSparkBlinkSlot *p;
        ((EspSparkBlinkSlot *)g_esp_cur_slot)->wall_or_blink--;
        p = ((EspSparkBlinkSlot *)g_esp_cur_slot);
        if (p->frame_idx == 0x12) {
            EspKeyframeEntry *kf;
            p->frame_idx = 0xB;
            p->be_flg = 0x8000;
            kf = ((EspSparkBlinkSlot *)g_esp_cur_slot)->kf_tbl + ((EspSparkBlinkSlot *)g_esp_cur_slot)->frame_idx;
            ((EspSparkBlinkSlot *)g_esp_cur_slot)->frame_wait = kf->aux_byte;
        }
    } else {
        ((EspSparkBlinkSlot *)g_esp_cur_slot)->be_flg = 0xB803;
        ((EspSparkBlinkSlot *)g_esp_cur_slot)->wall_or_blink = ((actor_rand_u8() & 0xFF) % 30U) + 0x3C;
    }
}

void esp_cmd_zigzag_drift_update(void) {

    s16 tmp;
    if (((EspZigzagUpdateSlot *)g_esp_cur_slot)->sfx_or_flg != 0) {
        if (((EspZigzagUpdateSlot *)g_esp_cur_slot)->vel_y < ((EspZigzagUpdateSlot *)g_esp_cur_slot)->damage_enable) {
            ((EspZigzagUpdateSlot *)g_esp_cur_slot)->vel_x = (s8)((EspZigzagUpdateSlot *)g_esp_cur_slot)->phase_timer * ((u8)(actor_rand_u8() % 70) + 50);
            ((EspZigzagUpdateSlot *)g_esp_cur_slot)->vel_z = (s8)((EspZigzagUpdateSlot *)g_esp_cur_slot)->phase_timer * (u8)(actor_rand_u8() % 50);
            tmp = (u8)(actor_rand_u8() % 20) + 40;
            ((EspZigzagUpdateSlot *)g_esp_cur_slot)->sfx_or_flg = 0;
            ((EspZigzagUpdateSlot *)g_esp_cur_slot)->vel_y = tmp;
            ((EspZigzagUpdateSlot *)g_esp_cur_slot)->damage_enable = -(tmp * 3) / 10;
            ((EspZigzagUpdateSlot *)g_esp_cur_slot)->phase_timer = (s8)((s8)((EspZigzagUpdateSlot *)g_esp_cur_slot)->phase_timer * -1);
        }
    } else if (((EspZigzagUpdateSlot *)g_esp_cur_slot)->vel_y <= 0) {
        ((EspZigzagUpdateSlot *)g_esp_cur_slot)->sfx_or_flg = 1;
    }
}

void esp_cmd_kill_self(void) {

    EspKillSelfSlot *p = ((EspKillSelfSlot *)g_esp_cur_slot);
    p->cmd_id = 0;
    p->be_flg = 0;
}

void esp_cmd_zigzag_drift_init(void) {

    EspZigzagInitSlot *p;
    s32 v;

    ((EspZigzagInitSlot *)g_esp_cur_slot)->vel_x = ((EspZigzagInitSlot *)g_esp_cur_slot)->u42.b.drift_dir * ((u8)((actor_rand_u8() & 0xFF) % 70U) + 50);
    ((EspZigzagInitSlot *)g_esp_cur_slot)->vel_z = ((EspZigzagInitSlot *)g_esp_cur_slot)->u42.b.drift_dir * (u8)((actor_rand_u8() & 0xFF) % 50U);
    v = (u8)((actor_rand_u8() & 0xFF) % 20U) + 40;
    p = ((EspZigzagInitSlot *)g_esp_cur_slot);
    p->u42.phase_timer = (s8)(p->u42.b.drift_dir * -1);
    p->world_x = p->origin_xy;
    p->world_z = p->origin_z;
    p->vel_y = v;
    p->damage_enable = -(v * 3) / 10;
}

void esp_cmd_stop_and_set_frame6(void) {

    EspStopFrame6Slot *p1;
    EspStopFrame6Slot *p2;

    *(s32 *)((EspStopFrame6Slot *)g_esp_cur_slot) = 0;
    p1 = ((EspStopFrame6Slot *)g_esp_cur_slot);
    p1->acc_y = 0;
    p1->acc_x = 0;
    p2 = ((EspStopFrame6Slot *)g_esp_cur_slot);
    p2->frame_idx = 6;
    p2->vel_y = 0;
    p2->vel_x = 0;
    ((EspStopFrame6Slot *)g_esp_cur_slot)->frame_wait = ((EspStopKeyframe *)((u32)((EspStopFrame6Slot *)g_esp_cur_slot)->kf_tbl + (u32)(((EspStopFrame6Slot *)g_esp_cur_slot)->frame_idx << 3)))->aux_byte;
    ((EspStopFrame6Slot *)g_esp_cur_slot)->be_flg &= 0xA001;
}

void esp_cmd_clear_horiz_vel(void) {

    EspClearVelSlot *p = ((EspClearVelSlot *)g_esp_cur_slot);
    p->acc_x = 0;
    p->vel_x = 0;
    p->wall_or_blink = 0;
}

void esp_cmd_spawn_ripple_and_branch(void) {

    ((EspProjFullSlot *)g_esp_cur_slot)->cmd_id = 0x54;
    ((EspProjFullSlot *)g_esp_cur_slot)->sub_cmd_id = 0;
    esp_spawn_deferred(((EspProjFullSlot *)g_esp_cur_slot)->base_scale | 0x14000000, 0, &k_gte_identity_mtx, &((EspProjFullSlot *)g_esp_cur_slot)->world_x);
}

void esp_cmd_flame_pool_damage(void) {

    s32 pool_pos[3];
    EspFlamePoolHitbox hitbox;
    EspFlameDamageSlot *p = ((EspFlameDamageSlot *)g_esp_cur_slot);

    hitbox = k_esp_flame_pool_hitbox;
    pool_pos[0] = p->world_x;
    pool_pos[1] = p->world_y - 0x64;
    pool_pos[2] = p->world_z;
    if (wpn_check_box_hit_enemies(pool_pos, p->rot_y, &hitbox, 0x2002000A) != 0) {
        esp_cmd_stop_flame_pool_hit();
    }
}

void esp_cmd_spawn_blood_burst_a(void) {

    esp_spawn_deferred((((EspProjFullSlot *)g_esp_cur_slot)->on_hit_cmd << 0x10) | 0x09000800, (actor_rand_u8() & 0xFF) * 0x10, ((EspProjFullSlot *)g_esp_cur_slot)->owner_mtx_ptr, &((EspProjFullSlot *)g_esp_cur_slot)->ofs_x);
    esp_spawn_deferred(((((EspProjFullSlot *)g_esp_cur_slot)->on_hit_cmd + 1) << 0x10) | 0x09001000, (actor_rand_u8() & 0xFF) * 0x10, ((EspProjFullSlot *)g_esp_cur_slot)->owner_mtx_ptr, &((EspProjFullSlot *)g_esp_cur_slot)->ofs_x);
    esp_spawn_deferred(((((EspProjFullSlot *)g_esp_cur_slot)->on_hit_cmd + 2) << 0x10) | 0x09000C00, (actor_rand_u8() & 0xFF) * 0x10, ((EspProjFullSlot *)g_esp_cur_slot)->owner_mtx_ptr, &((EspProjFullSlot *)g_esp_cur_slot)->ofs_x);
    ((EspProjFullSlot *)g_esp_cur_slot)->cmd_id = 0x2A;
}

void esp_cmd_spawn_blood_burst_b(void) {

    esp_spawn_deferred(((((EspProjFullSlot *)g_esp_cur_slot)->on_hit_cmd + 3) << 0x10) | 0x09000C00, (actor_rand_u8() & 0xFF) * 0x10, ((EspProjFullSlot *)g_esp_cur_slot)->owner_mtx_ptr, &((EspProjFullSlot *)g_esp_cur_slot)->ofs_x);
    esp_spawn_deferred(((((EspProjFullSlot *)g_esp_cur_slot)->on_hit_cmd + 4) << 0x10) | 0x09000A00, (actor_rand_u8() & 0xFF) * 0x10, ((EspProjFullSlot *)g_esp_cur_slot)->owner_mtx_ptr, &((EspProjFullSlot *)g_esp_cur_slot)->ofs_x);
    ((EspProjFullSlot *)g_esp_cur_slot)->cmd_id = 0;
}

void esp_cmd_stick_to_floor_frame30(void) {

    EspStickKeyframe *p;

    ((EspStickFloorSlot *)g_esp_cur_slot)->cmd_id = 0;
    ((EspStickFloorSlot *)g_esp_cur_slot)->sub_cmd_id = 0;
    ((EspStickFloorSlot *)g_esp_cur_slot)->world_y = ((EspStickFloorSlot *)g_esp_cur_slot)->burn_tick;
    ((EspStickFloorSlot *)g_esp_cur_slot)->frame_idx = 0x1E;
    p = ((EspStickFloorSlot *)g_esp_cur_slot)->kf_tbl;
    p += ((EspStickFloorSlot *)g_esp_cur_slot)->frame_idx;
    ((EspStickFloorSlot *)g_esp_cur_slot)->frame_wait = p->aux_byte;
    ((EspStickFloorSlot *)g_esp_cur_slot)->be_flg &= ~2;
}

void esp_cmd_shell_bounce_floor(void) {

    EspSfxVec3 v;
    u32 id;

    ((EspShellBounceSlot *)g_esp_cur_slot)->aux_byte = 35;
    ((EspShellBounceSlot *)g_esp_cur_slot)->vel_x = (((EspShellBounceSlot *)g_esp_cur_slot)->vel_x * 60) / 100;
    ((EspShellBounceSlot *)g_esp_cur_slot)->vel_y = -(((EspShellBounceSlot *)g_esp_cur_slot)->vel_y * 40) / 100;
    ((EspShellBounceSlot *)g_esp_cur_slot)->vel_z = (actor_rand_u8() & 3) * 3;
    id = (((EspShellBounceSlot *)g_esp_cur_slot)->sfx_or_flg << 16) | 1;
    v.vx = ((EspShellBounceSlot *)g_esp_cur_slot)->world_x;
    v.vy = ((EspShellBounceSlot *)g_esp_cur_slot)->world_y;
    v.vz = ((EspShellBounceSlot *)g_esp_cur_slot)->world_z;
    sndmgr_queue_sfx_3d(id, &v);
}

void esp_cmd_shell_bounce_wall(void) {

    s32 sfx_pos[3];
    EspProjFullSlot *p;
    u32 tmp;

    ((EspProjFullSlot *)g_esp_cur_slot)->on_wall_cmd = 0x23;
    ((EspProjFullSlot *)g_esp_cur_slot)->vel_x *= -1;
    ((EspProjFullSlot *)g_esp_cur_slot)->vel_z = (actor_rand_u8() & 3) * 3;
    p = ((EspProjFullSlot *)g_esp_cur_slot);
    tmp = (p->sfx_or_flg << 16) | 1;
    sfx_pos[0] = p->world_x;
    sfx_pos[1] = p->world_y;
    sfx_pos[2] = p->world_z;
    sndmgr_queue_sfx_3d(tmp, sfx_pos);
}

void esp_cmd_init_spark_arc(void) {

    ((EspSparkArcSlot *)g_esp_cur_slot)->vel_y = ((EspSparkArcSlot *)g_esp_cur_slot)->aux_byte = ((EspSparkArcSlot *)g_esp_cur_slot)->acc_y = 0;
    ((EspSparkArcSlot *)g_esp_cur_slot)->cmd_id = 0x13;
    ((EspSparkArcSlot *)g_esp_cur_slot)->sub_cmd_id = 0x1D;
    ((EspSparkArcSlot *)g_esp_cur_slot)->vel_x = 0xB4;
    ((EspSparkArcSlot *)g_esp_cur_slot)->acc_x = 0xF6 - ((actor_rand_u8() & 0xFF) % 11U);
    ((EspSparkArcSlot *)g_esp_cur_slot)->phase_timer = (actor_rand_u8() & 7) + 0x26;
    ((EspSparkArcSlot *)g_esp_cur_slot)->sfx_or_flg &= ~1;
}
