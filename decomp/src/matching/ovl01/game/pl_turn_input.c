typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 pad08[0x5E];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u16 f1AC;
    u8 pad1AE[0x3B];
    u8 f1E9;
    u8 pad1EA[3];
    s8 f1ED;
    u8 pad1EE[4];
    s16 f1F2;
} Obj5791c;

typedef struct {
    u8 pad0[0x18210];
    s8 f18210;
    s8 f18211;
    u8 pad18212[0x184A];
    s32 f19A5C;
    u8 pad19A60[0x2D4];
    u16 f19D34;
    u8 pad19D36[0x7758];
    u8 f2148E;
} Global5791c;

extern f32 fmath_rsqrtf(f32);
extern s32 col_pl_check_climb_drop(s32);
extern void analog_cam_update_yaw(void);
extern void analog_pl_steer_heading(Obj5791c *, u32);
extern void sca_trigger_stairs(Obj5791c *, s32, s32);
extern Global5791c g_game_state;
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern s8 k_analog_stick_deadzone_pos_y;
extern s8 k_analog_stick_deadzone_neg_y;
extern s8 k_analog_stick_run_thresh_y;
extern s32 g_analog_stick_mag;
extern s32 g_sca_last_hit_col_ptr;

void pl_input_turn(Obj5791c *arg0, s32 arg1, s32 arg2) {
    u8 turn_spd[3] = { 80, 48, 32 };
    s32 v1;
    s32 stick_x;

    if (((u8 *)arg0)[6] == 0 || arg0->f1E9 == 0) {
        s32 hp = arg0->f1F2;
        s32 old = arg0->f1ED;
        arg0->f1ED = 0;
        if (hp < 0x65) {
            arg0->f1ED = 1;
        }
        if (g_game_state.f19D34 != 0) {
            arg0->f1ED = 1;
        }
        if (hp < 0x15) {
            arg0->f1ED = 2;
        }
        if (old != arg0->f1ED) {
            ((u8 *)arg0)[6] = 0;
        }
    }
    stick_x = g_game_state.f18210;
    if (!(arg1 & 0xA) && stick_x >= k_analog_stick_deadzone_neg_x && k_analog_stick_deadzone_pos_x >= stick_x) {
        analog_cam_update_yaw();
        arg0->f04 = 0x01000000;
    }
    if (g_game_state.f2148E < 2) {
        v1 = g_game_state.f18211;
    } else {
        s32 tmp;
        f32 sq;
        tmp = g_game_state.f18210 * g_game_state.f18210;
        v1 = g_game_state.f18211;
        sq = (f32)(tmp + v1 * v1);
        v1 = g_analog_stick_mag = (s32)(sq * fmath_rsqrtf(sq));
    }
    if ((arg1 & 4) && v1 < k_analog_stick_deadzone_neg_y) {
        arg0->f04 = 0x01030000;
    }
    if ((arg1 & 1) || k_analog_stick_deadzone_pos_y < v1) {
        arg0->f04 = 0x01010000;
        if (((arg1 & 0x200) || k_analog_stick_run_thresh_y < v1) && !(g_game_state.f19A5C & 0x2000)) {
            arg0->f04 = 0x01020000;
        }
    }
    if (arg1 & 2) {
        arg0->f66 += turn_spd[arg0->f1ED];
    } else if (arg1 & 8) {
        arg0->f66 -= turn_spd[arg0->f1ED];
    } else {
        analog_pl_steer_heading(arg0, turn_spd[arg0->f1ED]);
    }
    if ((arg1 & 0x80) || (arg2 & 0x80)) {
        if (arg0->f1AC & 0x10) {
            sca_trigger_stairs(arg0, 0x1C2, g_sca_last_hit_col_ptr);
            return;
        }
        if (col_pl_check_climb_drop(((u8 *)arg0)[8] + 4) != 0) {
            return;
        }
        if (arg2 & 0x80) {
            g_game_state.f19A5C |= 0x200000;
        }
    }
    if ((arg1 & 0x100) && (arg0->f1AA & 0xFFF)) {
        arg0->f04 = 0x01050000;
    }
}
