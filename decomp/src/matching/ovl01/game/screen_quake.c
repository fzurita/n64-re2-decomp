/* Merged Pure-C TU: ovl01/game/ovl01_mod_199 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x19A5C];
    u32 f19A5C;
} S_800c76b0;
typedef struct {
    s32 f[10];
} Light74fbc;
typedef struct {
    u8 pad0[3];
    u8 f3;
} S_80115420;

extern S_800c76b0 g_game_state;
extern Light74fbc g_gfx_video_mode_table[];
extern s32 g_main_active_video_mode;
extern u8 k_quake_offset_small[];
extern u8 k_quake_offset_large[];
extern S_80115420 g_quake_state;

extern void n64_sched_vi_configure_mode(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void screen_quake_apply_vi_offset(s32 arg0);

void screen_quake_update(void) {
    if (g_game_state.f19A5C & 8) {
        screen_quake_apply_vi_offset(1);
    } else if (g_game_state.f19A5C & 4) {
        screen_quake_apply_vi_offset(2);
    }
}

void screen_quake_apply_vi_offset(s32 arg0) {
    u8 idx;
    s32 off;
    s32 dx;
    s32 dy;
    Light74fbc *base;
    Light74fbc *l;

    idx = (g_quake_state.f3 + 1) & 0xF;
    g_quake_state.f3 = idx;
    off = idx * 2;
    if (arg0 == 1) {
        dx = k_quake_offset_small[off];
        dy = k_quake_offset_small[off + 1];
    } else {
        s32 o2 = off;
        do { dx = k_quake_offset_large[o2]; } while (0);
        dy = k_quake_offset_large[o2 + 1];
    }
    base = g_gfx_video_mode_table;
    l = &base[g_main_active_video_mode];
    n64_sched_vi_configure_mode(l->f[0], l->f[1], l->f[2], l->f[3], l->f[4], l->f[5],
                  l->f[6] - dx, l->f[7] - dx, l->f[8] - dy, l->f[9] - dy, 0, 0);
}
