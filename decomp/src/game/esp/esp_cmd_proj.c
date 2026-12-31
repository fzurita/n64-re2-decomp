/* game/esp/esp_cmd_proj.c (32 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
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
    u8 spr_id;
    u8 param_1;
    u8 duration;
    u8 flags;
    s16 ofs_x;
    s16 ofs_y;
} EspKeyframeEntry;
typedef struct EspCmdProjSlot {
    Re2RoutineState cmd;
    u16 scale_x;
    u16 scale_y;
    s8 acc_x;
    s8 acc_y;
    s8 acc_z;
    u8 life_cnt;
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u16 phase_step;
    Re2Split32 floor_y;
    Re2I16 be_flg;
    u8 parent_idx;
    s8 sub_phase;
    u8 bank_id;
    u8 owner_id;
    u8 sub_id_flags;
    u8 script_idx;
    u8 frame_wait;
    u8 anim_frame;
    s16 dir_y;
    s16 ofs_x;
    s16 ofs_y;
    s16 ofs_z;
    u16 attr_flags;
    s16 local_x;
    u16 rel_y;
    u16 rel_z;
    u16 blend_mode;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } s;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } pos_xy;
    Re2I16 pos_z;
    u16 base_scale;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } s;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } hit_xy;
    Re2I16 hit_z;
    union {
        s16 phase_timer;
        struct {
            RE2_BE_PAIR(s8 hi_byte, s8 drift_dir);
        } b;
    } u42;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 damage_enable;
    Re2Matrix world_mtx;
    s32 parent_mtx;
    RE2_PTR_CELL(void) keyframe_tbl;
    RE2_PTR_CELL(u8) uv_table;
    RE2_PTR_CELL(void) script_frames;
} EspCmdProjSlot;
typedef struct {
    u8 v[8];
} EspFlamePoolHitbox;
typedef struct {
    s32 vx, vy, vz;
} EspSfxVec3;

extern const EspHitbox8 k_esp_grenade_fly_hitbox;
extern s32 k_gte_identity_mtx;
extern s32 g_sca_query_hit_flags;
extern EspFlamePoolHitbox k_esp_flame_pool_hitbox;

extern void esp_update_world_pos(void);
extern s32 aot_get_water_height_at(s32, s32);
extern void esp_cmd_next_keyframe_rand(void);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern Re2Actor *wpn_check_radius_hit_players(s32 *, s32, s32);
extern void esp_cmd_stop_flame_pool_hit(void);
void esp_cmd_flame_pool_damage(void);

typedef void (*EspCmdDispatchFn)();

extern RE2_PTR_CELL(u8) g_esp_cur_slot;
extern u8 g_esp_slot_pool[];
extern u8 g_game_state[];
extern RE2_FPTR_CELL(EspCmdDispatchFn) k_esp_cmd_dispatch_table[];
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

    h = aot_get_water_height_at(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z);
    if (h != 0) {
        do { if (h < RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y) goto hit_top; } while (0);
    }
    goto do_else;
hit_top:
    {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y += ESP_GRENADE_WATER_Y_OFF;
        esp_spawn_deferred(ESP_SPAWN_WATER_SPLASH, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
        RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit + RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase], EspCmdDispatchFn)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase);
    } return;
do_else:
    {
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->life_cnt--;
    query_pos[0] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
    query_pos[1] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
    query_pos[2] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
    esp_emit_dynamic_light(ESP_LIGHT_FIRE_R, ESP_LIGHT_FIRE_G, ESP_LIGHT_FIRE_B);
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->floor_y = sca_query_floor_ceil_y(query_pos, 2, ESP_FLOOR_QUERY_RANGE, 0) - ESP_FLOOR_Y_MARGIN;
    query_pos[1] += ESP_GRENADE_HIT_Y_UP;
    hit = RE2_PTR_ADDR(wpn_check_box_hit_enemies(query_pos, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &hitbox, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase + ESP_GRENADE_HIT_ARG_BASE));
    query_pos[1] -= ESP_GRENADE_HIT_Y_SPAN;
    hit += RE2_PTR_ADDR(wpn_check_box_hit_enemies(query_pos, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &hitbox, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase + ESP_GRENADE_HIT_ARG_BASE));
    if (hit != 0 || RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->life_cnt == 0) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->be_flg |= ESP_BE_FLAG_HIT;
        ((Re2GameState *)g_game_state)->hit_pos_x = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
        ((Re2GameState *)g_game_state)->hit_pos_y = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
        ((Re2GameState *)g_game_state)->hit_pos_z = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
        RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit + RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase], EspCmdDispatchFn)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase);
    } else if (g_sca_query_hit_flags != 0) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_x -= (s8)RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_x;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y -= (s8)RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_z -= (s8)RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_z;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->ofs_x -= RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_x;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->ofs_y -= RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->ofs_z -= RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_z;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_x -= (s8)RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_x;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y -= (s8)RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_z -= (s8)RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_z;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->ofs_x -= RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_x / 3;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->ofs_y -= RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y / 3;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->ofs_z -= RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_z / 3;
        esp_update_world_pos();
        RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss + RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase], EspCmdDispatchFn)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase);
    }
    }
}

void esp_cmd_init_floor_tracker(void) {

    s32 query_pos[3];
    query_pos[0] = (s32) RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
    query_pos[1] = (s32) RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
    query_pos[2] = (s32) RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->floor_y = sca_query_floor_ceil_y(query_pos, 2, ESP_FLOOR_QUERY_RANGE, 0);
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->life_cnt;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id_1 = 5;
}

void esp_cmd_init_grenade_round(void) {

    s32 pad[6];

    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase = (u8)((Re2GameState *)g_game_state)->player_weapon_id - WPN_GRENADE_EXPL;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id = ESP_CMD_GRENADE_FLY;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id_1 = ESP_SUB_GRENADE_FLY;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->be_flg = ESP_BE_GRENADE_INIT;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->attr_flags |= ESP_DRAW_FLAG_ACTIVE;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame = ESP_FRAME_GRENADE_START;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->frame_wait = RE2_PTR(EspKeyframeEntry, RE2_PTR_ADDR(RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->keyframe_tbl, EspKeyframeEntry)) + (u32)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame << 3))->duration;
    if ((((Re2GameState *)g_game_state)->player_weapon_id & BIT_MASK_5) == WPN_GRENADE_EXPL) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->life_cnt = (actor_rand_u8() % 3U) + ESP_GRENADE_LIFE_EXPL_BASE;
    } else {
        Re2EspWork *p0 = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
        p0->life_cnt = ESP_GRENADE_LIFE_DEFAULT;
        if ((RE2_PTR_ADDR(p0) << 1) & 1U) {
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->life_cnt = (u8)((Re2GameState *)g_game_state)->player_weapon_id;
        }
    }
    esp_cmd_grenade_fly_check();
}

void esp_cmd_expand_width_step(void) {

    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_x = (u16)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_x + ESP_SCALE_EXPAND_STEP);
}

void esp_cmd_fire_flame_lifecycle(void) {

    if (RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->damage_enable != 0) {
        if (RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->floor_y.u.lo >= ESP_FLAME_DAMAGE_TICK_MIN && RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->scale_x > FX_ONE) {
            esp_cmd_flame_pool_damage();
        }
        RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->floor_y.u.lo++;
    }
    switch (RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->sub_phase) {
    case ESP_FLAME_PHASE_KILL:
        {
            EspCmdProjSlot *p = RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot);
            p->cmd.sbytes.routine_0 = 0;
            p->be_flg.s = 0;
        }
        return;
    case ESP_FLAME_PHASE_SHRINK:
        if (RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->u42.phase_timer != 0) {
            RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->u42.phase_timer--;
            RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->scale_x = (RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->scale_x * ESP_FLAME_SHRINK_X_NUM) / ESP_FLAME_SCALE_PCT_DENOM;
            RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->scale_y = (RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->scale_y * ESP_FLAME_SHRINK_Y_NUM) / ESP_FLAME_SCALE_PCT_DENOM;
            return;
        }
        RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->sub_phase = ESP_FLAME_PHASE_KILL;
        return;
    case ESP_FLAME_PHASE_GROW:
        if (RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->u42.phase_timer != 0) {
            RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->u42.phase_timer--;
            RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->scale_x = (RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->scale_x * ESP_FLAME_GROW_X_NUM) / ESP_FLAME_SCALE_PCT_DENOM;
            RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->scale_y = (RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->scale_y * ESP_FLAME_GROW_Y_NUM) / ESP_FLAME_SCALE_PCT_DENOM;
            return;
        }
        RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->sub_phase = ESP_FLAME_PHASE_SHRINK;
        RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->u42.phase_timer = (u8)((u8)actor_rand_u8() % ESP_FLAME_SHRINK_TIMER_MOD_U) + ESP_FLAME_SHRINK_TIMER_BASE;
        return;
    case ESP_FLAME_PHASE_BURN:
        if (RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->u42.phase_timer != 0) {
            RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->u42.phase_timer--;
            return;
        }
        RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->sub_phase = ESP_FLAME_PHASE_GROW;
        RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->u42.phase_timer = (actor_rand_u8() & 7) + ESP_FLAME_GROW_TIMER_BASE;
        return;
    }
}

s32 esp_cmd_kill_on_wall_hit(void) {

    s32 query_pos[3];
    Re2EspWork *hit_slot;
    query_pos[0] = (s32) RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
    query_pos[1] = (s32) RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
    query_pos[2] = (s32) RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
    sca_query_floor_ceil_y(query_pos, 2, ESP_FLOOR_QUERY_RANGE, 0);
    hit_slot = RE2_PTR(Re2EspWork, g_sca_query_hit_flags);
    if (hit_slot != 0) {
        hit_slot = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
        hit_slot->cmd_id = 0;
        hit_slot->be_flg = 0;
    }
    return (s32)RE2_PTR_ADDR(hit_slot);
}

void esp_cmd_emit_smoke_trail(void) {

    u8 smoke_timer;

    smoke_timer = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit;
    if (smoke_timer != 0) {
        if (!(smoke_timer & 1)) {
            if ((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x + RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y + RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z) != 0) {
                esp_spawn_deferred((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale + ESP_SMOKE_SCALE_OFFSET) | ESP_SPAWN_SMOKE_TRAIL, 0, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
            }
        }
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit = (u8)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit - 1);
    }
}

void esp_cmd_spawn_hit_burst_a(void) {

    esp_spawn_deferred(((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale * ESP_HIT_BURST_A_SCALE_NUM) / ESP_PCT_DENOM) | ESP_SPAWN_HIT_BURST_A, 0, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
}

void esp_cmd_spawn_hit_burst_b(void) {

    esp_spawn_deferred(ESP_SPAWN_HIT_BURST_B, 0, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
}

void esp_cmd_rocket_fly_check(void) {

    s32 query_pos[3];
    s16 hitbox[4] = { ESP_ROCKET_HITBOX_X, 0, ESP_ROCKET_HITBOX_W, ESP_ROCKET_HITBOX_H };
    s32 floor_y;

    {
        Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
        if (p->pos_x > ESP_ROCKET_BOUNDS_MAX || p->pos_z > ESP_ROCKET_BOUNDS_MAX) {
            p->cmd_id = 0;
            p->be_flg = 0;
        }
    }
    {
        Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
        if (p->pos_x < -ESP_ROCKET_BOUNDS_MAX || p->pos_z < -ESP_ROCKET_BOUNDS_MAX) {
            p->cmd_id = 0;
            p->be_flg = 0;
        }
    }
    query_pos[0] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
    query_pos[1] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
    query_pos[2] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
    esp_emit_dynamic_light(ESP_LIGHT_FIRE_R, ESP_LIGHT_FIRE_G, ESP_LIGHT_FIRE_B);
    if (wpn_check_box_hit_enemies(query_pos, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, hitbox, ESP_ROCKET_HIT_AIR) != NULL) {
        ((Re2GameState *)g_game_state)->hit_pos_x = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
        ((Re2GameState *)g_game_state)->hit_pos_y = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
        ((Re2GameState *)g_game_state)->hit_pos_z = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
        RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit], EspCmdDispatchFn)();
        return;
    }
    floor_y = sca_query_floor_ceil_y(query_pos, 2, ESP_FLOOR_QUERY_RANGE, 0);
    query_pos[1] = floor_y;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->floor_y = floor_y - ESP_FLOOR_Y_MARGIN;
    if (wpn_check_box_hit_enemies(query_pos, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, hitbox, ESP_ROCKET_HIT_FLOOR) != NULL) {
        RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit], EspCmdDispatchFn)();
        return;
    }
    if (g_sca_query_hit_flags != 0) {
        Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
        p->vel_x -= (s8)p->acc_x;
        p->vel_y -= (s8)p->acc_y;
        p->vel_z -= (s8)p->acc_z;
        p->ofs_x -= p->vel_x;
        p->ofs_y -= p->vel_y;
        p->ofs_z -= p->vel_z;
        p->vel_x -= (s8)p->acc_x;
        p->vel_y -= (s8)p->acc_y;
        p->vel_z -= (s8)p->acc_z;
        p->ofs_x -= (s16)p->vel_x / 3;
        p->ofs_y -= (s16)p->vel_y / 3;
        p->ofs_z -= (s16)p->vel_z / 3;
        esp_update_world_pos();
        RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss], EspCmdDispatchFn)();
    }
}

void esp_cmd_kill_below_water(void) {

    s32 water_y;
    Re2EspWork *p;

    water_y = aot_get_water_height_at(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z);
    if (water_y != 0) {
        p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
        if (water_y < p->pos_y) {
            p->cmd_id = 0;
            p->be_flg = 0;
        }
    }
}

void esp_cmd_add_scale_delta(void) {

    RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->scale_x = (u16)(RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->scale_x + RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->phase_step);
    RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->scale_y = (u16)(RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->scale_y + RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->floor_y.u.hi);
}

void esp_cmd_init_burning_ember(void) {

    Re2Vec vec;

    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->be_flg = ESP_BE_EMBER_INIT;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->attr_flags |= ESP_DRAW_FLAG_ACTIVE;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame = actor_rand_u8() % 3U;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->frame_wait = RE2_PTR(EspKeyframeEntry, RE2_PTR_ADDR(RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->keyframe_tbl, EspKeyframeEntry)) + (u32)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame << 3))->duration;
    vec.vx = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
    vec.vy = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
    vec.vz = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->floor_y = sca_query_floor_ceil_y(&vec, 2, ESP_FLOOR_QUERY_RANGE, 0);
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id = ESP_CMD_EMBER;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id_1 = ESP_SUB_EMBER;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase = ESP_FLAME_PHASE_GROW;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_timer = (u8)(actor_rand_u8() % 3U) + ESP_EMBER_TIMER_BASE;
}

void esp_cmd_ember_bounce_check(void) {

    s32 vec[3];
    s32 h;

    h = aot_get_water_height_at(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z);
    if (h != 0 && h < RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->be_flg = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id = 0;
    }
    if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_x < 0) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_x = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_x = 0;
    }
    vec[0] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
    vec[1] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y - ESP_EMBER_CEIL_CHECK_Y;
    vec[2] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
    h = sca_query_floor_ceil_y(vec, 2, ESP_FLOOR_QUERY_RANGE, 0);
    vec[1] += ESP_EMBER_CEIL_CHECK_Y;
    if (h < vec[1]) {
        RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit], EspCmdDispatchFn)();
        return;
    }
    if (g_sca_query_hit_flags != 0) {
        if (h != RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->floor_y) {
            RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit], EspCmdDispatchFn)();
        } else {
            RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss], EspCmdDispatchFn)();
        }
    }
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->floor_y = h;
}

void esp_cmd_fire_drop_trail(void) {

    Re2Vec vec;
    s16 v;
    u8 idx;

    v = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_x;
    if (v <= 0) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_x = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_x = 0;
    } else if (v >= ESP_FIRE_TRAIL_MIN_VEL) {
        if ((u8)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit % ESP_FIRE_TRAIL_INTERVAL) == 0) {
            idx = esp_spawn_deferred((((s32)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale * 4)) / 5) | ESP_SPAWN_FIRE_POOL, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
            if (idx < INVALID_IDX_U8) {
                ((Re2EspWork *)g_esp_slot_pool)[idx].damage_enable = 1;
            }
        }
    }
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit++;
    vec.vx = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
    vec.vy = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y - ESP_FIRE_TRAIL_FLOOR_OFF;
    vec.vz = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
    sca_query_floor_ceil_y(&vec, 2, ESP_FLOOR_QUERY_RANGE, 0);
    if (g_sca_query_hit_flags != 0) {
        RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss], EspCmdDispatchFn)();
    }
}

void esp_cmd_init_fire_pool_timer(void) {

    esp_cmd_next_keyframe_rand();
    if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_id_flags == 4) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase = ESP_FLAME_PHASE_GROW;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_timer = (actor_rand_u8() & 7) + 2;
    } else {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase = ESP_FLAME_PHASE_BURN;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_timer = ((u8)(actor_rand_u8() & BYTE_MASK) % 6U) * ESP_FIRE_POOL_BURN_STEP + ESP_FIRE_POOL_BURN_BASE;
    }
}

void esp_cmd_spawn_poison_chain(void) {

    if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_timer >= 4) {
        if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase != 0) {
            if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase < 3) {
                u8 id = esp_spawn_deferred(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale | ESP_SPAWN_POISON_CHAIN, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, RE2_PTR(void, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->parent_mtx), &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->local_x);
                if (id < BYTE_MASK_U) {
                    ((Re2EspWork *)g_esp_slot_pool)[id].sub_phase = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase + 1;
                }
            }
        } else {
            u8 id = esp_spawn_deferred(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale | ESP_SPAWN_POISON_CHAIN, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, RE2_PTR(void, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->parent_mtx), &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->local_x);
            if (id < BYTE_MASK_U) {
                ((Re2EspWork *)g_esp_slot_pool)[id].sub_phase = 1;
                ((Re2EspWork *)g_esp_slot_pool)[id].phase_timer = 1;
            }
        }
        esp_cmd_init_floor_tracker();
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id_1 = ESP_SUB_POISON_CHAIN_NEXT;
    } else {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_timer++;
    }
}

void esp_cmd_poison_cloud_hit(void) {

    s32 cloud_pos[3];
    s32 pad[1];
    Re2Actor *hit;
    (void)&pad;

    cloud_pos[0] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
    cloud_pos[1] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
    cloud_pos[2] = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
    hit = wpn_check_radius_hit_players(cloud_pos, ESP_POISON_HIT_RADIUS, ESP_POISON_HIT_DAMAGE);
    if (hit != NULL) {
        if (hit->id < ESP_POISON_ACTOR_PL_MAX) {
            if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_id_flags & 8) {
                ((Re2GameState *)g_game_state)->poison_flg = ESP_PL_POISON_DURATION;
                ((Re2GameState *)g_game_state)->player_poison_tick = ESP_PL_POISON_TICK_INIT;
                ((Re2GameState *)g_game_state)->player_invuln_flg |= ESP_PL_STATUS_POISONED;
            }
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(ESP_POISON_RUMBLE_DUR, ESP_POISON_RUMBLE_START, ESP_POISON_RUMBLE_END, 0);
        } else if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_id_flags & 8) {
            ((Re2GameState *)g_game_state)->partner_poison_flg |= 1;
        }
        RE2_FPTR_GET(k_esp_cmd_dispatch_table[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit], EspCmdDispatchFn)();
        return;
    }
    if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_phase < ESP_POISON_GROW_STEPS) {
        Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
        s32 v4 = p->scale_x;
        p->scale_x = v4 + (v4 * ESP_POISON_GROW_X_NUM) / ESP_FLAME_SCALE_PCT_DENOM;
        p->sub_phase++;
    } else {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->scale_x += 0;
    }
    {
        Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
        s32 v6 = p->scale_y;
        p->scale_y = v6 + v6 / ESP_POISON_GROW_Y_DIV;
    }
}

void esp_cmd_periodic_spark_blink(void) {

    if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss != 0) {
        Re2EspWork *p;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss--;
        p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
        if (p->anim_frame == ESP_SPARK_BLINK_END_FRAME) {
            EspKeyframeEntry *kf;
            p->anim_frame = ESP_SPARK_BLINK_LOOP_FRAME;
            p->be_flg = ESP_BE_SPARK_HIDDEN;
            kf = RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->keyframe_tbl, EspKeyframeEntry) + RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->anim_frame;
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->frame_wait = kf->duration;
        }
    } else {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->be_flg = ESP_BE_SPARK_VISIBLE;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss = ((actor_rand_u8() & BYTE_MASK) % ESP_SPARK_BLINK_DELAY_MOD) + ESP_SPARK_BLINK_DELAY_BASE;
    }
}

void esp_cmd_zigzag_drift_update(void) {

    s16 tmp;
    if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step != 0) {
        if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y < RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->damage_enable) {
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_x = (s8)RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_timer * ((u8)(actor_rand_u8() % ESP_ZIGZAG_VX_MOD) + ESP_ZIGZAG_VX_BASE);
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_z = (s8)RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_timer * (u8)(actor_rand_u8() % ESP_ZIGZAG_VZ_MOD);
            tmp = (u8)(actor_rand_u8() % ESP_ZIGZAG_VY_MOD) + ESP_ZIGZAG_VY_BASE;
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step = 0;
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y = tmp;
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->damage_enable = -(tmp * 3) / ESP_ZIGZAG_REBOUND_DIV;
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_timer = (s8)((s8)RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_timer * -1);
        }
    } else if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y <= 0) {
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step = 1;
    }
}

void esp_cmd_kill_self(void) {

    Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
    p->cmd_id = 0;
    p->be_flg = 0;
}

void esp_cmd_zigzag_drift_init(void) {

    EspCmdProjSlot *p;
    s32 v;

    RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->vel_x = RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->u42.b.drift_dir * ((u8)((actor_rand_u8() & BYTE_MASK) % ESP_ZIGZAG_VX_MOD_U) + ESP_ZIGZAG_VX_BASE);
    RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->vel_z = RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->u42.b.drift_dir * (u8)((actor_rand_u8() & BYTE_MASK) % ESP_ZIGZAG_VZ_MOD_U);
    v = (u8)((actor_rand_u8() & BYTE_MASK) % ESP_ZIGZAG_VY_MOD_U) + ESP_ZIGZAG_VY_BASE;
    p = RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot);
    p->u42.phase_timer = (s8)(p->u42.b.drift_dir * -1);
    p->pos_xy.w = p->hit_xy.w;
    p->pos_z.u = p->hit_z.u;
    p->vel_y = v;
    p->damage_enable = -(v * 3) / ESP_ZIGZAG_REBOUND_DIV;
}

void esp_cmd_stop_and_set_frame6(void) {

    EspCmdProjSlot *p1;
    EspCmdProjSlot *p2;

    *(s32 *)RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot) = 0;
    p1 = RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot);
    p1->acc_y = 0;
    p1->acc_x = 0;
    p2 = RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot);
    p2->anim_frame = 6;
    p2->vel_y = 0;
    p2->vel_x = 0;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->frame_wait = RE2_PTR(EspKeyframeEntry, RE2_PTR_ADDR(RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->keyframe_tbl, EspKeyframeEntry)) + (u32)(RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->anim_frame << 3))->duration;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->be_flg.u &= ESP_BE_STOP_KEEP_MASK;
}

void esp_cmd_clear_horiz_vel(void) {

    Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
    p->acc_x = 0;
    p->vel_x = 0;
    p->sub_cmd_miss = 0;
}

void esp_cmd_spawn_ripple_and_branch(void) {

    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id = ESP_CMD_RIPPLE_BRANCH;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id_1 = 0;
    esp_spawn_deferred(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->base_scale | ESP_SPAWN_RIPPLE, 0, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
}

void esp_cmd_flame_pool_damage(void) {

    s32 pool_pos[3];
    EspFlamePoolHitbox hitbox;
    Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);

    hitbox = k_esp_flame_pool_hitbox;
    pool_pos[0] = p->pos_x;
    pool_pos[1] = p->pos_y - ESP_FLAME_POOL_Y_OFF;
    pool_pos[2] = p->pos_z;
    if (wpn_check_box_hit_enemies(pool_pos, p->dir_y, &hitbox, ESP_FLAME_POOL_HIT_ARG) != NULL) {
        esp_cmd_stop_flame_pool_hit();
    }
}

void esp_cmd_spawn_blood_burst_a(void) {

    esp_spawn_deferred((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit << ESP_BLOOD_SUB_SHIFT) | ESP_SPAWN_BLOOD_S, (actor_rand_u8() & BYTE_MASK) * ESP_BLOOD_YAW_STEP, RE2_PTR(void, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->parent_mtx), &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->local_x);
    esp_spawn_deferred(((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit + 1) << ESP_BLOOD_SUB_SHIFT) | ESP_SPAWN_BLOOD_L, (actor_rand_u8() & BYTE_MASK) * ESP_BLOOD_YAW_STEP, RE2_PTR(void, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->parent_mtx), &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->local_x);
    esp_spawn_deferred(((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit + 2) << ESP_BLOOD_SUB_SHIFT) | ESP_SPAWN_BLOOD_M, (actor_rand_u8() & BYTE_MASK) * ESP_BLOOD_YAW_STEP, RE2_PTR(void, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->parent_mtx), &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->local_x);
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id = ESP_CMD_BLOOD_BURST_B;
}

void esp_cmd_spawn_blood_burst_b(void) {

    esp_spawn_deferred(((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit + 3) << ESP_BLOOD_SUB_SHIFT) | ESP_SPAWN_BLOOD_M, (actor_rand_u8() & BYTE_MASK) * ESP_BLOOD_YAW_STEP, RE2_PTR(void, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->parent_mtx), &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->local_x);
    esp_spawn_deferred(((RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit + 4) << ESP_BLOOD_SUB_SHIFT) | ESP_SPAWN_BLOOD_N, (actor_rand_u8() & BYTE_MASK) * ESP_BLOOD_YAW_STEP, RE2_PTR(void, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->parent_mtx), &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->local_x);
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id = 0;
}

void esp_cmd_stick_to_floor_frame30(void) {

    EspKeyframeEntry *p;

    RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->cmd.sbytes.routine_0 = 0;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->cmd.sbytes.routine_1 = 0;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->pos_xy.u.lo = RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->floor_y.u.lo;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->anim_frame = ESP_FRAME_STICK_FLOOR;
    p = RE2_PTR_GET(RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->keyframe_tbl, EspKeyframeEntry);
    p += RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->anim_frame;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->frame_wait = p->duration;
    RE2_PTR_GET(g_esp_cur_slot, EspCmdProjSlot)->be_flg.u &= ~2;
}

void esp_cmd_shell_bounce_floor(void) {

    EspSfxVec3 v;
    u32 id;

    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit = ESP_SHELL_BOUNCE_NEXT_CMD;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_x = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_x * ESP_SHELL_VX_DAMP_PCT) / ESP_PCT_DENOM;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y = -(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y * ESP_SHELL_VY_DAMP_PCT) / ESP_PCT_DENOM;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_z = (actor_rand_u8() & 3) * 3;
    id = (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step << 16) | 1;
    v.vx = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
    v.vy = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
    v.vz = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
    sndmgr_queue_sfx_3d(id, &v);
}

void esp_cmd_shell_bounce_wall(void) {

    s32 sfx_pos[3];
    Re2EspWork *p;
    u32 tmp;

    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_miss = ESP_SHELL_BOUNCE_NEXT_CMD;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_x *= -1;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_z = (actor_rand_u8() & 3) * 3;
    p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
    tmp = (p->phase_step << 16) | 1;
    sfx_pos[0] = p->pos_x;
    sfx_pos[1] = p->pos_y;
    sfx_pos[2] = p->pos_z;
    sndmgr_queue_sfx_3d(tmp, sfx_pos);
}

void esp_cmd_init_spark_arc(void) {

    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_y = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_cmd_hit = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_y = 0;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id = ESP_CMD_SPARK_ARC;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id_1 = ESP_SUB_SPARK_ARC;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->vel_x = ESP_SPARK_ARC_INIT_VX;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->acc_x = ESP_SPARK_ARC_ACC_BASE - ((actor_rand_u8() & BYTE_MASK) % ESP_SPARK_ARC_ACC_MOD_U);
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_timer = (actor_rand_u8() & 7) + ESP_SPARK_ARC_TIMER_BASE;
    RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step &= ~1;
}
