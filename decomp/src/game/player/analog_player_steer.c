/* @rodata_f32 0x3fc90ff9=k_steer_half_pi_f32 0x45800000=k_steer_angle_unit_f32 0x40c90f28=k_steer_two_pi_f32 */
/* @rodata_f64 0x3ff92209aaa3ad19=k_steer_half_pi_f64 */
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

#define ANALOG_STICK_AXIS_HALF_RANGE 0x80
#define ANALOG_STICK_DEADZONE_SCALE  16

typedef struct {
    u8 pad0[0x66];
    u16 yaw;
} PlayerSteerWork;

typedef struct {
    u8 pad0[0x18210];
    s8 stick_x;
    s8 stick_y;
    u8 pad18212[0x927C];
    u8 control_mode;
} GameStateSteer;

extern f32 fmath_atan2f(f32, f32);
extern f32 fmath_rsqrtf(f32);
extern GameStateSteer g_game_state;
extern s8 k_analog_steer_turn_divisor;
extern s8 k_analog_steer_full_pos_x;
extern s8 k_analog_steer_full_neg_x;
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern s8 k_analog_stick_deadzone_pos_y;
extern s8 k_analog_stick_deadzone_neg_y;
extern s8 k_analog_stick_run_thresh_y;
extern f32 g_analog_steer_last_angle;
extern s32 g_analog_steer_turn_vel;
extern u16 g_analog_steer_turn_vel_lo;
extern f32 g_analog_cam_yaw;
extern s32 g_analog_stick_mag;

void analog_pl_steer_heading(PlayerSteerWork *player, u8 max_turn_rate)
{
    if (g_game_state.control_mode < 2) {
        s32 x = g_game_state.stick_x;
        if ((g_game_state.stick_y > k_analog_stick_run_thresh_y || g_game_state.stick_y < k_analog_stick_deadzone_neg_y) && (x > k_analog_stick_deadzone_pos_y || x < k_analog_stick_deadzone_neg_y)) {
            x *= 3;
        }
        if (x > k_analog_steer_full_pos_x) {
            g_analog_steer_turn_vel = (max_turn_rate >> 3) ? (g_analog_steer_turn_vel + (max_turn_rate >> 3)) : (g_analog_steer_turn_vel + 1);
            if (g_analog_steer_turn_vel > max_turn_rate) {
                g_analog_steer_turn_vel = max_turn_rate;
            }
        } else if (x < k_analog_steer_full_neg_x) {
            g_analog_steer_turn_vel = (max_turn_rate >> 3) ? (g_analog_steer_turn_vel - (max_turn_rate >> 3)) : (g_analog_steer_turn_vel - 1);
            if (-g_analog_steer_turn_vel > max_turn_rate) {
                g_analog_steer_turn_vel = -max_turn_rate;
            }
        } else if (x > k_analog_stick_deadzone_pos_x || x < k_analog_stick_deadzone_neg_x) {
            s32 d;
            if (x < k_analog_stick_deadzone_neg_x) {
                x -= k_analog_stick_deadzone_neg_x;
                x <<= 8;
                d = (k_analog_stick_deadzone_neg_x + ANALOG_STICK_AXIS_HALF_RANGE) / ANALOG_STICK_DEADZONE_SCALE;
            } else {
                x -= k_analog_stick_deadzone_pos_x;
                x <<= 8;
                d = (ANALOG_STICK_AXIS_HALF_RANGE - k_analog_stick_deadzone_pos_x) / ANALOG_STICK_DEADZONE_SCALE;
            }
            x /= d;
            x *= max_turn_rate;
            x /= k_analog_steer_turn_divisor;
            x >>= 8;
            g_analog_steer_turn_vel = x;
        } else {
            g_analog_steer_turn_vel = 0;
        }
        player->yaw += g_analog_steer_turn_vel_lo;
    } else {
        s32 y = -g_game_state.stick_y;
        s32 x = g_game_state.stick_x;
        f32 ang = fmath_atan2f((f32)y, (f32)x) - 1.5708f;
        f32 d2 = (f32)(x * x + y * y);
        f32 len = d2 * fmath_rsqrtf(d2);
        g_analog_steer_last_angle = ang;
        g_analog_stick_mag = (s32)len;
        player->yaw = (s32)(((f32)((f64)(g_analog_cam_yaw + ang) + 1.57081) * 4096.0f) / 6.2831f);
    }
}
