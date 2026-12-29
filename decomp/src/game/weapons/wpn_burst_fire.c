/* game/weapons/wpn_burst_fire.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad_head[0x1028];
    u8 muzzle_flash_anchor[0x4B8];
    s32 aim_elevation_src;
} WeaponPartsBuf;
typedef struct {
    u32 flags;
    u8 pad04[2];
    union {
        s16 routine_state;
        struct {
            u8 routine_2;
            u8 routine_3;
        } sub;
    } state;
    u8 pad08[0x5E];
    u16 rot_y;
    u8 pad68[0x140];
    s16 water_level_y;
    u16 weapon_id_flags;
    u8 pad1AC[0x34];
    s32 fire_timer;
    s16 fire_sub_timer;
    u8 pad1E6[2];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 anim_frame;
            u8 blend_frames;
            u8 anim_flags;
        } b;
    } anim_seq_state;
    u8 pad1EC[4];
    u16 aim_pose_flags;
    u8 pad1F2[0x42];
    WeaponPartsBuf *parts_work;
    u8 pad238[0x26];
    s16 foot_y;
} PlayerWork;
typedef struct {
    u8 pad0[0x18210];
    s8 analog_stick_x;
    u8 pad18211[0x1869];
    u16 weapon_status_flags;
} GameState;
typedef struct {
    u8 pad[8];
} WpnHitConeParam;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
} WpnAimFrameParam;

extern GameState g_game_state;
extern s32 g_common_flags;
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern WpnHitConeParam k_wpn_hit_cone_params[][3];
extern WpnAimFrameParam g_wpn_aim_frame_params[];
extern u8 k_wpn_aim_pitch_to_cone_idx[];
extern void (*k_wpn_fire_fx_handler_table[])(PlayerWork *, s16 *);
extern void (*k_wpn_fire_end_handler_table[])(PlayerWork *);
typedef s32 (*WpnStateFn)();
extern WpnStateFn k_wpn_gatling_state_table[];

extern void pl_check_muzzle_screen_flash(PlayerWork *, void *);
extern void wpn_reset_hit_seq(PlayerWork *, WpnHitConeParam *);
extern void wpn_check_hit_enemies(PlayerWork *, s32, WpnHitConeParam *);
extern void wpn_update_aim_elevation(PlayerWork *, s32, s32);
extern void wpn_spawn_water_splash_ring(PlayerWork *);
extern void wpn_trigger_fire_rumble(PlayerWork *);
extern s32 bitflag_test(void *, s32);
extern s32 skelanim_step_euler_keyframe(PlayerWork *, s32, s32, s32);
extern s32 statmenu_has_weapon_ammo(s32);
extern void statmenu_consume_weapon_ammo(s32, s32);

void wpn_action_fire_burst(PlayerWork *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 sp10[5] = { 0, 14, 10, 0, 12 };
    u32 temp_s2;
    s32 stick_x;
    u8 st;

    if (arg0->state.sub.routine_3 == 0) {
        arg0->state.sub.routine_3 = 1;
        arg0->anim_seq_state.word = (sp10[arg0->aim_pose_flags >> 13] << 24) + 0x700;
        g_game_state.weapon_status_flags |= 1;
        k_wpn_fire_fx_handler_table[(arg0->weapon_id_flags & 0xFFF) - 1](arg0, sp10);
        arg0->fire_timer = 0;
        arg0->fire_sub_timer = 0;
    }
    wpn_update_aim_elevation(arg0, arg0->parts_work->aim_elevation_src, arg0->weapon_id_flags & 0xFFF);
    temp_s2 = arg0->flags >> 29;
    if (bitflag_test(&g_common_flags, 0x7E) != 0) {
        if (arg0->anim_seq_state.b.anim_frame == 3) {
            arg0->anim_seq_state.b.anim_frame = 10;
            arg0->anim_seq_state.b.blend_frames = 3;
        }
    }
    st = arg0->anim_seq_state.b.anim_frame;
    if (st == 0) {
        goto do_fire;
    }
    if (st == 3 || st == 6) {
        if (!(arg3 & 0x40) || statmenu_has_weapon_ammo(arg0->weapon_id_flags & 0xFFF) == 0) {
            arg0->anim_seq_state.b.anim_frame = 10;
            arg0->anim_seq_state.b.blend_frames = 3;
        } else {
do_fire:
            wpn_reset_hit_seq(arg0, &k_wpn_hit_cone_params[arg0->weapon_id_flags & 0xFFF][k_wpn_aim_pitch_to_cone_idx[temp_s2]]);
            statmenu_consume_weapon_ammo(arg0->weapon_id_flags & 0xFFF, 0);
            pl_check_muzzle_screen_flash(arg0, arg0->parts_work->muzzle_flash_anchor);
            wpn_trigger_fire_rumble(arg0);
        }
    }
    {
        s32 w = arg0->weapon_id_flags & 0xFFF;
        wpn_check_hit_enemies(arg0, ((w - 1) << 16) | (temp_s2 & 0xFF), &k_wpn_hit_cone_params[w][k_wpn_aim_pitch_to_cone_idx[temp_s2 & 0xFF]]);
    }
    stick_x = g_game_state.analog_stick_x;
    if ((arg3 & 8) || stick_x < k_analog_stick_deadzone_neg_x) {
        arg0->rot_y -= 8;
    }
    if ((arg3 & 2) || k_analog_stick_deadzone_pos_x < stick_x) {
        arg0->rot_y += 8;
    }
    if (!(arg3 & 0x100)) {
        if ((u32)(g_wpn_aim_frame_params[(arg0->weapon_id_flags & 0xFFF) - 1].c & 0x7F) < arg0->anim_seq_state.b.anim_frame) {
            arg0->state.routine_state = 0x100;
            arg0->fire_timer = 0;
            arg0->fire_sub_timer = 0;
            return;
        }
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
        arg0->state.routine_state = 0x100;
        arg0->fire_timer = 0;
        arg0->fire_sub_timer = 0;
    }
    if (arg0->water_level_y != 0 && arg0->water_level_y < arg0->foot_y) {
        u8 v = arg0->anim_seq_state.b.anim_frame;
        if (v < 6 && (v & 1)) {
            wpn_spawn_water_splash_ring(arg0);
        }
    }
    k_wpn_fire_end_handler_table[(arg0->weapon_id_flags & 0xFFF) - 1](arg0);
}

void wpn_dispatch_gatling_state(PlayerWork *arg0) {
    k_wpn_gatling_state_table[arg0->state.sub.routine_2]();
}
