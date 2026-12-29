/* game/weapons/wpn_auto_fire.c (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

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
    s32 *anim_event_ptr;
    u8 pad_218[0x1C];
    WpnAutoPartMtx *parts_ptr;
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
extern void (*k_wpn_fire_end_handler_table[])(WpnAutoPlayerWork *);
extern WpnAutoDispatchFn k_wpn_sparkshot_state_table[];
extern Arr3 k_wpn_sparkshot_stage_delays;
extern WpnAimFrameParam g_wpn_aim_frame_params[];
extern WpnAutoDispatchFn k_wpn_burst_state_table[];
extern u8 g_game_state[];
extern u8 k_wpn_hit_cone_params[];
extern void (*k_wpn_fire_fx_handler_table[])(void *);

extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, u8, s32);
extern void wpn_update_aim_elevation(WpnAutoPlayerWork *, s32, s32);
extern void wpn_reset_hit_seq(void *, void *);
extern s32 wpn_check_hit_enemies(void *, s32, void *);
extern void wpn_spawn_water_splash_ring(void *);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern s32 statmenu_consume_weapon_ammo(s32, s32);
extern s32 statmenu_has_weapon_ammo(s32);
extern u8 statmenu_can_reload_equipped(void);
extern s32 wpn_eject_magazine_part();
extern s32 statmenu_reload_equipped_weapon();
extern void actor_apply_local_vel_xz(WpnSparkPlayerWork *, s32);
extern void actor_extract_anim_root_delta(WpnSparkPlayerWork *, s32, s32, s32);
extern void esp_spawn_basic(s32, s32, s32, s16 *);
extern void wpn_trigger_fire_rumble(WpnSparkPlayerWork *);

void wpn_action_fire_auto(WpnAutoPlayerWork *pl, s32 anim_data, s32 skel_data, s32 input_mask) {
    Arr5S16 fire_anim_ids = k_wpn_auto_fire_anim_ids;
    Arr5S16 hold_anim_ids = k_wpn_auto_hold_anim_ids;
    u32 s3;

    wpn_update_aim_elevation(pl, pl->parts_ptr->aim_part_mtx, pl->equip_wpn_id & 0xFFF);
    s3 = pl->status_flags >> 29;
    switch (pl->u6.b.routine_3) {
    case WPN_AUTO_FIRE_START:
        pl->u1E8.w = (fire_anim_ids.a[pl->aim_pitch_flags >> 13] << 24) + 0x700;
        k_wpn_fire_fx_handler_table[(pl->equip_wpn_id & 0xFFF) - 1](pl);
        pad_rumble_add_ramp(0xA, 0, k_wpn_fire_rumble_params[(pl->equip_wpn_id & 0xFFF) - 2].c, 0);
    case WPN_AUTO_FIRE_RESET_CONE: {
        u8 v = (u8)fire_anim_ids.a[pl->aim_pitch_flags >> 13];
        pl->u1E8.b.anim_flags = 7;
        pl->u1E8.b.anim_id = v;
        wpn_reset_hit_seq(pl, k_wpn_hit_cone_params + (pl->equip_wpn_id & 0xFFF) * 0x18 + k_wpn_aim_pitch_to_cone_idx[s3] * 8);
        pl->u6.b.routine_3 = 2;
        pl->muzzle_timer = 9;
    }
    case WPN_AUTO_FIRE_LOOP: {
        s32 id = pl->equip_wpn_id & 0xFFF;
        if (id == 0xF) {
            if ((u8)(pl->u1E8.b.anim_frame % 3) == 0 && statmenu_consume_weapon_ammo(0xF, 0) == 0) {
                pl->u6.b.routine_3 = 3;
                return;
            }
        } else {
            if (statmenu_consume_weapon_ammo(id, 0) == 0) {
                pl->u6.b.routine_3 = 3;
                return;
            }
        }
        {
            s32 w;
            s32 sy;
            ((WpnAutoGameState *)g_game_state)->combat_flags |= 1;
            w = pl->equip_wpn_id & 0xFFF;
            wpn_check_hit_enemies(pl, ((w - 1) << 16) | (u8)s3, k_wpn_hit_cone_params + w * 0x18 + k_wpn_aim_pitch_to_cone_idx[(u8)s3] * 8);
            skelanim_step_euler_keyframe(pl, anim_data, skel_data, 0x200);
            k_wpn_fire_end_handler_table[(pl->equip_wpn_id & 0xFFF) - 1](pl);
            if (!(input_mask & 0x100)) {
                pl->u6.routine_pair = 0x300;
                return;
            }
            sy = ((WpnAutoGameState *)g_game_state)->stick_y;
            if ((input_mask & 0x10) || (k_analog_stick_deadzone_pos_y < sy)) {
                if (!(pl->aim_pitch_flags & 0x8000)) {
                    pl->u6.b.routine_3 = 1;
                    pl->aim_pitch_flags = (pl->aim_pitch_flags & 0x1FFF) | 0x8000;
                    if ((pl->equip_wpn_id & 0xFFF) == 0x10) {
                        sndmgr_queue_sfx_3d(0x010D0001, pl->pos_buf);
                        pad_rumble_add_small(4, 0);
                        pad_rumble_add_large(5, 0xFA, 0);
                    }
                    return;
                }
            }
            if ((input_mask & 0x20) || (sy < k_analog_stick_deadzone_neg_y)) {
                if (!(pl->aim_pitch_flags & 0x2000)) {
                    pl->u6.b.routine_3 = 1;
                    pl->aim_pitch_flags = (pl->aim_pitch_flags & 0x1FFF) | 0x2000;
                    if ((pl->equip_wpn_id & 0xFFF) == 0x10) {
                        sndmgr_queue_sfx_3d(0x010D0001, pl->pos_buf);
                        pad_rumble_add_small(4, 0);
                        pad_rumble_add_large(5, 0xFA, 0);
                    }
                    return;
                }
            }
            if (!(input_mask & 0x30) && k_analog_stick_deadzone_pos_y >= sy && sy >= k_analog_stick_deadzone_neg_y && !(pl->aim_pitch_flags & 0x4000)) {
                pl->u6.b.routine_3 = 1;
                pl->aim_pitch_flags = (pl->aim_pitch_flags & 0x1FFF) | 0x4000;
                if ((pl->equip_wpn_id & 0xFFF) == 0x10) {
                    sndmgr_queue_sfx_3d(0x010D0001, pl->pos_buf);
                }
                return;
            }
            if (!(input_mask & 0x40)) {
                pl->u6.b.routine_3 = 3;
                return;
            }
            if (pl->water_level_y != 0 && pl->water_level_y < pl->ground_y && !(pl->u1E8.b.anim_frame & 3)) {
                wpn_spawn_water_splash_ring(pl);
            }
            break;
        }
    }
    case WPN_AUTO_FIRE_STOP_INIT:
        pl->u1E8.w = (hold_anim_ids.a[pl->aim_pitch_flags >> 13] << 24) + 0x700;
        pl->u6.b.routine_3 = 4;
    case WPN_AUTO_FIRE_STOP_ANIM:
        pl->u6.b.routine_3 += skelanim_step_euler_keyframe(pl, anim_data, skel_data, 0x200);
        if (input_mask & 0x40) {
            if (statmenu_has_weapon_ammo(pl->equip_wpn_id & 0xFFF) != 0) {
                pl->u6.routine_pair = 0x201;
                return;
            }
            if (((WpnAutoGameState *)g_game_state)->pad_trigger & 0x40) {
                if (statmenu_can_reload_equipped() != 0) {
                    pl->u6.routine_pair = 0x400;
                } else {
                    sndmgr_queue_sfx_3d(0x01010001, pl->pos_buf);
                }
            }
        }
        break;
    case WPN_AUTO_FIRE_DONE:
        pl->u6.routine_pair = 0x100;
        break;
    }

    {
        s32 sx = ((WpnAutoGameState *)g_game_state)->stick_x;
        if ((input_mask & 8) || (sx < k_analog_stick_deadzone_neg_x)) {
            pl->rot_y -= 0x20;
        }
        if ((input_mask & 2) || (k_analog_stick_deadzone_pos_x < sx)) {
            pl->rot_y += 0x20;
        }
    }
}

void wpn_action_reload_auto(WpnAutoPlayerWork *pl, s32 anim_data, s32 skel_data) {
    s32 anim_event;

    if (pl->u6.b.routine_3 == 0) {
        pl->u6.b.routine_3 = 1U;
        pl->u1E8.w = 0x13000700;
    }
    if (skelanim_step_euler_keyframe(pl, anim_data, skel_data, 0x200) != 0) {
        pl->u6.routine_pair = 0x100;
    }
    anim_event = *pl->anim_event_ptr;
    if (anim_event & 0x100000) {
        sndmgr_queue_sfx_3d((anim_event & 0xF0000) | 0x01000001, pl->pos_buf);
    }
    if ((*pl->anim_event_ptr & 0x200000) && (pl->aim_pitch_flags & 1)) {
        wpn_eject_magazine_part(pl);
        pl->aim_pitch_flags = (u16)(pl->aim_pitch_flags & 0xFFFE);
    }
    if (*pl->anim_event_ptr & 0x400000) {
        statmenu_reload_equipped_weapon();
        pl->aim_pitch_flags = (u16)(pl->aim_pitch_flags | 1);
    }
}

void wpn_dispatch_sparkshot_state(WpnAutoPlayerWork *pl) {
    k_wpn_sparkshot_state_table[pl->u6.b.routine_2]();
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
            ((u8 *)p)[7] = 1;
            p->anim_ctrl.w = 0x0A000700;
            ((WpnSparkGameState *)g_game_state)->combat_flags |= 1;
            k_wpn_fire_fx_handler_table[(p->equip_wpn_id & 0xFFF) - 1](p);
            i = 2;
            do {
                u8 idx = stage_delays.v[i];
                s32 off = (p->equip_wpn_id & 0xFFF) * 0x18;
                u32 base = (u32)&((Ent8 *)k_wpn_hit_cone_params)[k_wpn_aim_pitch_to_cone_idx[idx]];
                void *ptr = (void *)(off + base);
                wpn_reset_hit_seq(p, ptr);
                p->hit_result = wpn_check_hit_enemies(p, (((p->equip_wpn_id & 0xFFF) - 1) << 16) | idx | 0x8000, ptr);
                if (p->hit_result != 0) {
                    break;
                }
            } while (--i != 0);
            statmenu_consume_weapon_ammo(p->equip_wpn_id & 0xFFF, 0);
        }
        /* fallthrough */
    case WPN_SPARK_FIRE_CHARGE:
        if (skelanim_step_euler_keyframe(p, anim_data, skel_data, 0x200) != 0) {
            p->routine_pair = 0x100;
        }
        if (p->anim_ctrl.b.b1 == 4 && p->hit_result != 0) {
            ((u8 *)p)[7] = 2;
            p->anim_ctrl.w = 0x0B000000;
            statmenu_consume_weapon_ammo(p->equip_wpn_id & 0xFFF, 1);
            wpn_trigger_fire_rumble(p);
        }
        if (p->anim_ctrl.b.b1 == 1) {
            s32 m = p->parts_ptr;
            muzzle_ofs[0] = 0x82;
            muzzle_ofs[1] = 0x514;
            muzzle_ofs[2] = 0;
            esp_spawn_basic(0x01281800, 0, m + 0x1060, muzzle_ofs);
            if (p->anim_ctrl.b.b1 == 1 && p->hit_result == 0) {
                m = p->parts_ptr;
                muzzle_ofs[0] = 0x82;
                muzzle_ofs[1] = 0x6B8;
                muzzle_ofs[2] = 0;
                esp_spawn_basic(0x06031000, p->rot_y, m + 0x1060, muzzle_ofs);
            }
        }
        if (p->water_level_y != 0 && p->water_level_y < p->ground_y) {
            if (p->anim_ctrl.b.b1 < 6 && (p->anim_ctrl.b.b1 & 1)) {
                wpn_spawn_water_splash_ring(p);
            }
        }
        break;
    case WPN_SPARK_FIRE_DISCHARGE:
        actor_extract_anim_root_delta(p, anim_data, skel_data, 0);
        if (skelanim_step_euler_keyframe(p, anim_data, skel_data, 0x200) != 0) {
            p->routine_pair = 0x100;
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
            muzzle_ofs[0] = 0x82;
            muzzle_ofs[1] = 0x6B8;
            muzzle_ofs[2] = 0;
            esp_spawn_basic(0x06021000, p->rot_y, m + 0x1060, muzzle_ofs);
        }
        ((WpnSparkGameState *)g_game_state)->event_flags &= ~0x80;
        break;
    }
    stick = ((WpnSparkGameState *)g_game_state)->stick_x;
    if ((input_mask & 8) || (stick < k_analog_stick_deadzone_neg_x)) {
        p->rot_y -= 8;
    }
    if ((input_mask & 2) || (k_analog_stick_deadzone_pos_x < stick)) {
        p->rot_y += 8;
    }
    if (!(input_mask & 0x100)) {
        if ((g_wpn_aim_frame_params[(p->equip_wpn_id & 0xFFF) - 1].fire_end_frame & 0x7F) < p->anim_ctrl.b.b1) {
            p->routine_pair = 0x100;
        }
    }
}

void wpn_dispatch_burst_state(WpnAutoPlayerWork *pl) {
    k_wpn_burst_state_table[pl->u6.b.routine_2]();
}
