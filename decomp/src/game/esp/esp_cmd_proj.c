/* game/esp/esp_cmd_proj.c (32 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define ESP_GRENADE_WATER_Y_OFF     500
#define ESP_SPAWN_WATER_SPLASH      0x1A051C00
#define ESP_LIGHT_FIRE_R            0xA0
#define ESP_LIGHT_FIRE_G            0x82
#define ESP_LIGHT_FIRE_B            0x3C
#define ESP_FLOOR_QUERY_RANGE       0x2000
#define ESP_FLOOR_Y_MARGIN          10
#define ESP_GRENADE_HIT_Y_UP        1000
#define ESP_GRENADE_HIT_Y_SPAN      2000
#define ESP_GRENADE_HIT_ARG_BASE    0x30009
#define ESP_BE_FLAG_HIT             0x80
#define ESP_CMD_GRENADE_FLY         0x16
#define ESP_SUB_GRENADE_FLY         0x0F
#define ESP_BE_GRENADE_INIT         0xB403
#define ESP_DRAW_FLAG_ACTIVE        0x20
#define ESP_FRAME_GRENADE_START     0x12
#define ESP_GRENADE_LIFE_EXPL_BASE  10
#define ESP_GRENADE_LIFE_DEFAULT    0x0F
#define ESP_SCALE_EXPAND_STEP       0x100
#define ESP_FLAME_DAMAGE_TICK_MIN   16
#define ESP_FLAME_SCALE_PCT_DENOM   1000
#define ESP_FLAME_SHRINK_X_NUM      990
#define ESP_FLAME_SHRINK_Y_NUM      980
#define ESP_FLAME_GROW_X_NUM        1009
#define ESP_FLAME_GROW_Y_NUM        1002
#define ESP_FLAME_SHRINK_TIMER_BASE 90
#define ESP_FLAME_SHRINK_TIMER_MOD_U 11U
#define ESP_FLAME_GROW_TIMER_BASE   30
#define ESP_SMOKE_SCALE_OFFSET      0xB00
#define ESP_SPAWN_SMOKE_TRAIL       0x03090000
#define ESP_HIT_BURST_A_SCALE_NUM   0x96
#define ESP_PCT_DENOM               100
#define ESP_SPAWN_HIT_BURST_A       0x030B0000
#define ESP_SPAWN_HIT_BURST_B       0x030A1800
#define ESP_ROCKET_BOUNDS_MAX       32000
#define ESP_ROCKET_HITBOX_X         (-800)
#define ESP_ROCKET_HITBOX_W         400
#define ESP_ROCKET_HITBOX_H         200
#define ESP_ROCKET_HIT_AIR          0x30011
#define ESP_ROCKET_HIT_FLOOR        0x20011
#define ESP_BE_EMBER_INIT           0xB003
#define ESP_CMD_EMBER               0x3A
#define ESP_SUB_EMBER               0x1C
#define ESP_EMBER_TIMER_BASE        8
#define ESP_EMBER_CEIL_CHECK_Y      900
#define ESP_FIRE_TRAIL_MIN_VEL      0x3D
#define ESP_FIRE_TRAIL_INTERVAL     15U
#define ESP_SPAWN_FIRE_POOL         0x05040000
#define ESP_FIRE_TRAIL_FLOOR_OFF    100
#define ESP_FIRE_POOL_BURN_STEP     50
#define ESP_FIRE_POOL_BURN_BASE     700
#define ESP_SPAWN_POISON_CHAIN      0x0A000000
#define ESP_SUB_POISON_CHAIN_NEXT   0x35
#define ESP_POISON_HIT_RADIUS       0x320
#define ESP_POISON_HIT_DAMAGE       0x14
#define ESP_POISON_ACTOR_PL_MAX     0x10U
#define ESP_PL_POISON_DURATION      0x1518
#define ESP_PL_POISON_TICK_INIT     0x1E
#define ESP_PL_STATUS_POISONED      0x80
#define ESP_POISON_RUMBLE_DUR       0x0E
#define ESP_POISON_RUMBLE_START     0xB4
#define ESP_POISON_RUMBLE_END       0x3C
#define ESP_POISON_GROW_STEPS       20
#define ESP_POISON_GROW_X_NUM       38
#define ESP_POISON_GROW_Y_DIV       200
#define ESP_SPARK_BLINK_END_FRAME   0x12
#define ESP_SPARK_BLINK_LOOP_FRAME  0x0B
#define ESP_BE_SPARK_HIDDEN         0x8000
#define ESP_BE_SPARK_VISIBLE        0xB803
#define ESP_SPARK_BLINK_DELAY_MOD   30U
#define ESP_SPARK_BLINK_DELAY_BASE  0x3C
#define ESP_ZIGZAG_VX_MOD           70
#define ESP_ZIGZAG_VX_MOD_U         70U
#define ESP_ZIGZAG_VX_BASE          50
#define ESP_ZIGZAG_VZ_MOD           50
#define ESP_ZIGZAG_VZ_MOD_U         50U
#define ESP_ZIGZAG_VY_MOD           20
#define ESP_ZIGZAG_VY_MOD_U         20U
#define ESP_ZIGZAG_VY_BASE          40
#define ESP_ZIGZAG_REBOUND_DIV      10
#define ESP_BE_STOP_KEEP_MASK       0xA001
#define ESP_CMD_RIPPLE_BRANCH       0x54
#define ESP_SPAWN_RIPPLE            0x14000000
#define ESP_FLAME_POOL_Y_OFF        0x64
#define ESP_FLAME_POOL_HIT_ARG      0x2002000A
#define ESP_SPAWN_BLOOD_S           0x09000800
#define ESP_SPAWN_BLOOD_L           0x09001000
#define ESP_SPAWN_BLOOD_M           0x09000C00
#define ESP_SPAWN_BLOOD_N           0x09000A00
#define ESP_BLOOD_SUB_SHIFT         16
#define ESP_BLOOD_YAW_STEP          16
#define ESP_CMD_BLOOD_BURST_B       0x2A
#define ESP_FRAME_STICK_FLOOR       0x1E
#define ESP_SHELL_BOUNCE_NEXT_CMD   35
#define ESP_SHELL_VX_DAMP_PCT       60
#define ESP_SHELL_VY_DAMP_PCT       40
#define ESP_CMD_SPARK_ARC           0x13
#define ESP_SUB_SPARK_ARC           0x1D
#define ESP_SPARK_ARC_INIT_VX       0xB4
#define ESP_SPARK_ARC_ACC_BASE      0xF6
#define ESP_SPARK_ARC_ACC_MOD_U     11U
#define ESP_SPARK_ARC_TIMER_BASE    0x26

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
    F5_PTR_CELL(EspKeyframeEntry) kf_tbl;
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
    F5_PTR_CELL(EspEmberKeyframe) kf_tbl;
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
    u8 pad0[3]; u8 wall_or_blink; u8 pad4[0x14]; u16 be_flg; u8 pad1A[6]; u8 frame_wait; u8 frame_idx; u8 pad22[0x4E]; F5_PTR_CELL(EspKeyframeEntry) kf_tbl;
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
    F5_PTR_CELL(EspStopKeyframe) kf_tbl;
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
    F5_PTR_CELL(EspStickKeyframe) kf_tbl;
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

extern F5_PTR_CELL(u8) g_esp_cur_slot;
extern u8 g_esp_slot_pool[];
extern u8 g_game_state[];
extern F5_FPTR_CELL(EspCmdDispatchFn) k_esp_cmd_dispatch_table[];
extern u8 actor_rand_u8(void);
extern void esp_emit_dynamic_light(s32, s32, s32);
extern u8 esp_spawn_deferred(u32, s32, void *, void *);
extern s32 sca_query_floor_ceil_y(void *, s32, s32, s32);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern void *wpn_check_box_hit_enemies(void *, s32, void *, u32);

void esp_cmd_grenade_fly_check(void) {

    s32 query_pos[3];
    EspHitbox8 hitbox = k_esp_grenade_fly_hitbox;
    s32 h;
    s32 hit;

    h = aot_get_water_height_at(F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->world_x, F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->world_z);
    if (h != 0) {
        do { if (h < F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->world_y) goto hit_top; } while (0);
    }
    goto do_else;
hit_top:
    {
        F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->world_y += ESP_GRENADE_WATER_Y_OFF;
        esp_spawn_deferred(ESP_SPAWN_WATER_SPLASH, F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->rot_y, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->world_x);
        F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->on_hit_cmd + F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->phase], EspCmdDispatchFn)(F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->phase);
    } return;
do_else:
    {
    F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->life_cnt--;
    query_pos[0] = F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->world_x;
    query_pos[1] = F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->world_y;
    query_pos[2] = F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->world_z;
    esp_emit_dynamic_light(ESP_LIGHT_FIRE_R, ESP_LIGHT_FIRE_G, ESP_LIGHT_FIRE_B);
    F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->floor_y = sca_query_floor_ceil_y(query_pos, 2, ESP_FLOOR_QUERY_RANGE, 0) - ESP_FLOOR_Y_MARGIN;
    query_pos[1] += ESP_GRENADE_HIT_Y_UP;
    hit = F5_PTR_ADDR(wpn_check_box_hit_enemies(query_pos, F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->rot_y, &hitbox, F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->phase + ESP_GRENADE_HIT_ARG_BASE));
    query_pos[1] -= ESP_GRENADE_HIT_Y_SPAN;
    hit += F5_PTR_ADDR(wpn_check_box_hit_enemies(query_pos, F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->rot_y, &hitbox, F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->phase + ESP_GRENADE_HIT_ARG_BASE));
    if (hit != 0 || F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->life_cnt == 0) {
        F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->be_flg |= ESP_BE_FLAG_HIT;
        ((EspGameStateHitPos *)g_game_state)->hit_pos_x = F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->world_x;
        ((EspGameStateHitPos *)g_game_state)->hit_pos_y = F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->world_y;
        ((EspGameStateHitPos *)g_game_state)->hit_pos_z = F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->world_z;
        F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->on_hit_cmd + F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->phase], EspCmdDispatchFn)(F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->phase);
    } else if (g_sca_query_hit_flags != 0) {
        F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->vel_x -= (s8)F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->acc_x;
        F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->vel_y -= (s8)F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->acc_y;
        F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->vel_z -= (s8)F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->acc_z;
        F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->local_x -= F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->vel_x;
        F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->local_y -= F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->vel_y;
        F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->local_z -= F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->vel_z;
        F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->vel_x -= (s8)F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->acc_x;
        F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->vel_y -= (s8)F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->acc_y;
        F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->vel_z -= (s8)F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->acc_z;
        F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->local_x -= F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->vel_x / 3;
        F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->local_y -= F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->vel_y / 3;
        F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->local_z -= F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->vel_z / 3;
        esp_update_world_pos();
        F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->on_wall_cmd + F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->phase], EspCmdDispatchFn)(F5_PTR_GET(g_esp_cur_slot, EspGrenadeFlySlot)->phase);
    }
    }
}

void esp_cmd_init_floor_tracker(void) {

    s32 query_pos[3];
    query_pos[0] = (s32) F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->world_x;
    query_pos[1] = (s32) F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->world_y;
    query_pos[2] = (s32) F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->world_z;
    F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->u14.floor_y = sca_query_floor_ceil_y(query_pos, 2, ESP_FLOOR_QUERY_RANGE, 0);
    F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->cmd_id = F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->life_cnt;
    F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->sub_cmd_id = 5;
}

void esp_cmd_init_grenade_round(void) {

    s32 pad[6];

    F5_PTR_GET(g_esp_cur_slot, EspGrenadeInitSlot)->phase = (u8)((EspGameStateEquip *)g_game_state)->equip_wpn_id - WPN_GRENADE_EXPL;
    F5_PTR_GET(g_esp_cur_slot, EspGrenadeInitSlot)->cmd_id = ESP_CMD_GRENADE_FLY;
    F5_PTR_GET(g_esp_cur_slot, EspGrenadeInitSlot)->sub_cmd_id = ESP_SUB_GRENADE_FLY;
    F5_PTR_GET(g_esp_cur_slot, EspGrenadeInitSlot)->be_flg = ESP_BE_GRENADE_INIT;
    F5_PTR_GET(g_esp_cur_slot, EspGrenadeInitSlot)->draw_flg |= ESP_DRAW_FLAG_ACTIVE;
    F5_PTR_GET(g_esp_cur_slot, EspGrenadeInitSlot)->frame_idx = ESP_FRAME_GRENADE_START;
    F5_PTR_GET(g_esp_cur_slot, EspGrenadeInitSlot)->frame_wait = F5_PTR(EspKeyframeEntry, F5_PTR_ADDR(F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspGrenadeInitSlot)->kf_tbl, EspKeyframeEntry)) + (u32)(F5_PTR_GET(g_esp_cur_slot, EspGrenadeInitSlot)->frame_idx << 3))->aux_byte;
    if ((((EspGameStateEquip *)g_game_state)->equip_wpn_id & BIT_MASK_5) == WPN_GRENADE_EXPL) {
        F5_PTR_GET(g_esp_cur_slot, EspGrenadeInitSlot)->life_cnt = (actor_rand_u8() % 3U) + ESP_GRENADE_LIFE_EXPL_BASE;
    } else {
        EspGrenadeInitSlot *p0 = F5_PTR_GET(g_esp_cur_slot, EspGrenadeInitSlot);
        p0->life_cnt = ESP_GRENADE_LIFE_DEFAULT;
        if ((F5_PTR_ADDR(p0) << 1) & 1U) {
            F5_PTR_GET(g_esp_cur_slot, EspGrenadeInitSlot)->life_cnt = (u8)((EspGameStateEquip *)g_game_state)->equip_wpn_id;
        }
    }
    esp_cmd_grenade_fly_check();
}

void esp_cmd_expand_width_step(void) {

    F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->scale_x = (u16)(F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->scale_x + ESP_SCALE_EXPAND_STEP);
}

void esp_cmd_fire_flame_lifecycle(void) {

    if (F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->damage_enable != 0) {
        if (F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->burn_tick >= ESP_FLAME_DAMAGE_TICK_MIN && F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->scale_x > FX_ONE) {
            esp_cmd_flame_pool_damage();
        }
        F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->burn_tick++;
    }
    switch (F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->phase) {
    case ESP_FLAME_PHASE_KILL:
        {
            EspFlameLifeSlot *p = F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot);
            p->cmd_id = 0;
            p->be_flg = 0;
        }
        return;
    case ESP_FLAME_PHASE_SHRINK:
        if (F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->phase_timer != 0) {
            F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->phase_timer--;
            F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->scale_x = (F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->scale_x * ESP_FLAME_SHRINK_X_NUM) / ESP_FLAME_SCALE_PCT_DENOM;
            F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->scale_y = (F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->scale_y * ESP_FLAME_SHRINK_Y_NUM) / ESP_FLAME_SCALE_PCT_DENOM;
            return;
        }
        F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->phase = ESP_FLAME_PHASE_KILL;
        return;
    case ESP_FLAME_PHASE_GROW:
        if (F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->phase_timer != 0) {
            F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->phase_timer--;
            F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->scale_x = (F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->scale_x * ESP_FLAME_GROW_X_NUM) / ESP_FLAME_SCALE_PCT_DENOM;
            F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->scale_y = (F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->scale_y * ESP_FLAME_GROW_Y_NUM) / ESP_FLAME_SCALE_PCT_DENOM;
            return;
        }
        F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->phase = ESP_FLAME_PHASE_SHRINK;
        F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->phase_timer = (u8)((u8)actor_rand_u8() % ESP_FLAME_SHRINK_TIMER_MOD_U) + ESP_FLAME_SHRINK_TIMER_BASE;
        return;
    case ESP_FLAME_PHASE_BURN:
        if (F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->phase_timer != 0) {
            F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->phase_timer--;
            return;
        }
        F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->phase = ESP_FLAME_PHASE_GROW;
        F5_PTR_GET(g_esp_cur_slot, EspFlameLifeSlot)->phase_timer = (actor_rand_u8() & 7) + ESP_FLAME_GROW_TIMER_BASE;
        return;
    }
}

s32 esp_cmd_kill_on_wall_hit(void) {

    s32 query_pos[3];
    EspWallKillSlot *hit_slot;
    query_pos[0] = (s32) F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->world_x;
    query_pos[1] = (s32) F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->world_y;
    query_pos[2] = (s32) F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->world_z;
    sca_query_floor_ceil_y(query_pos, 2, ESP_FLOOR_QUERY_RANGE, 0);
    hit_slot = F5_PTR(EspWallKillSlot, g_sca_query_hit_flags);
    if (hit_slot != 0) {
        hit_slot = F5_PTR_GET(g_esp_cur_slot, EspWallKillSlot);
        hit_slot->cmd_id = 0;
        hit_slot->be_flg = 0;
    }
    return (s32)F5_PTR_ADDR(hit_slot);
}

void esp_cmd_emit_smoke_trail(void) {

    u8 smoke_timer;

    smoke_timer = F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->on_hit_cmd;
    if (smoke_timer != 0) {
        if (!(smoke_timer & 1)) {
            if ((F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->world_x + F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->world_y + F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->world_z) != 0) {
                esp_spawn_deferred((F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->base_scale + ESP_SMOKE_SCALE_OFFSET) | ESP_SPAWN_SMOKE_TRAIL, 0, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->world_x);
            }
        }
        F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->on_hit_cmd = (u8)(F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->on_hit_cmd - 1);
    }
}

void esp_cmd_spawn_hit_burst_a(void) {

    esp_spawn_deferred(((F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->base_scale * ESP_HIT_BURST_A_SCALE_NUM) / ESP_PCT_DENOM) | ESP_SPAWN_HIT_BURST_A, 0, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->world_x);
}

void esp_cmd_spawn_hit_burst_b(void) {

    esp_spawn_deferred(ESP_SPAWN_HIT_BURST_B, 0, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->world_x);
}

void esp_cmd_rocket_fly_check(void) {

    s32 query_pos[3];
    s16 hitbox[4] = { ESP_ROCKET_HITBOX_X, 0, ESP_ROCKET_HITBOX_W, ESP_ROCKET_HITBOX_H };
    s32 floor_y;

    {
        EspRocketFlySlot *p = F5_PTR_GET(g_esp_cur_slot, EspRocketFlySlot);
        if (p->world_x > ESP_ROCKET_BOUNDS_MAX || p->world_z > ESP_ROCKET_BOUNDS_MAX) {
            p->cmd_id = 0;
            p->be_flg = 0;
        }
    }
    {
        EspRocketFlySlot *p = F5_PTR_GET(g_esp_cur_slot, EspRocketFlySlot);
        if (p->world_x < -ESP_ROCKET_BOUNDS_MAX || p->world_z < -ESP_ROCKET_BOUNDS_MAX) {
            p->cmd_id = 0;
            p->be_flg = 0;
        }
    }
    query_pos[0] = F5_PTR_GET(g_esp_cur_slot, EspRocketFlySlot)->world_x;
    query_pos[1] = F5_PTR_GET(g_esp_cur_slot, EspRocketFlySlot)->world_y;
    query_pos[2] = F5_PTR_GET(g_esp_cur_slot, EspRocketFlySlot)->world_z;
    esp_emit_dynamic_light(ESP_LIGHT_FIRE_R, ESP_LIGHT_FIRE_G, ESP_LIGHT_FIRE_B);
    if (wpn_check_box_hit_enemies(query_pos, F5_PTR_GET(g_esp_cur_slot, EspRocketFlySlot)->rot_y, hitbox, ESP_ROCKET_HIT_AIR) != NULL) {
        ((EspGameStateRocketHit *)g_game_state)->hit_pos_x = F5_PTR_GET(g_esp_cur_slot, EspRocketFlySlot)->world_x;
        ((EspGameStateRocketHit *)g_game_state)->hit_pos_y = F5_PTR_GET(g_esp_cur_slot, EspRocketFlySlot)->world_y;
        ((EspGameStateRocketHit *)g_game_state)->hit_pos_z = F5_PTR_GET(g_esp_cur_slot, EspRocketFlySlot)->world_z;
        F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspRocketFlySlot)->on_hit_cmd], EspCmdDispatchFn)();
        return;
    }
    floor_y = sca_query_floor_ceil_y(query_pos, 2, ESP_FLOOR_QUERY_RANGE, 0);
    query_pos[1] = floor_y;
    F5_PTR_GET(g_esp_cur_slot, EspRocketFlySlot)->floor_y = floor_y - ESP_FLOOR_Y_MARGIN;
    if (wpn_check_box_hit_enemies(query_pos, F5_PTR_GET(g_esp_cur_slot, EspRocketFlySlot)->rot_y, hitbox, ESP_ROCKET_HIT_FLOOR) != NULL) {
        F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspRocketFlySlot)->on_hit_cmd], EspCmdDispatchFn)();
        return;
    }
    if (g_sca_query_hit_flags != 0) {
        EspRocketFlySlot *p = F5_PTR_GET(g_esp_cur_slot, EspRocketFlySlot);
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
        F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspRocketFlySlot)->on_wall_cmd], EspCmdDispatchFn)();
    }
}

void esp_cmd_kill_below_water(void) {

    s32 water_y;
    EspWaterKillSlot *p;

    water_y = aot_get_water_height_at(F5_PTR_GET(g_esp_cur_slot, EspWaterKillSlot)->world_x, F5_PTR_GET(g_esp_cur_slot, EspWaterKillSlot)->world_z);
    if (water_y != 0) {
        p = F5_PTR_GET(g_esp_cur_slot, EspWaterKillSlot);
        if (water_y < p->world_y) {
            p->cmd_id = 0;
            p->be_flg = 0;
        }
    }
}

void esp_cmd_add_scale_delta(void) {

    F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->scale_x = (u16)(F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->scale_x + F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->sfx_or_flg);
    F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->scale_y = (u16)(F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->scale_y + F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->u14.s.scale_dy);
}

void esp_cmd_init_burning_ember(void) {

    VECTOR vec;

    F5_PTR_GET(g_esp_cur_slot, EspEmberInitSlot)->be_flg = ESP_BE_EMBER_INIT;
    F5_PTR_GET(g_esp_cur_slot, EspEmberInitSlot)->draw_flg |= ESP_DRAW_FLAG_ACTIVE;
    F5_PTR_GET(g_esp_cur_slot, EspEmberInitSlot)->frame_idx = actor_rand_u8() % 3U;
    F5_PTR_GET(g_esp_cur_slot, EspEmberInitSlot)->frame_wait = F5_PTR(EspEmberKeyframe, F5_PTR_ADDR(F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspEmberInitSlot)->kf_tbl, EspEmberKeyframe)) + (u32)(F5_PTR_GET(g_esp_cur_slot, EspEmberInitSlot)->frame_idx << 3))->aux_byte;
    vec.vx = F5_PTR_GET(g_esp_cur_slot, EspEmberInitSlot)->world_x;
    vec.vy = F5_PTR_GET(g_esp_cur_slot, EspEmberInitSlot)->world_y;
    vec.vz = F5_PTR_GET(g_esp_cur_slot, EspEmberInitSlot)->world_z;
    F5_PTR_GET(g_esp_cur_slot, EspEmberInitSlot)->floor_y = sca_query_floor_ceil_y(&vec, 2, ESP_FLOOR_QUERY_RANGE, 0);
    F5_PTR_GET(g_esp_cur_slot, EspEmberInitSlot)->cmd_id = ESP_CMD_EMBER;
    F5_PTR_GET(g_esp_cur_slot, EspEmberInitSlot)->sub_cmd_id = ESP_SUB_EMBER;
    F5_PTR_GET(g_esp_cur_slot, EspEmberInitSlot)->phase = ESP_FLAME_PHASE_GROW;
    F5_PTR_GET(g_esp_cur_slot, EspEmberInitSlot)->phase_timer = (u8)(actor_rand_u8() % 3U) + ESP_EMBER_TIMER_BASE;
}

void esp_cmd_ember_bounce_check(void) {

    s32 vec[3];
    s32 h;

    h = aot_get_water_height_at(F5_PTR_GET(g_esp_cur_slot, EspEmberBounceSlot)->world_x, F5_PTR_GET(g_esp_cur_slot, EspEmberBounceSlot)->world_z);
    if (h != 0 && h < F5_PTR_GET(g_esp_cur_slot, EspEmberBounceSlot)->world_y) {
        F5_PTR_GET(g_esp_cur_slot, EspEmberBounceSlot)->be_flg = F5_PTR_GET(g_esp_cur_slot, EspEmberBounceSlot)->cmd_id = 0;
    }
    if (F5_PTR_GET(g_esp_cur_slot, EspEmberBounceSlot)->vel_x < 0) {
        F5_PTR_GET(g_esp_cur_slot, EspEmberBounceSlot)->vel_x = F5_PTR_GET(g_esp_cur_slot, EspEmberBounceSlot)->acc_x = 0;
    }
    vec[0] = F5_PTR_GET(g_esp_cur_slot, EspEmberBounceSlot)->world_x;
    vec[1] = F5_PTR_GET(g_esp_cur_slot, EspEmberBounceSlot)->world_y - ESP_EMBER_CEIL_CHECK_Y;
    vec[2] = F5_PTR_GET(g_esp_cur_slot, EspEmberBounceSlot)->world_z;
    h = sca_query_floor_ceil_y(vec, 2, ESP_FLOOR_QUERY_RANGE, 0);
    vec[1] += ESP_EMBER_CEIL_CHECK_Y;
    if (h < vec[1]) {
        F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspEmberBounceSlot)->aux_byte], EspCmdDispatchFn)();
        return;
    }
    if (g_sca_query_hit_flags != 0) {
        if (h != F5_PTR_GET(g_esp_cur_slot, EspEmberBounceSlot)->floor_y) {
            F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspEmberBounceSlot)->aux_byte], EspCmdDispatchFn)();
        } else {
            F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspEmberBounceSlot)->wall_or_blink], EspCmdDispatchFn)();
        }
    }
    F5_PTR_GET(g_esp_cur_slot, EspEmberBounceSlot)->floor_y = h;
}

void esp_cmd_fire_drop_trail(void) {

    VECTOR vec;
    s16 v;
    u8 idx;

    v = F5_PTR_GET(g_esp_cur_slot, EspFireTrailSlot)->vel_x;
    if (v <= 0) {
        F5_PTR_GET(g_esp_cur_slot, EspFireTrailSlot)->vel_x = F5_PTR_GET(g_esp_cur_slot, EspFireTrailSlot)->acc_x = 0;
    } else if (v >= ESP_FIRE_TRAIL_MIN_VEL) {
        if ((u8)(F5_PTR_GET(g_esp_cur_slot, EspFireTrailSlot)->aux_byte % ESP_FIRE_TRAIL_INTERVAL) == 0) {
            idx = esp_spawn_deferred((((s32)(F5_PTR_GET(g_esp_cur_slot, EspFireTrailSlot)->base_scale * 4)) / 5) | ESP_SPAWN_FIRE_POOL, F5_PTR_GET(g_esp_cur_slot, EspFireTrailSlot)->rot_y, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspFireTrailSlot)->world_x);
            if (idx < INVALID_IDX_U8) {
                ((EspPoolDamageSlot *)g_esp_slot_pool)[idx].damage_enable = 1;
            }
        }
    }
    F5_PTR_GET(g_esp_cur_slot, EspFireTrailSlot)->aux_byte++;
    vec.vx = F5_PTR_GET(g_esp_cur_slot, EspFireTrailSlot)->world_x;
    vec.vy = F5_PTR_GET(g_esp_cur_slot, EspFireTrailSlot)->world_y - ESP_FIRE_TRAIL_FLOOR_OFF;
    vec.vz = F5_PTR_GET(g_esp_cur_slot, EspFireTrailSlot)->world_z;
    sca_query_floor_ceil_y(&vec, 2, ESP_FLOOR_QUERY_RANGE, 0);
    if (g_sca_query_hit_flags != 0) {
        F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspFireTrailSlot)->wall_or_blink], EspCmdDispatchFn)();
    }
}

void esp_cmd_init_fire_pool_timer(void) {

    esp_cmd_next_keyframe_rand();
    if (F5_PTR_GET(g_esp_cur_slot, EspFireTimerSlot)->effect_flg == 4) {
        F5_PTR_GET(g_esp_cur_slot, EspFireTimerSlot)->phase = ESP_FLAME_PHASE_GROW;
        F5_PTR_GET(g_esp_cur_slot, EspFireTimerSlot)->phase_timer = (actor_rand_u8() & 7) + 2;
    } else {
        F5_PTR_GET(g_esp_cur_slot, EspFireTimerSlot)->phase = ESP_FLAME_PHASE_BURN;
        F5_PTR_GET(g_esp_cur_slot, EspFireTimerSlot)->phase_timer = ((u8)(actor_rand_u8() & BYTE_MASK) % 6U) * ESP_FIRE_POOL_BURN_STEP + ESP_FIRE_POOL_BURN_BASE;
    }
}

void esp_cmd_spawn_poison_chain(void) {

    if (F5_PTR_GET(g_esp_cur_slot, EspPoisonChainSlot)->phase_timer >= 4) {
        if (F5_PTR_GET(g_esp_cur_slot, EspPoisonChainSlot)->phase != 0) {
            if (F5_PTR_GET(g_esp_cur_slot, EspPoisonChainSlot)->phase < 3) {
                u8 id = esp_spawn_deferred(F5_PTR_GET(g_esp_cur_slot, EspPoisonChainSlot)->base_scale | ESP_SPAWN_POISON_CHAIN, F5_PTR_GET(g_esp_cur_slot, EspPoisonChainSlot)->rot_y, F5_PTR(void, F5_PTR_GET(g_esp_cur_slot, EspPoisonChainSlot)->owner_mtx_ptr), F5_PTR_GET(g_esp_cur_slot, EspPoisonChainSlot)->offset_vec);
                if (id < BYTE_MASK_U) {
                    ((EspPoisonChainSlot *)g_esp_slot_pool)[id].phase = F5_PTR_GET(g_esp_cur_slot, EspPoisonChainSlot)->phase + 1;
                }
            }
        } else {
            u8 id = esp_spawn_deferred(F5_PTR_GET(g_esp_cur_slot, EspPoisonChainSlot)->base_scale | ESP_SPAWN_POISON_CHAIN, F5_PTR_GET(g_esp_cur_slot, EspPoisonChainSlot)->rot_y, F5_PTR(void, F5_PTR_GET(g_esp_cur_slot, EspPoisonChainSlot)->owner_mtx_ptr), F5_PTR_GET(g_esp_cur_slot, EspPoisonChainSlot)->offset_vec);
            if (id < BYTE_MASK_U) {
                ((EspPoisonChainSlot *)g_esp_slot_pool)[id].phase = 1;
                ((EspPoisonChainSlot *)g_esp_slot_pool)[id].phase_timer = 1;
            }
        }
        esp_cmd_init_floor_tracker();
        F5_PTR_GET(g_esp_cur_slot, EspPoisonChainSlot)->sub_cmd_id = ESP_SUB_POISON_CHAIN_NEXT;
    } else {
        F5_PTR_GET(g_esp_cur_slot, EspPoisonChainSlot)->phase_timer++;
    }
}

void esp_cmd_poison_cloud_hit(void) {

    s32 cloud_pos[3];
    s32 pad[1];
    EspHitActor *hit;
    (void)&pad;

    cloud_pos[0] = F5_PTR_GET(g_esp_cur_slot, EspPoisonCloudSlot)->world_x;
    cloud_pos[1] = F5_PTR_GET(g_esp_cur_slot, EspPoisonCloudSlot)->world_y;
    cloud_pos[2] = F5_PTR_GET(g_esp_cur_slot, EspPoisonCloudSlot)->world_z;
    hit = wpn_check_radius_hit_players(cloud_pos, ESP_POISON_HIT_RADIUS, ESP_POISON_HIT_DAMAGE);
    if (hit != NULL) {
        if (hit->acc_x < ESP_POISON_ACTOR_PL_MAX) {
            if (F5_PTR_GET(g_esp_cur_slot, EspPoisonCloudSlot)->effect_flg & 8) {
                ((EspGameStatePoison *)g_game_state)->pl_poison_timer = ESP_PL_POISON_DURATION;
                ((EspGameStatePoison *)g_game_state)->pl_poison_tick = ESP_PL_POISON_TICK_INIT;
                ((EspGameStatePoison *)g_game_state)->pl_status_flg |= ESP_PL_STATUS_POISONED;
            }
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(ESP_POISON_RUMBLE_DUR, ESP_POISON_RUMBLE_START, ESP_POISON_RUMBLE_END, 0);
        } else if (F5_PTR_GET(g_esp_cur_slot, EspPoisonCloudSlot)->effect_flg & 8) {
            ((EspGameStatePoison *)g_game_state)->partner_poison_flg |= 1;
        }
        F5_FPTR_GET(k_esp_cmd_dispatch_table[F5_PTR_GET(g_esp_cur_slot, EspPoisonCloudSlot)->on_hit_cmd], EspCmdDispatchFn)();
        return;
    }
    if (F5_PTR_GET(g_esp_cur_slot, EspPoisonCloudSlot)->phase < ESP_POISON_GROW_STEPS) {
        EspPoisonCloudSlot *p = F5_PTR_GET(g_esp_cur_slot, EspPoisonCloudSlot);
        s32 v4 = p->scale_x;
        p->scale_x = v4 + (v4 * ESP_POISON_GROW_X_NUM) / ESP_FLAME_SCALE_PCT_DENOM;
        p->phase++;
    } else {
        F5_PTR_GET(g_esp_cur_slot, EspPoisonCloudSlot)->scale_x += 0;
    }
    {
        EspPoisonCloudSlot *p = F5_PTR_GET(g_esp_cur_slot, EspPoisonCloudSlot);
        s32 v6 = p->scale_y;
        p->scale_y = v6 + v6 / ESP_POISON_GROW_Y_DIV;
    }
}

void esp_cmd_periodic_spark_blink(void) {

    if (F5_PTR_GET(g_esp_cur_slot, EspSparkBlinkSlot)->wall_or_blink != 0) {
        EspSparkBlinkSlot *p;
        F5_PTR_GET(g_esp_cur_slot, EspSparkBlinkSlot)->wall_or_blink--;
        p = F5_PTR_GET(g_esp_cur_slot, EspSparkBlinkSlot);
        if (p->frame_idx == ESP_SPARK_BLINK_END_FRAME) {
            EspKeyframeEntry *kf;
            p->frame_idx = ESP_SPARK_BLINK_LOOP_FRAME;
            p->be_flg = ESP_BE_SPARK_HIDDEN;
            kf = F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspSparkBlinkSlot)->kf_tbl, EspKeyframeEntry) + F5_PTR_GET(g_esp_cur_slot, EspSparkBlinkSlot)->frame_idx;
            F5_PTR_GET(g_esp_cur_slot, EspSparkBlinkSlot)->frame_wait = kf->aux_byte;
        }
    } else {
        F5_PTR_GET(g_esp_cur_slot, EspSparkBlinkSlot)->be_flg = ESP_BE_SPARK_VISIBLE;
        F5_PTR_GET(g_esp_cur_slot, EspSparkBlinkSlot)->wall_or_blink = ((actor_rand_u8() & BYTE_MASK) % ESP_SPARK_BLINK_DELAY_MOD) + ESP_SPARK_BLINK_DELAY_BASE;
    }
}

void esp_cmd_zigzag_drift_update(void) {

    s16 tmp;
    if (F5_PTR_GET(g_esp_cur_slot, EspZigzagUpdateSlot)->sfx_or_flg != 0) {
        if (F5_PTR_GET(g_esp_cur_slot, EspZigzagUpdateSlot)->vel_y < F5_PTR_GET(g_esp_cur_slot, EspZigzagUpdateSlot)->damage_enable) {
            F5_PTR_GET(g_esp_cur_slot, EspZigzagUpdateSlot)->vel_x = (s8)F5_PTR_GET(g_esp_cur_slot, EspZigzagUpdateSlot)->phase_timer * ((u8)(actor_rand_u8() % ESP_ZIGZAG_VX_MOD) + ESP_ZIGZAG_VX_BASE);
            F5_PTR_GET(g_esp_cur_slot, EspZigzagUpdateSlot)->vel_z = (s8)F5_PTR_GET(g_esp_cur_slot, EspZigzagUpdateSlot)->phase_timer * (u8)(actor_rand_u8() % ESP_ZIGZAG_VZ_MOD);
            tmp = (u8)(actor_rand_u8() % ESP_ZIGZAG_VY_MOD) + ESP_ZIGZAG_VY_BASE;
            F5_PTR_GET(g_esp_cur_slot, EspZigzagUpdateSlot)->sfx_or_flg = 0;
            F5_PTR_GET(g_esp_cur_slot, EspZigzagUpdateSlot)->vel_y = tmp;
            F5_PTR_GET(g_esp_cur_slot, EspZigzagUpdateSlot)->damage_enable = -(tmp * 3) / ESP_ZIGZAG_REBOUND_DIV;
            F5_PTR_GET(g_esp_cur_slot, EspZigzagUpdateSlot)->phase_timer = (s8)((s8)F5_PTR_GET(g_esp_cur_slot, EspZigzagUpdateSlot)->phase_timer * -1);
        }
    } else if (F5_PTR_GET(g_esp_cur_slot, EspZigzagUpdateSlot)->vel_y <= 0) {
        F5_PTR_GET(g_esp_cur_slot, EspZigzagUpdateSlot)->sfx_or_flg = 1;
    }
}

void esp_cmd_kill_self(void) {

    EspKillSelfSlot *p = F5_PTR_GET(g_esp_cur_slot, EspKillSelfSlot);
    p->cmd_id = 0;
    p->be_flg = 0;
}

void esp_cmd_zigzag_drift_init(void) {

    EspZigzagInitSlot *p;
    s32 v;

    F5_PTR_GET(g_esp_cur_slot, EspZigzagInitSlot)->vel_x = F5_PTR_GET(g_esp_cur_slot, EspZigzagInitSlot)->u42.b.drift_dir * ((u8)((actor_rand_u8() & BYTE_MASK) % ESP_ZIGZAG_VX_MOD_U) + ESP_ZIGZAG_VX_BASE);
    F5_PTR_GET(g_esp_cur_slot, EspZigzagInitSlot)->vel_z = F5_PTR_GET(g_esp_cur_slot, EspZigzagInitSlot)->u42.b.drift_dir * (u8)((actor_rand_u8() & BYTE_MASK) % ESP_ZIGZAG_VZ_MOD_U);
    v = (u8)((actor_rand_u8() & BYTE_MASK) % ESP_ZIGZAG_VY_MOD_U) + ESP_ZIGZAG_VY_BASE;
    p = F5_PTR_GET(g_esp_cur_slot, EspZigzagInitSlot);
    p->u42.phase_timer = (s8)(p->u42.b.drift_dir * -1);
    p->world_x = p->origin_xy;
    p->world_z = p->origin_z;
    p->vel_y = v;
    p->damage_enable = -(v * 3) / ESP_ZIGZAG_REBOUND_DIV;
}

void esp_cmd_stop_and_set_frame6(void) {

    EspStopFrame6Slot *p1;
    EspStopFrame6Slot *p2;

    *(s32 *)F5_PTR_GET(g_esp_cur_slot, EspStopFrame6Slot) = 0;
    p1 = F5_PTR_GET(g_esp_cur_slot, EspStopFrame6Slot);
    p1->acc_y = 0;
    p1->acc_x = 0;
    p2 = F5_PTR_GET(g_esp_cur_slot, EspStopFrame6Slot);
    p2->frame_idx = 6;
    p2->vel_y = 0;
    p2->vel_x = 0;
    F5_PTR_GET(g_esp_cur_slot, EspStopFrame6Slot)->frame_wait = F5_PTR(EspStopKeyframe, F5_PTR_ADDR(F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspStopFrame6Slot)->kf_tbl, EspStopKeyframe)) + (u32)(F5_PTR_GET(g_esp_cur_slot, EspStopFrame6Slot)->frame_idx << 3))->aux_byte;
    F5_PTR_GET(g_esp_cur_slot, EspStopFrame6Slot)->be_flg &= ESP_BE_STOP_KEEP_MASK;
}

void esp_cmd_clear_horiz_vel(void) {

    EspClearVelSlot *p = F5_PTR_GET(g_esp_cur_slot, EspClearVelSlot);
    p->acc_x = 0;
    p->vel_x = 0;
    p->wall_or_blink = 0;
}

void esp_cmd_spawn_ripple_and_branch(void) {

    F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->cmd_id = ESP_CMD_RIPPLE_BRANCH;
    F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->sub_cmd_id = 0;
    esp_spawn_deferred(F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->base_scale | ESP_SPAWN_RIPPLE, 0, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->world_x);
}

void esp_cmd_flame_pool_damage(void) {

    s32 pool_pos[3];
    EspFlamePoolHitbox hitbox;
    EspFlameDamageSlot *p = F5_PTR_GET(g_esp_cur_slot, EspFlameDamageSlot);

    hitbox = k_esp_flame_pool_hitbox;
    pool_pos[0] = p->world_x;
    pool_pos[1] = p->world_y - ESP_FLAME_POOL_Y_OFF;
    pool_pos[2] = p->world_z;
    if (wpn_check_box_hit_enemies(pool_pos, p->rot_y, &hitbox, ESP_FLAME_POOL_HIT_ARG) != NULL) {
        esp_cmd_stop_flame_pool_hit();
    }
}

void esp_cmd_spawn_blood_burst_a(void) {

    esp_spawn_deferred((F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->on_hit_cmd << ESP_BLOOD_SUB_SHIFT) | ESP_SPAWN_BLOOD_S, (actor_rand_u8() & BYTE_MASK) * ESP_BLOOD_YAW_STEP, F5_PTR(void, F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->owner_mtx_ptr), &F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->ofs_x);
    esp_spawn_deferred(((F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->on_hit_cmd + 1) << ESP_BLOOD_SUB_SHIFT) | ESP_SPAWN_BLOOD_L, (actor_rand_u8() & BYTE_MASK) * ESP_BLOOD_YAW_STEP, F5_PTR(void, F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->owner_mtx_ptr), &F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->ofs_x);
    esp_spawn_deferred(((F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->on_hit_cmd + 2) << ESP_BLOOD_SUB_SHIFT) | ESP_SPAWN_BLOOD_M, (actor_rand_u8() & BYTE_MASK) * ESP_BLOOD_YAW_STEP, F5_PTR(void, F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->owner_mtx_ptr), &F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->ofs_x);
    F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->cmd_id = ESP_CMD_BLOOD_BURST_B;
}

void esp_cmd_spawn_blood_burst_b(void) {

    esp_spawn_deferred(((F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->on_hit_cmd + 3) << ESP_BLOOD_SUB_SHIFT) | ESP_SPAWN_BLOOD_M, (actor_rand_u8() & BYTE_MASK) * ESP_BLOOD_YAW_STEP, F5_PTR(void, F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->owner_mtx_ptr), &F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->ofs_x);
    esp_spawn_deferred(((F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->on_hit_cmd + 4) << ESP_BLOOD_SUB_SHIFT) | ESP_SPAWN_BLOOD_N, (actor_rand_u8() & BYTE_MASK) * ESP_BLOOD_YAW_STEP, F5_PTR(void, F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->owner_mtx_ptr), &F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->ofs_x);
    F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->cmd_id = 0;
}

void esp_cmd_stick_to_floor_frame30(void) {

    EspStickKeyframe *p;

    F5_PTR_GET(g_esp_cur_slot, EspStickFloorSlot)->cmd_id = 0;
    F5_PTR_GET(g_esp_cur_slot, EspStickFloorSlot)->sub_cmd_id = 0;
    F5_PTR_GET(g_esp_cur_slot, EspStickFloorSlot)->world_y = F5_PTR_GET(g_esp_cur_slot, EspStickFloorSlot)->burn_tick;
    F5_PTR_GET(g_esp_cur_slot, EspStickFloorSlot)->frame_idx = ESP_FRAME_STICK_FLOOR;
    p = F5_PTR_GET(F5_PTR_GET(g_esp_cur_slot, EspStickFloorSlot)->kf_tbl, EspStickKeyframe);
    p += F5_PTR_GET(g_esp_cur_slot, EspStickFloorSlot)->frame_idx;
    F5_PTR_GET(g_esp_cur_slot, EspStickFloorSlot)->frame_wait = p->aux_byte;
    F5_PTR_GET(g_esp_cur_slot, EspStickFloorSlot)->be_flg &= ~2;
}

void esp_cmd_shell_bounce_floor(void) {

    EspSfxVec3 v;
    u32 id;

    F5_PTR_GET(g_esp_cur_slot, EspShellBounceSlot)->aux_byte = ESP_SHELL_BOUNCE_NEXT_CMD;
    F5_PTR_GET(g_esp_cur_slot, EspShellBounceSlot)->vel_x = (F5_PTR_GET(g_esp_cur_slot, EspShellBounceSlot)->vel_x * ESP_SHELL_VX_DAMP_PCT) / ESP_PCT_DENOM;
    F5_PTR_GET(g_esp_cur_slot, EspShellBounceSlot)->vel_y = -(F5_PTR_GET(g_esp_cur_slot, EspShellBounceSlot)->vel_y * ESP_SHELL_VY_DAMP_PCT) / ESP_PCT_DENOM;
    F5_PTR_GET(g_esp_cur_slot, EspShellBounceSlot)->vel_z = (actor_rand_u8() & 3) * 3;
    id = (F5_PTR_GET(g_esp_cur_slot, EspShellBounceSlot)->sfx_or_flg << 16) | 1;
    v.vx = F5_PTR_GET(g_esp_cur_slot, EspShellBounceSlot)->world_x;
    v.vy = F5_PTR_GET(g_esp_cur_slot, EspShellBounceSlot)->world_y;
    v.vz = F5_PTR_GET(g_esp_cur_slot, EspShellBounceSlot)->world_z;
    sndmgr_queue_sfx_3d(id, &v);
}

void esp_cmd_shell_bounce_wall(void) {

    s32 sfx_pos[3];
    EspProjFullSlot *p;
    u32 tmp;

    F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->on_wall_cmd = ESP_SHELL_BOUNCE_NEXT_CMD;
    F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->vel_x *= -1;
    F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot)->vel_z = (actor_rand_u8() & 3) * 3;
    p = F5_PTR_GET(g_esp_cur_slot, EspProjFullSlot);
    tmp = (p->sfx_or_flg << 16) | 1;
    sfx_pos[0] = p->world_x;
    sfx_pos[1] = p->world_y;
    sfx_pos[2] = p->world_z;
    sndmgr_queue_sfx_3d(tmp, sfx_pos);
}

void esp_cmd_init_spark_arc(void) {

    F5_PTR_GET(g_esp_cur_slot, EspSparkArcSlot)->vel_y = F5_PTR_GET(g_esp_cur_slot, EspSparkArcSlot)->aux_byte = F5_PTR_GET(g_esp_cur_slot, EspSparkArcSlot)->acc_y = 0;
    F5_PTR_GET(g_esp_cur_slot, EspSparkArcSlot)->cmd_id = ESP_CMD_SPARK_ARC;
    F5_PTR_GET(g_esp_cur_slot, EspSparkArcSlot)->sub_cmd_id = ESP_SUB_SPARK_ARC;
    F5_PTR_GET(g_esp_cur_slot, EspSparkArcSlot)->vel_x = ESP_SPARK_ARC_INIT_VX;
    F5_PTR_GET(g_esp_cur_slot, EspSparkArcSlot)->acc_x = ESP_SPARK_ARC_ACC_BASE - ((actor_rand_u8() & BYTE_MASK) % ESP_SPARK_ARC_ACC_MOD_U);
    F5_PTR_GET(g_esp_cur_slot, EspSparkArcSlot)->phase_timer = (actor_rand_u8() & 7) + ESP_SPARK_ARC_TIMER_BASE;
    F5_PTR_GET(g_esp_cur_slot, EspSparkArcSlot)->sfx_or_flg &= ~1;
}
