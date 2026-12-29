/* game/weapons/wpn_auto_fire.c (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define WPN_ID_MASK                     0xFFF
#define WPN_ANIM_CMD_BASE               0x700
#define WPN_ANIM_STEP_FLAG              0x200
#define WPN_HIT_CONE_ROW_STRIDE         0x18
#define WPN_RUMBLE_RAMP_DURATION        10
#define WPN_RUMBLE_LARGE_POWER          0xFA
#define WPN_MUZZLE_TIMER_INIT           9

#define WPN_BTN_TURN_RIGHT              0x02
#define WPN_BTN_TURN_LEFT               0x08
#define WPN_BTN_AIM_UP                  0x10
#define WPN_BTN_AIM_DOWN                0x20
#define WPN_BTN_AIM_VERT                0x30
#define WPN_BTN_FIRE                    0x40
#define WPN_BTN_AIM                     0x100

#define WPN_STATE_AIM_READY             0x100
#define WPN_STATE_RESUME_FIRE           0x201
#define WPN_STATE_AIM_RELEASE           0x300
#define WPN_STATE_RELOAD                0x400

#define WPN_PITCH_FLAG_UP               0x8000
#define WPN_PITCH_FLAG_LEVEL            0x4000
#define WPN_PITCH_FLAG_DOWN             0x2000
#define WPN_PITCH_FLAGS_KEEP_MASK       0x1FFF
#define WPN_PITCH_FLAG_MAG_CLEAR_MASK   0xFFFE

#define WPN_SFX_DRY_FIRE                0x01010001
#define WPN_SFX_FLAME_PITCH_CHANGE      0x010D0001
#define WPN_SFX_RELOAD_BASE             0x01000001

#define WPN_AUTO_TURN_SPEED             0x20
#define WPN_SPARK_TURN_SPEED            8
#define WPN_ANIM_CMD_AUTO_RELOAD        0x13000700
#define WPN_ANIM_EVT_SFX_ID_MASK        0xF0000
#define WPN_ANIM_EVT_SFX                0x100000
#define WPN_ANIM_EVT_EJECT_MAG          0x200000
#define WPN_ANIM_EVT_RELOAD_AMMO        0x400000

#define WPN_ANIM_CMD_SPARK_CHARGE       0x0A000700
#define WPN_ANIM_CMD_SPARK_DISCHARGE    0x0B000000
#define WPN_HIT_FLAG_SPARK_PROBE        0x8000
#define WPN_SPARK_MUZZLE_OFS_X          0x82
#define WPN_SPARK_MUZZLE_OFS_Y_CHARGE   0x514
#define WPN_SPARK_MUZZLE_OFS_Y_ARC      0x6B8
#define WPN_SPARK_MUZZLE_PART_OFS       0x1060
#define WPN_SPARK_ESP_MUZZLE            0x01281800
#define WPN_SPARK_ESP_MISS_ARC          0x06031000
#define WPN_SPARK_ESP_HIT_ARC           0x06021000
#define WPN_EVENT_FLAG_SPARK_LOCK       0x80

typedef enum WpnAutoFireStep {
    WPN_AUTO_FIRE_START      = 0,
    WPN_AUTO_FIRE_RESET_CONE = 1,
    WPN_AUTO_FIRE_LOOP       = 2,
    WPN_AUTO_FIRE_STOP_INIT  = 3,
    WPN_AUTO_FIRE_STOP_ANIM  = 4,
    WPN_AUTO_FIRE_DONE       = 5
} WpnAutoFireStep;

typedef enum WpnSparkFireStep {
    WPN_SPARK_FIRE_START     = 0,
    WPN_SPARK_FIRE_CHARGE    = 1,
    WPN_SPARK_FIRE_DISCHARGE = 2
} WpnSparkFireStep;

typedef struct {
    s16 a[5];
} Arr5S16;
typedef struct {
    u8 a, b, c, d, e, f;
} Ent6;
typedef struct {
    u8 pad_0[0x14E0];
    s32 aim_part_mtx;
} WpnAutoPartMtx;
typedef struct {
    u32 status_flags;
    u8 pad_4[2];
    union {
        u16 routine_pair;
        struct {
            u8 routine_2;
            u8 routine_3;
        } b;
    } u6;
    u8 pad_8[0x20];
    u8 pos_buf[0x3E];
    u16 rot_y;
    u8 pad_68[0x140];
    s16 water_level_y;
    u16 equip_wpn_id;
    u8 pad_1AC[0x3C];
    union {
        s32 w;
        struct {
            u8 anim_id;
            u8 anim_frame;
            s8 anim_flags;
            u8 anim_sub;
        } b;
    } u1E8;
    u8 pad_1EC[4];
    u16 aim_pitch_flags;
    u8 pad_1F2[0x15];
    s8 muzzle_timer;
    u8 pad_208[0x0C];
    F5_PTR_CELL(s32) anim_event_ptr;
    u8 pad_218[0x1C];
    F5_PTR_CELL(WpnAutoPartMtx) parts_ptr;
    u8 pad_238[0x26];
    s16 ground_y;
} WpnAutoPlayerWork;
typedef struct {
    u8 pad_0[0x18210];
    s8 stick_x;
    s8 stick_y;
    u8 pad_18212[0x56];
    s32 pad_trigger;
    u8 pad_1826C[0x19A7A - 0x1826C];
    u16 combat_flags;
} WpnAutoGameState;
typedef struct {
    u8 pad0[0x18210];
    s8 stick_x;
    u8 pad18211[0x184B];
    s32 event_flags;
    u8 pad19A60[0x1A];
    u16 combat_flags;
} WpnSparkGameState;
typedef struct {
    u8 pad0[6];
    s16 routine_pair;
    u8 pad08[0x5E];
    s16 rot_y;
    u8 pad68[0x140];
    s16 water_level_y;
    u16 equip_wpn_id;
    u8 pad1AC[0x34];
    s32 move_speed_x;
    s16 move_speed_z;
    u8 pad1E6[2];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_ctrl;
    u8 pad1EC[0x48];
    s32 parts_ptr;
    u8 pad238[0x26];
    s16 ground_y;
    u8 pad260[0x14];
    s32 hit_result;
} WpnSparkPlayerWork;
typedef struct {
    u8 aim_start_frame;
    u8 aim_hold_frame;
    u8 fire_end_frame;
} WpnAimFrameParam;
typedef struct {
    s32 a;
    s32 b;
} Ent8;
typedef struct {
    s8 v[3];
} Arr3;

typedef s32 (*WpnAutoDispatchFn)();

extern Arr5S16 k_wpn_auto_fire_anim_ids;
extern Arr5S16 k_wpn_auto_hold_anim_ids;
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern s8 k_analog_stick_deadzone_pos_y;
extern s8 k_analog_stick_deadzone_neg_y;
extern Ent6 k_wpn_fire_rumble_params[];
extern u8 k_wpn_aim_pitch_to_cone_idx[];
typedef void (*k_wpn_fire_end_handler_table_PcFn)(WpnAutoPlayerWork *);
extern F5_FPTR_CELL(k_wpn_fire_end_handler_table_PcFn) k_wpn_fire_end_handler_table[];
extern F5_FPTR_CELL(WpnAutoDispatchFn) k_wpn_sparkshot_state_table[];
extern Arr3 k_wpn_sparkshot_stage_delays;
extern WpnAimFrameParam g_wpn_aim_frame_params[];
extern F5_FPTR_CELL(WpnAutoDispatchFn) k_wpn_burst_state_table[];
extern u8 g_game_state[];
extern u8 k_wpn_hit_cone_params[];
typedef void (*k_wpn_fire_fx_handler_table_PcFn)(void *);
extern F5_FPTR_CELL(k_wpn_fire_fx_handler_table_PcFn) k_wpn_fire_fx_handler_table[];

extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, u8, s32);
extern void wpn_update_aim_elevation(WpnAutoPlayerWork *, s32, s32);
extern void wpn_reset_hit_seq(void *, void *);
extern s32 wpn_check_hit_enemies(void *, s32, void *);
extern void wpn_spawn_water_splash_ring(void *);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern s32 statmenu_consume_weapon_ammo(s32, s32);
extern s32 statmenu_has_weapon_ammo(s32);
extern u8 statmenu_can_reload_equipped(void);
extern void wpn_eject_magazine_part(void *);
extern void statmenu_reload_equipped_weapon(void);
extern void actor_apply_local_vel_xz(WpnSparkPlayerWork *, s32);
extern void actor_extract_anim_root_delta(WpnSparkPlayerWork *, void *, void *, s32);
extern s32 esp_spawn_basic(u32, s32, void *, void *);
extern void wpn_trigger_fire_rumble(WpnSparkPlayerWork *);

void wpn_action_fire_auto(WpnAutoPlayerWork *pl, s32 anim_data, s32 skel_data, s32 input_mask) {
    Arr5S16 fire_anim_ids = k_wpn_auto_fire_anim_ids;
    Arr5S16 hold_anim_ids = k_wpn_auto_hold_anim_ids;
    u32 s3;

    wpn_update_aim_elevation(pl, F5_PTR_GET(pl->parts_ptr, WpnAutoPartMtx)->aim_part_mtx, pl->equip_wpn_id & WPN_ID_MASK);
    s3 = pl->status_flags >> 29;
    switch (pl->u6.b.routine_3) {
    case WPN_AUTO_FIRE_START:
        pl->u1E8.w = (fire_anim_ids.a[pl->aim_pitch_flags >> 13] << 24) + WPN_ANIM_CMD_BASE;
        F5_FPTR_GET(k_wpn_fire_fx_handler_table[(pl->equip_wpn_id & WPN_ID_MASK) - 1], k_wpn_fire_fx_handler_table_PcFn)(pl);
        pad_rumble_add_ramp(WPN_RUMBLE_RAMP_DURATION, 0, k_wpn_fire_rumble_params[(pl->equip_wpn_id & WPN_ID_MASK) - 2].c, 0);
    case WPN_AUTO_FIRE_RESET_CONE: {
        u8 v = (u8)fire_anim_ids.a[pl->aim_pitch_flags >> 13];
        pl->u1E8.b.anim_flags = 7;
        pl->u1E8.b.anim_id = v;
        wpn_reset_hit_seq(pl, k_wpn_hit_cone_params + (pl->equip_wpn_id & WPN_ID_MASK) * WPN_HIT_CONE_ROW_STRIDE + k_wpn_aim_pitch_to_cone_idx[s3] * 8);
        pl->u6.b.routine_3 = WPN_AUTO_FIRE_LOOP;
        pl->muzzle_timer = WPN_MUZZLE_TIMER_INIT;
    }
    case WPN_AUTO_FIRE_LOOP: {
        s32 id = pl->equip_wpn_id & WPN_ID_MASK;
        if (id == WPN_SMG) {
            if ((u8)(pl->u1E8.b.anim_frame % 3) == 0 && statmenu_consume_weapon_ammo(WPN_SMG, 0) == 0) {
                pl->u6.b.routine_3 = WPN_AUTO_FIRE_STOP_INIT;
                return;
            }
        } else {
            if (statmenu_consume_weapon_ammo(id, 0) == 0) {
                pl->u6.b.routine_3 = WPN_AUTO_FIRE_STOP_INIT;
                return;
            }
        }
        {
            s32 w;
            s32 sy;
            ((WpnAutoGameState *)g_game_state)->combat_flags |= 1;
            w = pl->equip_wpn_id & WPN_ID_MASK;
            wpn_check_hit_enemies(pl, ((w - 1) << 16) | (u8)s3, k_wpn_hit_cone_params + w * WPN_HIT_CONE_ROW_STRIDE + k_wpn_aim_pitch_to_cone_idx[(u8)s3] * 8);
            skelanim_step_euler_keyframe(pl, F5_PTR(void, anim_data), F5_PTR(void, skel_data), WPN_ANIM_STEP_FLAG);
            F5_FPTR_GET(k_wpn_fire_end_handler_table[(pl->equip_wpn_id & WPN_ID_MASK) - 1], k_wpn_fire_end_handler_table_PcFn)(pl);
            if (!(input_mask & WPN_BTN_AIM)) {
                pl->u6.routine_pair = WPN_STATE_AIM_RELEASE;
                return;
            }
            sy = ((WpnAutoGameState *)g_game_state)->stick_y;
            if ((input_mask & WPN_BTN_AIM_UP) || (k_analog_stick_deadzone_pos_y < sy)) {
                if (!(pl->aim_pitch_flags & WPN_PITCH_FLAG_UP)) {
                    pl->u6.b.routine_3 = WPN_AUTO_FIRE_RESET_CONE;
                    pl->aim_pitch_flags = (pl->aim_pitch_flags & WPN_PITCH_FLAGS_KEEP_MASK) | WPN_PITCH_FLAG_UP;
                    if ((pl->equip_wpn_id & WPN_ID_MASK) == WPN_FLAMETHROWER) {
                        sndmgr_queue_sfx_3d(WPN_SFX_FLAME_PITCH_CHANGE, pl->pos_buf);
                        pad_rumble_add_small(4, 0);
                        pad_rumble_add_large(5, WPN_RUMBLE_LARGE_POWER, 0);
                    }
                    return;
                }
            }
            if ((input_mask & WPN_BTN_AIM_DOWN) || (sy < k_analog_stick_deadzone_neg_y)) {
                if (!(pl->aim_pitch_flags & WPN_PITCH_FLAG_DOWN)) {
                    pl->u6.b.routine_3 = WPN_AUTO_FIRE_RESET_CONE;
                    pl->aim_pitch_flags = (pl->aim_pitch_flags & WPN_PITCH_FLAGS_KEEP_MASK) | WPN_PITCH_FLAG_DOWN;
                    if ((pl->equip_wpn_id & WPN_ID_MASK) == WPN_FLAMETHROWER) {
                        sndmgr_queue_sfx_3d(WPN_SFX_FLAME_PITCH_CHANGE, pl->pos_buf);
                        pad_rumble_add_small(4, 0);
                        pad_rumble_add_large(5, WPN_RUMBLE_LARGE_POWER, 0);
                    }
                    return;
                }
            }
            if (!(input_mask & WPN_BTN_AIM_VERT) && k_analog_stick_deadzone_pos_y >= sy && sy >= k_analog_stick_deadzone_neg_y && !(pl->aim_pitch_flags & WPN_PITCH_FLAG_LEVEL)) {
                pl->u6.b.routine_3 = WPN_AUTO_FIRE_RESET_CONE;
                pl->aim_pitch_flags = (pl->aim_pitch_flags & WPN_PITCH_FLAGS_KEEP_MASK) | WPN_PITCH_FLAG_LEVEL;
                if ((pl->equip_wpn_id & WPN_ID_MASK) == WPN_FLAMETHROWER) {
                    sndmgr_queue_sfx_3d(WPN_SFX_FLAME_PITCH_CHANGE, pl->pos_buf);
                }
                return;
            }
            if (!(input_mask & WPN_BTN_FIRE)) {
                pl->u6.b.routine_3 = WPN_AUTO_FIRE_STOP_INIT;
                return;
            }
            if (pl->water_level_y != 0 && pl->water_level_y < pl->ground_y && !(pl->u1E8.b.anim_frame & 3)) {
                wpn_spawn_water_splash_ring(pl);
            }
            break;
        }
    }
    case WPN_AUTO_FIRE_STOP_INIT:
        pl->u1E8.w = (hold_anim_ids.a[pl->aim_pitch_flags >> 13] << 24) + WPN_ANIM_CMD_BASE;
        pl->u6.b.routine_3 = WPN_AUTO_FIRE_STOP_ANIM;
    case WPN_AUTO_FIRE_STOP_ANIM:
        pl->u6.b.routine_3 += skelanim_step_euler_keyframe(pl, F5_PTR(void, anim_data), F5_PTR(void, skel_data), WPN_ANIM_STEP_FLAG);
        if (input_mask & WPN_BTN_FIRE) {
            if (statmenu_has_weapon_ammo(pl->equip_wpn_id & WPN_ID_MASK) != 0) {
                pl->u6.routine_pair = WPN_STATE_RESUME_FIRE;
                return;
            }
            if (((WpnAutoGameState *)g_game_state)->pad_trigger & WPN_BTN_FIRE) {
                if (statmenu_can_reload_equipped() != 0) {
                    pl->u6.routine_pair = WPN_STATE_RELOAD;
                } else {
                    sndmgr_queue_sfx_3d(WPN_SFX_DRY_FIRE, pl->pos_buf);
                }
            }
        }
        break;
    case WPN_AUTO_FIRE_DONE:
        pl->u6.routine_pair = WPN_STATE_AIM_READY;
        break;
    }

    {
        s32 sx = ((WpnAutoGameState *)g_game_state)->stick_x;
        if ((input_mask & WPN_BTN_TURN_LEFT) || (sx < k_analog_stick_deadzone_neg_x)) {
            pl->rot_y -= WPN_AUTO_TURN_SPEED;
        }
        if ((input_mask & WPN_BTN_TURN_RIGHT) || (k_analog_stick_deadzone_pos_x < sx)) {
            pl->rot_y += WPN_AUTO_TURN_SPEED;
        }
    }
}

void wpn_action_reload_auto(WpnAutoPlayerWork *pl, s32 anim_data, s32 skel_data) {
    s32 anim_event;

    if (pl->u6.b.routine_3 == 0) {
        pl->u6.b.routine_3 = 1U;
        pl->u1E8.w = WPN_ANIM_CMD_AUTO_RELOAD;
    }
    if (skelanim_step_euler_keyframe(pl, F5_PTR(void, anim_data), F5_PTR(void, skel_data), WPN_ANIM_STEP_FLAG) != 0) {
        pl->u6.routine_pair = WPN_STATE_AIM_READY;
    }
    anim_event = *F5_PTR_GET(pl->anim_event_ptr, s32);
    if (anim_event & WPN_ANIM_EVT_SFX) {
        sndmgr_queue_sfx_3d((anim_event & WPN_ANIM_EVT_SFX_ID_MASK) | WPN_SFX_RELOAD_BASE, pl->pos_buf);
    }
    if ((*F5_PTR_GET(pl->anim_event_ptr, s32) & WPN_ANIM_EVT_EJECT_MAG) && (pl->aim_pitch_flags & 1)) {
        wpn_eject_magazine_part(pl);
        pl->aim_pitch_flags = (u16)(pl->aim_pitch_flags & WPN_PITCH_FLAG_MAG_CLEAR_MASK);
    }
    if (*F5_PTR_GET(pl->anim_event_ptr, s32) & WPN_ANIM_EVT_RELOAD_AMMO) {
        statmenu_reload_equipped_weapon();
        pl->aim_pitch_flags = (u16)(pl->aim_pitch_flags | 1);
    }
}

void wpn_dispatch_sparkshot_state(WpnAutoPlayerWork *pl) {
    F5_FPTR_GET(k_wpn_sparkshot_state_table[pl->u6.b.routine_2], WpnAutoDispatchFn)();
}

void wpn_action_fire_sparkshot(WpnSparkPlayerWork *p, s32 anim_data, s32 skel_data, s32 input_mask) {
    s16 muzzle_ofs[3];
    Arr3 stage_delays = k_wpn_sparkshot_stage_delays;
    u8 st = ((u8 *)p)[7];
    s32 stick;

    switch (st) {
    case WPN_SPARK_FIRE_START:
        {
            u8 i;
            ((u8 *)p)[7] = WPN_SPARK_FIRE_CHARGE;
            p->anim_ctrl.w = WPN_ANIM_CMD_SPARK_CHARGE;
            ((WpnSparkGameState *)g_game_state)->combat_flags |= 1;
            F5_FPTR_GET(k_wpn_fire_fx_handler_table[(p->equip_wpn_id & WPN_ID_MASK) - 1], k_wpn_fire_fx_handler_table_PcFn)(p);
            i = 2;
            do {
                u8 idx = stage_delays.v[i];
                s32 off = (p->equip_wpn_id & WPN_ID_MASK) * WPN_HIT_CONE_ROW_STRIDE;
                u32 base = F5_PTR_ADDR(&((Ent8 *)k_wpn_hit_cone_params)[k_wpn_aim_pitch_to_cone_idx[idx]]);
                void *ptr = F5_PTR(void, off + base);
                wpn_reset_hit_seq(p, ptr);
                p->hit_result = wpn_check_hit_enemies(p, (((p->equip_wpn_id & WPN_ID_MASK) - 1) << 16) | idx | WPN_HIT_FLAG_SPARK_PROBE, ptr);
                if (p->hit_result != 0) {
                    break;
                }
            } while (--i != 0);
            statmenu_consume_weapon_ammo(p->equip_wpn_id & WPN_ID_MASK, 0);
        }
        /* fallthrough */
    case WPN_SPARK_FIRE_CHARGE:
        if (skelanim_step_euler_keyframe(p, F5_PTR(void, anim_data), F5_PTR(void, skel_data), WPN_ANIM_STEP_FLAG) != 0) {
            p->routine_pair = WPN_STATE_AIM_READY;
        }
        if (p->anim_ctrl.b.b1 == 4 && p->hit_result != 0) {
            ((u8 *)p)[7] = WPN_SPARK_FIRE_DISCHARGE;
            p->anim_ctrl.w = WPN_ANIM_CMD_SPARK_DISCHARGE;
            statmenu_consume_weapon_ammo(p->equip_wpn_id & WPN_ID_MASK, 1);
            wpn_trigger_fire_rumble(p);
        }
        if (p->anim_ctrl.b.b1 == 1) {
            s32 m = p->parts_ptr;
            muzzle_ofs[0] = WPN_SPARK_MUZZLE_OFS_X;
            muzzle_ofs[1] = WPN_SPARK_MUZZLE_OFS_Y_CHARGE;
            muzzle_ofs[2] = 0;
            esp_spawn_basic(WPN_SPARK_ESP_MUZZLE, 0, F5_PTR(void, m + WPN_SPARK_MUZZLE_PART_OFS), muzzle_ofs);
            if (p->anim_ctrl.b.b1 == 1 && p->hit_result == 0) {
                m = p->parts_ptr;
                muzzle_ofs[0] = WPN_SPARK_MUZZLE_OFS_X;
                muzzle_ofs[1] = WPN_SPARK_MUZZLE_OFS_Y_ARC;
                muzzle_ofs[2] = 0;
                esp_spawn_basic(WPN_SPARK_ESP_MISS_ARC, p->rot_y, F5_PTR(void, m + WPN_SPARK_MUZZLE_PART_OFS), muzzle_ofs);
            }
        }
        if (p->water_level_y != 0 && p->water_level_y < p->ground_y) {
            if (p->anim_ctrl.b.b1 < 6 && (p->anim_ctrl.b.b1 & 1)) {
                wpn_spawn_water_splash_ring(p);
            }
        }
        break;
    case WPN_SPARK_FIRE_DISCHARGE:
        actor_extract_anim_root_delta(p, F5_PTR(void, anim_data), F5_PTR(void, skel_data), 0);
        if (skelanim_step_euler_keyframe(p, F5_PTR(void, anim_data), F5_PTR(void, skel_data), WPN_ANIM_STEP_FLAG) != 0) {
            p->routine_pair = WPN_STATE_AIM_READY;
            p->move_speed_x = 0;
            p->move_speed_z = 0;
        }
        actor_apply_local_vel_xz(p, 0);
        if (p->water_level_y != 0 && p->water_level_y < p->ground_y) {
            if (p->anim_ctrl.b.b1 < 6 && (p->anim_ctrl.b.b1 & 1)) {
                wpn_spawn_water_splash_ring(p);
            }
        }
        if (p->anim_ctrl.b.b1 == 1) {
            s32 m = p->parts_ptr;
            muzzle_ofs[0] = WPN_SPARK_MUZZLE_OFS_X;
            muzzle_ofs[1] = WPN_SPARK_MUZZLE_OFS_Y_ARC;
            muzzle_ofs[2] = 0;
            esp_spawn_basic(WPN_SPARK_ESP_HIT_ARC, p->rot_y, F5_PTR(void, m + WPN_SPARK_MUZZLE_PART_OFS), muzzle_ofs);
        }
        ((WpnSparkGameState *)g_game_state)->event_flags &= ~WPN_EVENT_FLAG_SPARK_LOCK;
        break;
    }
    stick = ((WpnSparkGameState *)g_game_state)->stick_x;
    if ((input_mask & WPN_BTN_TURN_LEFT) || (stick < k_analog_stick_deadzone_neg_x)) {
        p->rot_y -= WPN_SPARK_TURN_SPEED;
    }
    if ((input_mask & WPN_BTN_TURN_RIGHT) || (k_analog_stick_deadzone_pos_x < stick)) {
        p->rot_y += WPN_SPARK_TURN_SPEED;
    }
    if (!(input_mask & WPN_BTN_AIM)) {
        if ((g_wpn_aim_frame_params[(p->equip_wpn_id & WPN_ID_MASK) - 1].fire_end_frame & BIT_MASK_7) < p->anim_ctrl.b.b1) {
            p->routine_pair = WPN_STATE_AIM_READY;
        }
    }
}

void wpn_dispatch_burst_state(WpnAutoPlayerWork *pl) {
    F5_FPTR_GET(k_wpn_burst_state_table[pl->u6.b.routine_2], WpnAutoDispatchFn)();
}
