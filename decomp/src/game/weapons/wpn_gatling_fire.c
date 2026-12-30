#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"

#define GATLING_ANIM_SPINUP      RE2_BE4(0x0A000700)
#define GATLING_ANIM_FIRE_LOOP   RE2_BE4(0x0B000700)
#define GATLING_ANIM_WIND_DOWN   RE2_BE4(0x0D000700)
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
#define PL_WPN_STATE_AIM_IDLE    RE2_BE2(0x100)
#define PL_WPN_STATE_REFIRE      RE2_BE2(0x201)
#define PL_WPN_STATE_LOWER       RE2_BE2(0x300)
#define PL_WPN_STATE_RELOAD      RE2_BE2(0x400)
#define GATLING_TURN_SPEED       8

typedef struct {
    u32 a;
    u32 b;
} WpnHitConeParam;

typedef struct {
    u8 small_dur;
    u8 large_dur;
    u8 strength;
    u8 ramp_start;
    u8 ramp_end;
    u8 ramp_dur;
} WpnFireRumbleParam;

extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void wpn_reset_hit_seq(Re2Actor *, WpnHitConeParam *);
extern s32 wpn_check_hit_enemies(Re2Actor *, s32, WpnHitConeParam *);
extern void wpn_trigger_gatling_spin(Re2Actor *);
extern void wpn_spawn_water_splash_ring(Re2Actor *);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern s32 skelanim_step_euler_keyframe(Re2Actor *, void *, void *, u32);
extern s32 statmenu_has_weapon_ammo(s32);
extern u8 statmenu_can_reload_equipped(void);

extern Re2GameState g_game_state;
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern WpnHitConeParam k_wpn_hit_cone_params[][3];
extern WpnFireRumbleParam k_wpn_fire_rumble_params[];
extern u8 k_wpn_aim_pitch_to_cone_idx[];
typedef void (*k_wpn_fire_fx_handler_table_PcFn)(Re2Actor *);
extern RE2_FPTR_CELL(k_wpn_fire_fx_handler_table_PcFn) k_wpn_fire_fx_handler_table[];
typedef void (*k_wpn_fire_end_handler_table_PcFn)(Re2Actor *);
extern RE2_FPTR_CELL(k_wpn_fire_end_handler_table_PcFn) k_wpn_fire_end_handler_table[];

enum GatlingFireStep {
    GATLING_FIRE_START          = 0,
    GATLING_FIRE_SPINUP         = 1,
    GATLING_FIRE_LOOP           = 2,
    GATLING_FIRE_WIND_DOWN_INIT = 3,
    GATLING_FIRE_WIND_DOWN      = 4,
    GATLING_FIRE_DONE           = 5
};

void wpn_action_fire_gatling(Re2Actor *player, s32 anim_hdr, s32 anim_data, s32 input_bits) {
    u8 mode = 2;
    s32 stick_x;

    switch (player->routine.bytes.routine_3) {
    case GATLING_FIRE_START:
        player->anim_state.s_word = GATLING_ANIM_SPINUP;
        player->target_dist |= PL_ACTION_FIRING;
        RE2_FPTR_GET(k_wpn_fire_fx_handler_table[(player->status_flags & WPN_ID_MASK) - 1], k_wpn_fire_fx_handler_table_PcFn)(player);
        wpn_reset_hit_seq(player, &k_wpn_hit_cone_params[player->status_flags & WPN_ID_MASK][k_wpn_aim_pitch_to_cone_idx[mode]]);
        player->routine.bytes.routine_3 = GATLING_FIRE_SPINUP;
        sndmgr_queue_sfx_3d(SFX_GATLING_FIRE_START, &player->pos_x);
        pad_rumble_add_ramp(GATLING_RUMBLE_DURATION, 0, k_wpn_fire_rumble_params[(player->status_flags & WPN_ID_MASK) - 2].strength, 0);
    case GATLING_FIRE_SPINUP:
        wpn_trigger_gatling_spin(player);
        if (skelanim_step_euler_keyframe(player, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), GATLING_ANIM_STEP_SPEED) != 0) {
            player->anim_state.s_word = GATLING_ANIM_FIRE_LOOP;
            player->routine.bytes.routine_3 = GATLING_FIRE_LOOP;
        }
        break;
    case GATLING_FIRE_LOOP:
        wpn_trigger_gatling_spin(player);
        g_game_state.hud_flg |= 1;
        {
            s32 w = player->status_flags & WPN_ID_MASK;
            wpn_check_hit_enemies(player, ((w - 1) << 16) | (mode & BYTE_MASK), &k_wpn_hit_cone_params[w][k_wpn_aim_pitch_to_cone_idx[mode & BYTE_MASK]]);
        }
        skelanim_step_euler_keyframe(player, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), GATLING_ANIM_STEP_SPEED);
        RE2_FPTR_GET(k_wpn_fire_end_handler_table[(player->status_flags & WPN_ID_MASK) - 1], k_wpn_fire_end_handler_table_PcFn)(player);
        if (!(input_bits & PL_INPUT_AIM)) {
            player->routine.s16s.lo = PL_WPN_STATE_LOWER;
            sndmgr_queue_sfx_3d(SFX_GATLING_WIND_DOWN, &player->pos_x);
            return;
        }
        if (!(input_bits & PL_INPUT_FIRE)) {
            player->routine.bytes.routine_3 = GATLING_FIRE_WIND_DOWN_INIT;
            return;
        }
        if (player->water_y != 0 && player->water_y < player->ground_y && !(player->anim_state.bytes.routine_1 & 3)) {
            wpn_spawn_water_splash_ring(player);
        }
        break;
    case GATLING_FIRE_WIND_DOWN_INIT:
        player->anim_state.s_word = GATLING_ANIM_WIND_DOWN;
        player->routine.bytes.routine_3 = GATLING_FIRE_WIND_DOWN;
        player->vel_x = 0;
        sndmgr_queue_sfx_3d(SFX_GATLING_WIND_DOWN, &player->pos_x);
    case GATLING_FIRE_WIND_DOWN:
        player->routine.bytes.routine_3 += skelanim_step_euler_keyframe(player, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), GATLING_ANIM_STEP_SPEED);
        if (input_bits & PL_INPUT_FIRE) {
            if (statmenu_has_weapon_ammo(player->status_flags & WPN_ID_MASK) != 0) {
                player->routine.s16s.lo = PL_WPN_STATE_REFIRE;
                return;
            }
            if (g_game_state.pad_trig_18268 & PL_INPUT_FIRE) {
                if (statmenu_can_reload_equipped() != 0) {
                    player->routine.s16s.lo = PL_WPN_STATE_RELOAD;
                } else {
                    sndmgr_queue_sfx_3d(SFX_WPN_DRY_FIRE, &player->pos_x);
                }
            }
        }
        break;
    case GATLING_FIRE_DONE:
        player->routine.s16s.lo = PL_WPN_STATE_AIM_IDLE;
        break;
    }

    stick_x = g_game_state.stick_x;
    if ((input_bits & PL_INPUT_TURN_LEFT) || stick_x < k_analog_stick_deadzone_neg_x) {
        player->rot_y.u -= GATLING_TURN_SPEED;
    }
    if ((input_bits & PL_INPUT_TURN_RIGHT) || k_analog_stick_deadzone_pos_x < stick_x) {
        player->rot_y.u += GATLING_TURN_SPEED;
    }
}
