/* game/world/screen_quake.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

typedef struct {
    u8 pad[0x19A5C];
    u32 status_flags;
} QuakeGameState;
typedef struct {
    s32 params[10];
} VideoModeEntry;
typedef struct {
    u8 pad0[3];
    u8 step_idx;
} ScreenQuakeState;

extern QuakeGameState g_game_state;
extern VideoModeEntry g_gfx_video_mode_table[];
extern s32 g_main_active_video_mode;
extern u8 k_quake_offset_small[];
extern u8 k_quake_offset_large[];
extern ScreenQuakeState g_quake_state;

extern void n64_sched_vi_configure_mode(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void screen_quake_apply_vi_offset(s32 intensity);

void screen_quake_update(void) {
    if (g_game_state.status_flags & 8) {
        screen_quake_apply_vi_offset(1);
    } else if (g_game_state.status_flags & 4) {
        screen_quake_apply_vi_offset(2);
    }
}

void screen_quake_apply_vi_offset(s32 intensity) {
    u8 idx;
    s32 off;
    s32 dx;
    s32 dy;
    VideoModeEntry *base;
    VideoModeEntry *l;

    idx = (g_quake_state.step_idx + 1) & BIT_MASK_4;
    g_quake_state.step_idx = idx;
    off = idx * 2;
    if (intensity == 1) {
        dx = k_quake_offset_small[off];
        dy = k_quake_offset_small[off + 1];
    } else {
        s32 o2 = off;
        do { dx = k_quake_offset_large[o2]; } while (0);
        dy = k_quake_offset_large[o2 + 1];
    }
    base = g_gfx_video_mode_table;
    l = &base[g_main_active_video_mode];
    n64_sched_vi_configure_mode(l->params[0], l->params[1], l->params[2], l->params[3], l->params[4], l->params[5],
                  l->params[6] - dx, l->params[7] - dx, l->params[8] - dy, l->params[9] - dy, 0, 0);
}
