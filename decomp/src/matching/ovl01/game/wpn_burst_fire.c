/* Merged Pure-C TU: ovl01/game/ovl01_mod_176 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad_head[0x1028];
    u8 muzzle_flash_anchor[0x4B8];
    s32 aim_elevation_src;
} WeaponPartsBuf;
typedef struct {
    u32 f00;
    u8 pad04[2];
    s16 f06;
    u8 pad08[0x5E];
    u16 f66;
    u8 pad68[0x140];
    s16 f1A8;
    u16 f1AA;
    u8 pad1AC[0x34];
    s32 f1E0;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[4];
    u16 f1F0;
    u8 pad1F2[0x42];
    WeaponPartsBuf *f234;
    u8 pad238[0x26];
    s16 f25E;
} Obj62184;
typedef struct {
    u8 pad0[0x18210];
    s8 f18210;
    u8 pad18211[0x1869];
    u16 f19A7A;
} Global62184;
typedef struct {
    u8 pad[8];
} Entry8;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
} Entry3;

extern Global62184 g_game_state;
extern s32 g_common_flags;
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern Entry8 k_wpn_hit_cone_params[][3];
extern Entry3 g_wpn_aim_frame_params[];
extern u8 k_wpn_aim_pitch_to_cone_idx[];
extern void (*k_wpn_fire_fx_handler_table[])(Obj62184 *, s16 *);
extern void (*k_wpn_fire_end_handler_table[])(Obj62184 *);
extern s32 k_wpn_gatling_state_table;

extern void pl_check_muzzle_screen_flash(Obj62184 *, void *);
extern void wpn_reset_hit_seq(Obj62184 *, Entry8 *);
extern void wpn_check_hit_enemies(Obj62184 *, s32, Entry8 *);
extern void wpn_update_aim_elevation(Obj62184 *, s32, s32);
extern void wpn_spawn_water_splash_ring(Obj62184 *);
extern void wpn_trigger_fire_rumble(Obj62184 *);
extern s32 bitflag_test(void *, s32);
extern s32 skelanim_step_euler_keyframe(Obj62184 *, s32, s32, s32);
extern s32 statmenu_has_weapon_ammo(s32);
extern void statmenu_consume_weapon_ammo(s32, s32);

void wpn_action_fire_burst(Obj62184 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 sp10[5] = { 0, 14, 10, 0, 12 };
    u32 temp_s2;
    s32 stick_x;
    u8 st;

    if (((u8 *)arg0)[7] == 0) {
        ((u8 *)arg0)[7] = 1;
        arg0->f1E8 = (sp10[arg0->f1F0 >> 13] << 24) + 0x700;
        g_game_state.f19A7A |= 1;
        k_wpn_fire_fx_handler_table[(arg0->f1AA & 0xFFF) - 1](arg0, sp10);
        arg0->f1E0 = 0;
        arg0->f1E4 = 0;
    }
    wpn_update_aim_elevation(arg0, arg0->f234->aim_elevation_src, arg0->f1AA & 0xFFF);
    temp_s2 = arg0->f00 >> 29;
    if (bitflag_test(&g_common_flags, 0x7E) != 0) {
        if (((u8 *)arg0)[0x1E9] == 3) {
            ((u8 *)arg0)[0x1E9] = 10;
            ((u8 *)arg0)[0x1EA] = 3;
        }
    }
    st = ((u8 *)arg0)[0x1E9];
    if (st == 0) {
        goto do_fire;
    }
    if (st == 3 || st == 6) {
        if (!(arg3 & 0x40) || statmenu_has_weapon_ammo(arg0->f1AA & 0xFFF) == 0) {
            ((u8 *)arg0)[0x1E9] = 10;
            ((u8 *)arg0)[0x1EA] = 3;
        } else {
do_fire:
            wpn_reset_hit_seq(arg0, &k_wpn_hit_cone_params[arg0->f1AA & 0xFFF][k_wpn_aim_pitch_to_cone_idx[temp_s2]]);
            statmenu_consume_weapon_ammo(arg0->f1AA & 0xFFF, 0);
            pl_check_muzzle_screen_flash(arg0, arg0->f234->muzzle_flash_anchor);
            wpn_trigger_fire_rumble(arg0);
        }
    }
    {
        s32 w = arg0->f1AA & 0xFFF;
        wpn_check_hit_enemies(arg0, ((w - 1) << 16) | (temp_s2 & 0xFF), &k_wpn_hit_cone_params[w][k_wpn_aim_pitch_to_cone_idx[temp_s2 & 0xFF]]);
    }
    stick_x = g_game_state.f18210;
    if ((arg3 & 8) || stick_x < k_analog_stick_deadzone_neg_x) {
        arg0->f66 -= 8;
    }
    if ((arg3 & 2) || k_analog_stick_deadzone_pos_x < stick_x) {
        arg0->f66 += 8;
    }
    if (!(arg3 & 0x100)) {
        if ((u32)(g_wpn_aim_frame_params[(arg0->f1AA & 0xFFF) - 1].c & 0x7F) < ((u8 *)arg0)[0x1E9]) {
            arg0->f06 = 0x100;
            arg0->f1E0 = 0;
            arg0->f1E4 = 0;
            return;
        }
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
        arg0->f06 = 0x100;
        arg0->f1E0 = 0;
        arg0->f1E4 = 0;
    }
    if (arg0->f1A8 != 0 && arg0->f1A8 < arg0->f25E) {
        u8 v = ((u8 *)arg0)[0x1E9];
        if (v < 6 && (v & 1)) {
            wpn_spawn_water_splash_ring(arg0);
        }
    }
    k_wpn_fire_end_handler_table[(arg0->f1AA & 0xFFF) - 1](arg0);
}

void wpn_dispatch_gatling_state(void *arg0) {
    ((s32 (*)()) (&k_wpn_gatling_state_table)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}
