#include "types.h"
#include "re2_constants.h"

#define GATLING_ANIM_SPINUP      0x0A000700
#define GATLING_ANIM_FIRE_LOOP   0x0B000700
#define GATLING_ANIM_WIND_DOWN   0x0D000700
#define PL_ACTION_FIRING         0x4000
#define WPN_ID_MASK              0xFFF
#define SFX_GATLING_FIRE_START   0x010B0001
#define SFX_GATLING_WIND_DOWN    0x010C0001
#define SFX_WPN_DRY_FIRE         0x01010001
#define GATLING_RUMBLE_DURATION  0xF
#define GATLING_ANIM_STEP_SPEED  0x200
#define PL_INPUT_AIM             0x100
#define PL_INPUT_FIRE            0x40
#define PL_INPUT_TURN_LEFT       8
#define PL_INPUT_TURN_RIGHT      2
#define PL_WPN_STATE_AIM_IDLE    0x100
#define PL_WPN_STATE_REFIRE      0x201
#define PL_WPN_STATE_LOWER       0x300
#define PL_WPN_STATE_RELOAD      0x400
#define GATLING_TURN_SPEED       8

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
extern s32 wpn_check_hit_enemies(PlayerGatlingWork *, s32, WpnHitConeParam *);
extern void wpn_trigger_gatling_spin(PlayerGatlingWork *);
extern void wpn_spawn_water_splash_ring(PlayerGatlingWork *);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern s32 skelanim_step_euler_keyframe(PlayerGatlingWork *, void *, void *, u32);
extern s32 statmenu_has_weapon_ammo(s32);
extern u8 statmenu_can_reload_equipped(void);

extern GameStateGatling g_game_state;
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern WpnHitConeParam k_wpn_hit_cone_params[][3];
extern WpnFireRumbleParam k_wpn_fire_rumble_params[];
extern u8 k_wpn_aim_pitch_to_cone_idx[];
typedef void (*k_wpn_fire_fx_handler_table_PcFn)(PlayerGatlingWork *);
extern F5_FPTR_CELL(k_wpn_fire_fx_handler_table_PcFn) k_wpn_fire_fx_handler_table[];
typedef void (*k_wpn_fire_end_handler_table_PcFn)(PlayerGatlingWork *);
extern F5_FPTR_CELL(k_wpn_fire_end_handler_table_PcFn) k_wpn_fire_end_handler_table[];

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
        player->anim_seq.w = GATLING_ANIM_SPINUP;
        player->action_flags |= PL_ACTION_FIRING;
        F5_FPTR_GET(k_wpn_fire_fx_handler_table[(player->equipped_weapon & WPN_ID_MASK) - 1], k_wpn_fire_fx_handler_table_PcFn)(player);
        wpn_reset_hit_seq(player, &k_wpn_hit_cone_params[player->equipped_weapon & WPN_ID_MASK][k_wpn_aim_pitch_to_cone_idx[mode]]);
        player->state.b.b7 = GATLING_FIRE_SPINUP;
        sndmgr_queue_sfx_3d(SFX_GATLING_FIRE_START, &player->pos_x);
        pad_rumble_add_ramp(GATLING_RUMBLE_DURATION, 0, k_wpn_fire_rumble_params[(player->equipped_weapon & WPN_ID_MASK) - 2].strength, 0);
    case GATLING_FIRE_SPINUP:
        wpn_trigger_gatling_spin(player);
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), GATLING_ANIM_STEP_SPEED) != 0) {
            player->anim_seq.w = GATLING_ANIM_FIRE_LOOP;
            player->state.b.b7 = GATLING_FIRE_LOOP;
        }
        break;
    case GATLING_FIRE_LOOP:
        wpn_trigger_gatling_spin(player);
        g_game_state.weapon_fire_flags |= 1;
        {
            s32 w = player->equipped_weapon & WPN_ID_MASK;
            wpn_check_hit_enemies(player, ((w - 1) << 16) | (mode & BYTE_MASK), &k_wpn_hit_cone_params[w][k_wpn_aim_pitch_to_cone_idx[mode & BYTE_MASK]]);
        }
        skelanim_step_euler_keyframe(player, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), GATLING_ANIM_STEP_SPEED);
        F5_FPTR_GET(k_wpn_fire_end_handler_table[(player->equipped_weapon & WPN_ID_MASK) - 1], k_wpn_fire_end_handler_table_PcFn)(player);
        if (!(input_bits & PL_INPUT_AIM)) {
            player->state.h = PL_WPN_STATE_LOWER;
            sndmgr_queue_sfx_3d(SFX_GATLING_WIND_DOWN, &player->pos_x);
            return;
        }
        if (!(input_bits & PL_INPUT_FIRE)) {
            player->state.b.b7 = GATLING_FIRE_WIND_DOWN_INIT;
            return;
        }
        if (player->water_surface_y != 0 && player->water_surface_y < player->pos_y && !(player->anim_seq.b.b1 & 3)) {
            wpn_spawn_water_splash_ring(player);
        }
        break;
    case GATLING_FIRE_WIND_DOWN_INIT:
        player->anim_seq.w = GATLING_ANIM_WIND_DOWN;
        player->state.b.b7 = GATLING_FIRE_WIND_DOWN;
        player->fire_timer = 0;
        sndmgr_queue_sfx_3d(SFX_GATLING_WIND_DOWN, &player->pos_x);
    case GATLING_FIRE_WIND_DOWN:
        player->state.b.b7 += skelanim_step_euler_keyframe(player, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), GATLING_ANIM_STEP_SPEED);
        if (input_bits & PL_INPUT_FIRE) {
            if (statmenu_has_weapon_ammo(player->equipped_weapon & WPN_ID_MASK) != 0) {
                player->state.h = PL_WPN_STATE_REFIRE;
                return;
            }
            if (g_game_state.pad_trig & PL_INPUT_FIRE) {
                if (statmenu_can_reload_equipped() != 0) {
                    player->state.h = PL_WPN_STATE_RELOAD;
                } else {
                    sndmgr_queue_sfx_3d(SFX_WPN_DRY_FIRE, &player->pos_x);
                }
            }
        }
        break;
    case GATLING_FIRE_DONE:
        player->state.h = PL_WPN_STATE_AIM_IDLE;
        break;
    }

    stick_x = g_game_state.stick_x;
    if ((input_bits & PL_INPUT_TURN_LEFT) || stick_x < k_analog_stick_deadzone_neg_x) {
        player->yaw -= GATLING_TURN_SPEED;
    }
    if ((input_bits & PL_INPUT_TURN_RIGHT) || k_analog_stick_deadzone_pos_x < stick_x) {
        player->yaw += GATLING_TURN_SPEED;
    }
}
