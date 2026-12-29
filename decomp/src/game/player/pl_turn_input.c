#include "re2_constants.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

#define PL_TURN_SPD_FINE        80
#define PL_TURN_SPD_CAUTION     48
#define PL_TURN_SPD_DANGER      32
#define PL_HP_CAUTION_THRESH    0x65
#define PL_HP_DANGER_THRESH     0x15
#define PL_BTN_FORWARD          0x001
#define PL_BTN_TURN_LEFT        0x002
#define PL_BTN_BACKWARD         0x004
#define PL_BTN_TURN_RIGHT       0x008
#define PL_BTN_TURN_MASK        (PL_BTN_TURN_LEFT | PL_BTN_TURN_RIGHT)
#define PL_BTN_ACTION           0x080
#define PL_BTN_AIM              0x100
#define PL_BTN_RUN              0x200
#define PL_COL_FLAG_STAIRS      0x10
#define PL_STAIRS_TRIGGER_DIST  0x1C2
#define PL_EQUIP_WEAPON_MASK    0xFFF
#define GS_STATUS_NO_RUN        0x2000
#define GS_STATUS_ACTION_TRIG   0x200000
#define PL_RTN_WALK_BACK        0x01030000
#define PL_RTN_AIM              0x01050000

typedef struct {
    u8 pad0[4];
    s32 state_word;
    u8 pad08[0x5E];
    u16 rot_y;
    u8 pad68[0x142];
    u16 equip_flags;
    u16 col_flags;
    u8 pad1AE[0x3B];
    u8 anim_frame;
    u8 pad1EA[3];
    s8 health_tier;
    u8 pad1EE[4];
    s16 hp;
} PlayerTurnActor;

typedef struct {
    u8 pad0[0x18210];
    s8 stick_x;
    s8 stick_y;
    u8 pad18212[0x184A];
    s32 status_flags;
    u8 pad19A60[0x2D4];
    u16 poison_timer;
    u8 pad19D36[0x7758];
    u8 control_mode;
} PlayerInputGameState;

extern f32 fmath_rsqrtf(f32);
extern s32 col_pl_check_climb_drop(s32);
extern void analog_cam_update_yaw(void);
extern void analog_pl_steer_heading(PlayerTurnActor *, u32);
extern void sca_trigger_stairs(PlayerTurnActor *, s32, s32);
extern PlayerInputGameState g_game_state;
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern s8 k_analog_stick_deadzone_pos_y;
extern s8 k_analog_stick_deadzone_neg_y;
extern s8 k_analog_stick_run_thresh_y;
extern s32 g_analog_stick_mag;
extern s32 g_sca_last_hit_col_ptr;

void pl_input_turn(PlayerTurnActor *player, s32 btn_held, s32 btn_trig) {
    u8 turn_spd[3] = { PL_TURN_SPD_FINE, PL_TURN_SPD_CAUTION, PL_TURN_SPD_DANGER };
    s32 v1;
    s32 stick_x;

    if (((u8 *)player)[6] == 0 || player->anim_frame == 0) {
        s32 hp = player->hp;
        s32 old = player->health_tier;
        player->health_tier = 0;
        if (hp < PL_HP_CAUTION_THRESH) {
            player->health_tier = 1;
        }
        if (g_game_state.poison_timer != 0) {
            player->health_tier = 1;
        }
        if (hp < PL_HP_DANGER_THRESH) {
            player->health_tier = 2;
        }
        if (old != player->health_tier) {
            ((u8 *)player)[6] = 0;
        }
    }
    stick_x = g_game_state.stick_x;
    if (!(btn_held & PL_BTN_TURN_MASK) && stick_x >= k_analog_stick_deadzone_neg_x && k_analog_stick_deadzone_pos_x >= stick_x) {
        analog_cam_update_yaw();
        player->state_word = RE2_RTN_MOVE_0;
    }
    if (g_game_state.control_mode < 2) {
        v1 = g_game_state.stick_y;
    } else {
        s32 tmp;
        f32 sq;
        tmp = g_game_state.stick_x * g_game_state.stick_x;
        v1 = g_game_state.stick_y;
        sq = (f32)(tmp + v1 * v1);
        v1 = g_analog_stick_mag = (s32)(sq * fmath_rsqrtf(sq));
    }
    if ((btn_held & PL_BTN_BACKWARD) && v1 < k_analog_stick_deadzone_neg_y) {
        player->state_word = PL_RTN_WALK_BACK;
    }
    if ((btn_held & PL_BTN_FORWARD) || k_analog_stick_deadzone_pos_y < v1) {
        player->state_word = RE2_RTN_MOVE_1;
        if (((btn_held & PL_BTN_RUN) || k_analog_stick_run_thresh_y < v1) && !(g_game_state.status_flags & GS_STATUS_NO_RUN)) {
            player->state_word = RE2_RTN_MOVE_2;
        }
    }
    if (btn_held & PL_BTN_TURN_LEFT) {
        player->rot_y += turn_spd[player->health_tier];
    } else if (btn_held & PL_BTN_TURN_RIGHT) {
        player->rot_y -= turn_spd[player->health_tier];
    } else {
        analog_pl_steer_heading(player, turn_spd[player->health_tier]);
    }
    if ((btn_held & PL_BTN_ACTION) || (btn_trig & PL_BTN_ACTION)) {
        if (player->col_flags & PL_COL_FLAG_STAIRS) {
            sca_trigger_stairs(player, PL_STAIRS_TRIGGER_DIST, g_sca_last_hit_col_ptr);
            return;
        }
        if (col_pl_check_climb_drop(((u8 *)player)[8] + 4) != 0) {
            return;
        }
        if (btn_trig & PL_BTN_ACTION) {
            g_game_state.status_flags |= GS_STATUS_ACTION_TRIG;
        }
    }
    if ((btn_held & PL_BTN_AIM) && (player->equip_flags & PL_EQUIP_WEAPON_MASK)) {
        player->state_word = PL_RTN_AIM;
    }
}
