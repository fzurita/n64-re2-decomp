typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad[0x80];
    s32 eye_x;
    s32 eye_y;
    s32 eye_z;
    s32 target_x;
    s32 target_y;
    s32 target_z;
} GfxCameraState;
extern f32 fmath_atan2f(f32, f32);
extern f32 g_analog_cam_yaw;
extern GfxCameraState g_gfx_camera_state;
void analog_cam_update_yaw(void) {
    s32 dy = g_gfx_camera_state.target_z - g_gfx_camera_state.eye_z;
    s32 dx = g_gfx_camera_state.target_x - g_gfx_camera_state.eye_x;
    g_analog_cam_yaw = fmath_atan2f((f32)dx, (f32)dy);
}
