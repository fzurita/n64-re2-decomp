/* Merged Pure-C TU: ovl01/game/ovl01_mod_175 (5 TUs, profile=gcc281_o2_asn64) */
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
            u8 b6;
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
    u8 pad_208[0x2C];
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

extern Arr5S16 k_wpn_auto_fire_anim_ids;
extern Arr5S16 k_wpn_auto_hold_anim_ids;
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern s8 k_analog_stick_deadzone_pos_y;
extern s8 k_analog_stick_deadzone_neg_y;
extern Ent6 k_wpn_fire_rumble_params[];
extern u8 k_wpn_aim_pitch_to_cone_idx[];
extern void (*k_wpn_fire_end_handler_table[])(WpnAutoPlayerWork *);
extern s32 k_wpn_sparkshot_state_table;
extern Arr3 k_wpn_sparkshot_stage_delays;
extern WpnAimFrameParam g_wpn_aim_frame_params[];
extern s32 k_wpn_burst_state_table;

extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, u8, s32);
extern void wpn_update_aim_elevation(WpnAutoPlayerWork *, s32, s32);
extern s32 statmenu_has_weapon_ammo(s32);
extern u8 statmenu_can_reload_equipped(void);
extern s32 wpn_eject_magazine_part();
extern s32 statmenu_reload_equipped_weapon();
extern void actor_apply_local_vel_xz(WpnSparkPlayerWork *, s32);
extern void actor_extract_anim_root_delta(WpnSparkPlayerWork *, s32, s32, s32);
extern void esp_spawn_basic(s32, s32, s32, s16 *);
extern void wpn_trigger_fire_rumble(WpnSparkPlayerWork *);

void wpn_action_fire_auto(WpnAutoPlayerWork *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void wpn_reset_hit_seq(WpnAutoPlayerWork *, void *);
    extern void wpn_check_hit_enemies(WpnAutoPlayerWork *, s32, void *);
    extern void wpn_spawn_water_splash_ring(WpnAutoPlayerWork *);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern u8 skelanim_step_euler_keyframe(WpnAutoPlayerWork *, s32, s32, s32);
    extern s32 statmenu_consume_weapon_ammo(s32, s32);
    extern WpnAutoGameState g_game_state;
    extern u8 k_wpn_hit_cone_params[];
    extern void (*k_wpn_fire_fx_handler_table[])(WpnAutoPlayerWork *);

    Arr5S16 sp10 = k_wpn_auto_fire_anim_ids;
    Arr5S16 sp20 = k_wpn_auto_hold_anim_ids;
    u32 s3;

    wpn_update_aim_elevation(arg0, arg0->parts_ptr->aim_part_mtx, arg0->equip_wpn_id & 0xFFF);
    s3 = arg0->status_flags >> 29;
    switch (arg0->u6.b.routine_3) {
    case WPN_AUTO_FIRE_START:
        arg0->u1E8.w = (sp10.a[arg0->aim_pitch_flags >> 13] << 24) + 0x700;
        k_wpn_fire_fx_handler_table[(arg0->equip_wpn_id & 0xFFF) - 1](arg0);
        pad_rumble_add_ramp(0xA, 0, k_wpn_fire_rumble_params[(arg0->equip_wpn_id & 0xFFF) - 2].c, 0);
    case WPN_AUTO_FIRE_RESET_CONE: {
        u8 v = (u8)sp10.a[arg0->aim_pitch_flags >> 13];
        arg0->u1E8.b.anim_flags = 7;
        arg0->u1E8.b.anim_id = v;
        wpn_reset_hit_seq(arg0, k_wpn_hit_cone_params + (arg0->equip_wpn_id & 0xFFF) * 0x18 + k_wpn_aim_pitch_to_cone_idx[s3] * 8);
        arg0->u6.b.routine_3 = 2;
        arg0->muzzle_timer = 9;
    }
    case WPN_AUTO_FIRE_LOOP: {
        s32 id = arg0->equip_wpn_id & 0xFFF;
        if (id == 0xF) {
            if ((u8)(arg0->u1E8.b.anim_frame % 3) == 0 && statmenu_consume_weapon_ammo(0xF, 0) == 0) {
                arg0->u6.b.routine_3 = 3;
                return;
            }
        } else {
            if (statmenu_consume_weapon_ammo(id, 0) == 0) {
                arg0->u6.b.routine_3 = 3;
                return;
            }
        }
        {
            s32 w;
            s32 sy;
            g_game_state.combat_flags |= 1;
            w = arg0->equip_wpn_id & 0xFFF;
            wpn_check_hit_enemies(arg0, ((w - 1) << 16) | (u8)s3, k_wpn_hit_cone_params + w * 0x18 + k_wpn_aim_pitch_to_cone_idx[(u8)s3] * 8);
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
            k_wpn_fire_end_handler_table[(arg0->equip_wpn_id & 0xFFF) - 1](arg0);
            if (!(arg3 & 0x100)) {
                arg0->u6.routine_pair = 0x300;
                return;
            }
            sy = g_game_state.stick_y;
            if ((arg3 & 0x10) || (k_analog_stick_deadzone_pos_y < sy)) {
                if (!(arg0->aim_pitch_flags & 0x8000)) {
                    arg0->u6.b.routine_3 = 1;
                    arg0->aim_pitch_flags = (arg0->aim_pitch_flags & 0x1FFF) | 0x8000;
                    if ((arg0->equip_wpn_id & 0xFFF) == 0x10) {
                        sndmgr_queue_sfx_3d(0x010D0001, arg0->pos_buf);
                        pad_rumble_add_small(4, 0);
                        pad_rumble_add_large(5, 0xFA, 0);
                    }
                    return;
                }
            }
            if ((arg3 & 0x20) || (sy < k_analog_stick_deadzone_neg_y)) {
                if (!(arg0->aim_pitch_flags & 0x2000)) {
                    arg0->u6.b.routine_3 = 1;
                    arg0->aim_pitch_flags = (arg0->aim_pitch_flags & 0x1FFF) | 0x2000;
                    if ((arg0->equip_wpn_id & 0xFFF) == 0x10) {
                        sndmgr_queue_sfx_3d(0x010D0001, arg0->pos_buf);
                        pad_rumble_add_small(4, 0);
                        pad_rumble_add_large(5, 0xFA, 0);
                    }
                    return;
                }
            }
            if (!(arg3 & 0x30) && k_analog_stick_deadzone_pos_y >= sy && sy >= k_analog_stick_deadzone_neg_y && !(arg0->aim_pitch_flags & 0x4000)) {
                arg0->u6.b.routine_3 = 1;
                arg0->aim_pitch_flags = (arg0->aim_pitch_flags & 0x1FFF) | 0x4000;
                if ((arg0->equip_wpn_id & 0xFFF) == 0x10) {
                    sndmgr_queue_sfx_3d(0x010D0001, arg0->pos_buf);
                }
                return;
            }
            if (!(arg3 & 0x40)) {
                arg0->u6.b.routine_3 = 3;
                return;
            }
            if (arg0->water_level_y != 0 && arg0->water_level_y < arg0->ground_y && !(arg0->u1E8.b.anim_frame & 3)) {
                wpn_spawn_water_splash_ring(arg0);
            }
            break;
        }
    }
    case WPN_AUTO_FIRE_STOP_INIT:
        arg0->u1E8.w = (sp20.a[arg0->aim_pitch_flags >> 13] << 24) + 0x700;
        arg0->u6.b.routine_3 = 4;
    case WPN_AUTO_FIRE_STOP_ANIM:
        arg0->u6.b.routine_3 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (arg3 & 0x40) {
            if (statmenu_has_weapon_ammo(arg0->equip_wpn_id & 0xFFF) != 0) {
                arg0->u6.routine_pair = 0x201;
                return;
            }
            if (g_game_state.pad_trigger & 0x40) {
                if (statmenu_can_reload_equipped() != 0) {
                    arg0->u6.routine_pair = 0x400;
                } else {
                    sndmgr_queue_sfx_3d(0x01010001, arg0->pos_buf);
                }
            }
        }
        break;
    case WPN_AUTO_FIRE_DONE:
        arg0->u6.routine_pair = 0x100;
        break;
    }

    {
        s32 sx = g_game_state.stick_x;
        if ((arg3 & 8) || (sx < k_analog_stick_deadzone_neg_x)) {
            arg0->rot_y -= 0x20;
        }
        if ((arg3 & 2) || (k_analog_stick_deadzone_pos_x < sx)) {
            arg0->rot_y += 0x20;
        }
    }
}

void wpn_action_reload_auto(void *arg0, s32 arg1, s32 arg2) {
    extern f32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();

    s32 temp_v1;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x13000700;
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    }
    temp_v1 = *(*(s32 **)((s8 *)(arg0) + (0x214)));
    if (temp_v1 & 0x100000) {
        sndmgr_queue_sfx_3d((temp_v1 & 0xF0000) | 0x01000001, (unsigned char *)(arg0) + 0x28);
    }
    if ((*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x200000) && ((*(u16 *)((s8 *)(arg0) + (0x1F0))) & 1)) {
        wpn_eject_magazine_part(arg0);
        (*(u16 *)((s8 *)(arg0) + (0x1F0))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1F0))) & 0xFFFE);
    }
    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x400000) {
        statmenu_reload_equipped_weapon();
        (*(u16 *)((s8 *)(arg0) + (0x1F0))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1F0))) | 1);
    }
}

void wpn_dispatch_sparkshot_state(void *arg0) {
    ((s32 (*)()) (&k_wpn_sparkshot_state_table)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void wpn_action_fire_sparkshot(WpnSparkPlayerWork *p, s32 arg1, s32 arg2, s32 arg3) {
    extern void wpn_reset_hit_seq(WpnSparkPlayerWork *, void *);
    extern s32 wpn_check_hit_enemies(WpnSparkPlayerWork *, s32, void *);
    extern void wpn_spawn_water_splash_ring(WpnSparkPlayerWork *);
    extern s32 skelanim_step_euler_keyframe(WpnSparkPlayerWork *, s32, s32, s32);
    extern void statmenu_consume_weapon_ammo(s32, s32);
    extern WpnSparkGameState g_game_state;
    extern Ent8 k_wpn_hit_cone_params[];
    extern void (*k_wpn_fire_fx_handler_table[])(WpnSparkPlayerWork *);

    s16 sp10[3];
    Arr3 sp18 = k_wpn_sparkshot_stage_delays;
    u8 st = ((u8 *)p)[7];
    s32 stick;

    switch (st) {
    case WPN_SPARK_FIRE_START:
        {
            u8 i;
            ((u8 *)p)[7] = 1;
            p->anim_ctrl.w = 0x0A000700;
            g_game_state.combat_flags |= 1;
            k_wpn_fire_fx_handler_table[(p->equip_wpn_id & 0xFFF) - 1](p);
            i = 2;
            do {
                u8 idx = sp18.v[i];
                s32 off = (p->equip_wpn_id & 0xFFF) * 0x18;
                u32 base = (u32)&k_wpn_hit_cone_params[k_wpn_aim_pitch_to_cone_idx[idx]];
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
        if (skelanim_step_euler_keyframe(p, arg1, arg2, 0x200) != 0) {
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
            sp10[0] = 0x82;
            sp10[1] = 0x514;
            sp10[2] = 0;
            esp_spawn_basic(0x01281800, 0, m + 0x1060, sp10);
            if (p->anim_ctrl.b.b1 == 1 && p->hit_result == 0) {
                m = p->parts_ptr;
                sp10[0] = 0x82;
                sp10[1] = 0x6B8;
                sp10[2] = 0;
                esp_spawn_basic(0x06031000, p->rot_y, m + 0x1060, sp10);
            }
        }
        if (p->water_level_y != 0 && p->water_level_y < p->ground_y) {
            if (p->anim_ctrl.b.b1 < 6 && (p->anim_ctrl.b.b1 & 1)) {
                wpn_spawn_water_splash_ring(p);
            }
        }
        break;
    case WPN_SPARK_FIRE_DISCHARGE:
        actor_extract_anim_root_delta(p, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(p, arg1, arg2, 0x200) != 0) {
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
            sp10[0] = 0x82;
            sp10[1] = 0x6B8;
            sp10[2] = 0;
            esp_spawn_basic(0x06021000, p->rot_y, m + 0x1060, sp10);
        }
        g_game_state.event_flags &= ~0x80;
        break;
    }
    stick = g_game_state.stick_x;
    if ((arg3 & 8) || (stick < k_analog_stick_deadzone_neg_x)) {
        p->rot_y -= 8;
    }
    if ((arg3 & 2) || (k_analog_stick_deadzone_pos_x < stick)) {
        p->rot_y += 8;
    }
    if (!(arg3 & 0x100)) {
        if ((g_wpn_aim_frame_params[(p->equip_wpn_id & 0xFFF) - 1].fire_end_frame & 0x7F) < p->anim_ctrl.b.b1) {
            p->routine_pair = 0x100;
        }
    }
}

void wpn_dispatch_burst_state(void *arg0) {
    ((s32 (*)()) (&k_wpn_burst_state_table)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}
