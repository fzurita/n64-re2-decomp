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
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x3A];
    u16 yaw;
    u8 pad68[0x140];
    s16 water_surface_y;
    u16 equipped_weapon;
    u8 pad1AC[0x34];
    s16 fire_timer;
    u8 pad1E2[6];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_seq;
    u8 pad1EC[4];
    u16 action_flags;
    u8 pad1F2[0x6C];
    s16 pos_y;
} PlayerGatlingWork;

typedef struct {
    u8 pad0[0x18210];
    s8 stick_x;
    u8 pad18211[0x57];
    u32 pad_trig;
    u8 pad1826C[0x180E];
    u16 weapon_fire_flags;
} GameStateGatling;

typedef struct {
    u8 pad[8];
} WpnHitConeParam;

typedef struct {
    u8 pad0[2];
    u8 strength;
    u8 pad3[3];
} WpnFireRumbleParam;

extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void wpn_reset_hit_seq(PlayerGatlingWork *, WpnHitConeParam *);
extern void wpn_check_hit_enemies(PlayerGatlingWork *, s32, WpnHitConeParam *);
extern void wpn_trigger_gatling_spin(PlayerGatlingWork *);
extern void wpn_spawn_water_splash_ring(PlayerGatlingWork *);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern s32 skelanim_step_euler_keyframe(PlayerGatlingWork *, s32, s32, s32);
extern s32 statmenu_has_weapon_ammo(s32);
extern u8 statmenu_can_reload_equipped(void);

extern GameStateGatling g_game_state;
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern WpnHitConeParam k_wpn_hit_cone_params[][3];
extern WpnFireRumbleParam k_wpn_fire_rumble_params[];
extern u8 k_wpn_aim_pitch_to_cone_idx[];
extern void (*k_wpn_fire_fx_handler_table[])(PlayerGatlingWork *);
extern void (*k_wpn_fire_end_handler_table[])(PlayerGatlingWork *);

enum GatlingFireStep {
    GATLING_FIRE_START          = 0,
    GATLING_FIRE_SPINUP         = 1,
    GATLING_FIRE_LOOP           = 2,
    GATLING_FIRE_WIND_DOWN_INIT = 3,
    GATLING_FIRE_WIND_DOWN      = 4,
    GATLING_FIRE_DONE           = 5
};

void wpn_action_fire_gatling(PlayerGatlingWork *player, s32 anim_hdr, s32 anim_data, s32 input_bits) {
    u8 mode = 2;
    s32 stick_x;

    switch (player->state.b.b7) {
    case GATLING_FIRE_START:
        player->anim_seq.w = 0x0A000700;
        player->action_flags |= 0x4000;
        k_wpn_fire_fx_handler_table[(player->equipped_weapon & 0xFFF) - 1](player);
        wpn_reset_hit_seq(player, &k_wpn_hit_cone_params[player->equipped_weapon & 0xFFF][k_wpn_aim_pitch_to_cone_idx[mode]]);
        player->state.b.b7 = 1;
        sndmgr_queue_sfx_3d(0x010B0001, &player->pos_x);
        pad_rumble_add_ramp(0xF, 0, k_wpn_fire_rumble_params[(player->equipped_weapon & 0xFFF) - 2].strength, 0);
    case GATLING_FIRE_SPINUP:
        wpn_trigger_gatling_spin(player);
        if (skelanim_step_euler_keyframe(player, anim_hdr, anim_data, 0x200) != 0) {
            player->anim_seq.w = 0x0B000700;
            player->state.b.b7 = 2;
        }
        break;
    case GATLING_FIRE_LOOP:
        wpn_trigger_gatling_spin(player);
        g_game_state.weapon_fire_flags |= 1;
        {
            s32 w = player->equipped_weapon & 0xFFF;
            wpn_check_hit_enemies(player, ((w - 1) << 16) | (mode & 0xFF), &k_wpn_hit_cone_params[w][k_wpn_aim_pitch_to_cone_idx[mode & 0xFF]]);
        }
        skelanim_step_euler_keyframe(player, anim_hdr, anim_data, 0x200);
        k_wpn_fire_end_handler_table[(player->equipped_weapon & 0xFFF) - 1](player);
        if (!(input_bits & 0x100)) {
            player->state.h = 0x300;
            sndmgr_queue_sfx_3d(0x010C0001, &player->pos_x);
            return;
        }
        if (!(input_bits & 0x40)) {
            player->state.b.b7 = 3;
            return;
        }
        if (player->water_surface_y != 0 && player->water_surface_y < player->pos_y && !(player->anim_seq.b.b1 & 3)) {
            wpn_spawn_water_splash_ring(player);
        }
        break;
    case GATLING_FIRE_WIND_DOWN_INIT:
        player->anim_seq.w = 0x0D000700;
        player->state.b.b7 = 4;
        player->fire_timer = 0;
        sndmgr_queue_sfx_3d(0x010C0001, &player->pos_x);
    case GATLING_FIRE_WIND_DOWN:
        player->state.b.b7 += skelanim_step_euler_keyframe(player, anim_hdr, anim_data, 0x200);
        if (input_bits & 0x40) {
            if (statmenu_has_weapon_ammo(player->equipped_weapon & 0xFFF) != 0) {
                player->state.h = 0x201;
                return;
            }
            if (g_game_state.pad_trig & 0x40) {
                if (statmenu_can_reload_equipped() != 0) {
                    player->state.h = 0x400;
                } else {
                    sndmgr_queue_sfx_3d(0x01010001, &player->pos_x);
                }
            }
        }
        break;
    case GATLING_FIRE_DONE:
        player->state.h = 0x100;
        break;
    }

    stick_x = g_game_state.stick_x;
    if ((input_bits & 8) || stick_x < k_analog_stick_deadzone_neg_x) {
        player->yaw -= 8;
    }
    if ((input_bits & 2) || k_analog_stick_deadzone_pos_x < stick_x) {
        player->yaw += 8;
    }
}
