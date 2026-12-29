typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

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
    u8 turn_spd[3] = { 80, 48, 32 };
    s32 v1;
    s32 stick_x;

    if (((u8 *)player)[6] == 0 || player->anim_frame == 0) {
        s32 hp = player->hp;
        s32 old = player->health_tier;
        player->health_tier = 0;
        if (hp < 0x65) {
            player->health_tier = 1;
        }
        if (g_game_state.poison_timer != 0) {
            player->health_tier = 1;
        }
        if (hp < 0x15) {
            player->health_tier = 2;
        }
        if (old != player->health_tier) {
            ((u8 *)player)[6] = 0;
        }
    }
    stick_x = g_game_state.stick_x;
    if (!(btn_held & 0xA) && stick_x >= k_analog_stick_deadzone_neg_x && k_analog_stick_deadzone_pos_x >= stick_x) {
        analog_cam_update_yaw();
        player->state_word = 0x01000000;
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
    if ((btn_held & 4) && v1 < k_analog_stick_deadzone_neg_y) {
        player->state_word = 0x01030000;
    }
    if ((btn_held & 1) || k_analog_stick_deadzone_pos_y < v1) {
        player->state_word = 0x01010000;
        if (((btn_held & 0x200) || k_analog_stick_run_thresh_y < v1) && !(g_game_state.status_flags & 0x2000)) {
            player->state_word = 0x01020000;
        }
    }
    if (btn_held & 2) {
        player->rot_y += turn_spd[player->health_tier];
    } else if (btn_held & 8) {
        player->rot_y -= turn_spd[player->health_tier];
    } else {
        analog_pl_steer_heading(player, turn_spd[player->health_tier]);
    }
    if ((btn_held & 0x80) || (btn_trig & 0x80)) {
        if (player->col_flags & 0x10) {
            sca_trigger_stairs(player, 0x1C2, g_sca_last_hit_col_ptr);
            return;
        }
        if (col_pl_check_climb_drop(((u8 *)player)[8] + 4) != 0) {
            return;
        }
        if (btn_trig & 0x80) {
            g_game_state.status_flags |= 0x200000;
        }
    }
    if ((btn_held & 0x100) && (player->equip_flags & 0xFFF)) {
        player->state_word = 0x01050000;
    }
}
