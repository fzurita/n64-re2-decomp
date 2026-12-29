typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad00[6];
    union {
        s16 h;
        struct {
            u8 b6;
            u8 b7;
        } b;
    } f06;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    u16 f66;
    u8 pad68[0x140];
    s16 f1A8;
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[4];
    u16 f1F0;
    u8 pad1F2[0x6C];
    s16 f25E;
} Obj62554;

typedef struct {
    u8 pad0[0x18210];
    s8 f18210;
    u8 pad18211[0x57];
    u32 f18268;
    u8 pad1826C[0x180E];
    u16 f19A7A;
} GlobalC76B0;

typedef struct {
    u8 pad[8];
} Entry8;

typedef struct {
    u8 pad0[2];
    u8 f02;
    u8 pad3[3];
} Entry6;

extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void wpn_reset_hit_seq(Obj62554 *, Entry8 *);
extern void wpn_check_hit_enemies(Obj62554 *, s32, Entry8 *);
extern void wpn_trigger_gatling_spin(Obj62554 *);
extern void wpn_spawn_water_splash_ring(Obj62554 *);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern s32 skelanim_step_euler_keyframe(Obj62554 *, s32, s32, s32);
extern s32 statmenu_has_weapon_ammo(s32);
extern u8 statmenu_can_reload_equipped(void);

extern GlobalC76B0 g_game_state;
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern Entry8 k_wpn_hit_cone_params[][3];
extern Entry6 k_wpn_fire_rumble_params[];
extern u8 k_wpn_aim_pitch_to_cone_idx[];
extern void (*k_wpn_fire_fx_handler_table[])(Obj62554 *);
extern void (*k_wpn_fire_end_handler_table[])(Obj62554 *);

void wpn_action_fire_gatling(Obj62554 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 mode = 2;
    s32 stick_x;

    switch (arg0->f06.b.b7) {
    case 0:
        arg0->f1E8.w = 0x0A000700;
        arg0->f1F0 |= 0x4000;
        k_wpn_fire_fx_handler_table[(arg0->f1AA & 0xFFF) - 1](arg0);
        wpn_reset_hit_seq(arg0, &k_wpn_hit_cone_params[arg0->f1AA & 0xFFF][k_wpn_aim_pitch_to_cone_idx[mode]]);
        arg0->f06.b.b7 = 1;
        sndmgr_queue_sfx_3d(0x010B0001, &arg0->f28);
        pad_rumble_add_ramp(0xF, 0, k_wpn_fire_rumble_params[(arg0->f1AA & 0xFFF) - 2].f02, 0);
    case 1:
        wpn_trigger_gatling_spin(arg0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f1E8.w = 0x0B000700;
            arg0->f06.b.b7 = 2;
        }
        break;
    case 2:
        wpn_trigger_gatling_spin(arg0);
        g_game_state.f19A7A |= 1;
        {
            s32 w = arg0->f1AA & 0xFFF;
            wpn_check_hit_enemies(arg0, ((w - 1) << 16) | (mode & 0xFF), &k_wpn_hit_cone_params[w][k_wpn_aim_pitch_to_cone_idx[mode & 0xFF]]);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        k_wpn_fire_end_handler_table[(arg0->f1AA & 0xFFF) - 1](arg0);
        if (!(arg3 & 0x100)) {
            arg0->f06.h = 0x300;
            sndmgr_queue_sfx_3d(0x010C0001, &arg0->f28);
            return;
        }
        if (!(arg3 & 0x40)) {
            arg0->f06.b.b7 = 3;
            return;
        }
        if (arg0->f1A8 != 0 && arg0->f1A8 < arg0->f25E && !(arg0->f1E8.b.b1 & 3)) {
            wpn_spawn_water_splash_ring(arg0);
        }
        break;
    case 3:
        arg0->f1E8.w = 0x0D000700;
        arg0->f06.b.b7 = 4;
        arg0->f1E0 = 0;
        sndmgr_queue_sfx_3d(0x010C0001, &arg0->f28);
    case 4:
        arg0->f06.b.b7 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (arg3 & 0x40) {
            if (statmenu_has_weapon_ammo(arg0->f1AA & 0xFFF) != 0) {
                arg0->f06.h = 0x201;
                return;
            }
            if (g_game_state.f18268 & 0x40) {
                if (statmenu_can_reload_equipped() != 0) {
                    arg0->f06.h = 0x400;
                } else {
                    sndmgr_queue_sfx_3d(0x01010001, &arg0->f28);
                }
            }
        }
        break;
    case 5:
        arg0->f06.h = 0x100;
        break;
    }

    stick_x = g_game_state.f18210;
    if ((arg3 & 8) || stick_x < k_analog_stick_deadzone_neg_x) {
        arg0->f66 -= 8;
    }
    if ((arg3 & 2) || k_analog_stick_deadzone_pos_x < stick_x) {
        arg0->f66 += 8;
    }
}
