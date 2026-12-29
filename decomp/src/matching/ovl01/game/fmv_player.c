/* Merged Pure-C TU: ovl01/game/ovl01_mod_248 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef enum FmvVblankState {
    FMV_VBLANK_IDLE = 0,
    FMV_VBLANK_DISPATCH_BLEND = 1,
    FMV_VBLANK_SWAP_BUFFER = 2,
    FMV_VBLANK_HOLD_FIELDS = 3,
    FMV_VBLANK_WAIT_FRAME = 4
} FmvVblankState;

typedef enum FmvRspJobKind {
    FMV_RSP_JOB_YUV2RGB_SYNC = 1,
    FMV_RSP_JOB_FB_BLEND = 2,
    FMV_RSP_JOB_ASYNC_COMPLETE = 4
} FmvRspJobKind;

typedef struct {
    u8 pad0[0x19A3C];
    u32 sys_flags;
    u8 pad1[0x1C];
    s32 scenario_flags;
} FmvGameState;
typedef struct {
    u16 movie_id;
    u16 flags;
    u8 pad4[0x10E];
} FmvMovieDesc;
typedef struct {
    u8 pad_0[0x2];
    u16 flags;
    u8 pad_end[0x10E];
} FmvFinishMovieDesc;
typedef struct {
    u8 pad0[0x19A3C];
    u32 sys_flags;
} FmvFinishGameState;

extern s32 g_pad_rumble_stop_req;
extern s32 k_fmvplay_movie_count;
extern s32 g_common_flags;
extern volatile s32 g_fmvplay_display_mode;
extern volatile s32 g_fmvplay_vblank_state;
extern volatile s32 g_fmvplay_vblank_next_state;
extern s32 g_fmvplay_rsp_done_mq;
extern volatile s32 g_fmvplay_vblank_ticks;
extern s32 g_fmvplay_rsp_done_msg_buf;
extern volatile s32 g_fmvplay_vblank_subcount;
extern volatile s32 g_fmvplay_frame_ready_flag;
extern volatile s32 g_fmvplay_audio_sync_frame;
extern volatile s32 g_fmvplay_hold_fields_rem;
extern volatile s32 g_fmvplay_back_fb_idx;
extern s32 g_fmv_ovl_fb_addrs[];
extern volatile u8 g_fmv_ovl_fb_index;
extern s32 g_fmv_ovl_yuv_planes;

extern void gfx_request_screen_reset(void);
extern void pad_rumble_reset_all(void);
extern void fade_set_bg_clear_mode(s32, s32);
extern void fade_start_channel(s32, s32, s32, s32);
extern void bitflag_clear(void *, s32);
extern s32 bitflag_test(void *, s32);
extern void osCreateMesgQueue(void *, void *, s32);
extern void osViSwapBuffer(s32);
extern void fmvrsp_dispatch_yuv2rgb(void *, s32);
extern void fmvrsp_dispatch_fb_blend(s32, s32);
extern s32 mpeg_check_skip_button(void);
extern void osSendMesg(void *, s32, s32);

void fmvplay_start_movie(s32 arg0) {
    extern FmvGameState g_game_state;
    extern volatile s32 g_fmvplay_movie_idx;
    extern FmvMovieDesc k_fmvplay_movie_table[];
    extern s32 g_fmv_ovl_skip_flag;

    s32 mask;
    s32 flag;
    s32 da = arg0, db = mask;

    mask = (g_game_state.scenario_flags < 0) ? 0x2000 : 0x1000;
    g_fmvplay_movie_idx = 0;
    while ((da ^= db, db ^= da, da ^= db, db ^= da, k_fmvplay_movie_table[g_fmvplay_movie_idx].movie_id != arg0) || !(k_fmvplay_movie_table[g_fmvplay_movie_idx].flags & mask)) {
        g_fmvplay_movie_idx++;
        if (g_fmvplay_movie_idx >= k_fmvplay_movie_count) {
            break;
        }
    }
    flag = (g_fmv_ovl_skip_flag != 0 && (k_fmvplay_movie_table[g_fmvplay_movie_idx].flags & 0x20));
    if (!flag) {
        g_fmv_ovl_skip_flag = 0;
        g_game_state.sys_flags = (g_game_state.sys_flags | 0x200) & ~0x8000;
        gfx_request_screen_reset();
        pad_rumble_reset_all();
        g_pad_rumble_stop_req = 1;
    }
}

void fmvplay_finish_movie(void) {
    extern FmvFinishGameState g_game_state;
    extern s32 g_fmvplay_movie_idx;
    extern FmvFinishMovieDesc k_fmvplay_movie_table[];

    if (k_fmvplay_movie_table[g_fmvplay_movie_idx].flags & 1) {
        fade_set_bg_clear_mode(0, 0);
    }
    if (k_fmvplay_movie_table[g_fmvplay_movie_idx].flags & 0x40) {
        fade_set_bg_clear_mode(2, 0);
    }
    if (k_fmvplay_movie_table[g_fmvplay_movie_idx].flags & 0x80) {
        fade_set_bg_clear_mode(2, 0xFFFF);
    }
    g_game_state.sys_flags &= ~0x8000;
    g_game_state.sys_flags &= ~0x200;
    if (bitflag_test(&g_common_flags, 0xC3) != 0) {
        bitflag_clear(&g_common_flags, 0xC3);
        fade_start_channel(0x200, -0x1800, 7, 1);
    }
}

void fmvplay_init_display_state(void) {
    extern volatile s32 g_fmvplay_rsp_job_kind;

    osCreateMesgQueue(&g_fmvplay_rsp_done_mq, &g_fmvplay_rsp_done_msg_buf, 1);
    g_fmvplay_vblank_state = g_fmvplay_vblank_next_state = 0;
    g_fmvplay_rsp_job_kind = 0;
    g_fmvplay_vblank_ticks = 0;
    g_fmvplay_display_mode = 3;
}

void fmvplay_step_vblank_pipeline(void) {
    extern volatile s32 g_fmvplay_rsp_job_kind;
    extern volatile s32 g_fmv_ovl_skip_flag;

    s32 state;

    g_fmvplay_vblank_state = g_fmvplay_vblank_next_state;
    state = g_fmvplay_vblank_state;
    switch (state) {
    case FMV_VBLANK_IDLE:
        g_fmvplay_audio_sync_frame = 0;
        g_fmvplay_hold_fields_rem = 0;
        break;
    case FMV_VBLANK_DISPATCH_BLEND:
        while (g_fmvplay_rsp_job_kind != 0) {
        }
        fmvrsp_dispatch_fb_blend(g_fmv_ovl_fb_addrs[g_fmv_ovl_fb_index ^ 1], g_fmv_ovl_fb_addrs[g_fmv_ovl_fb_index]);
        g_fmvplay_vblank_subcount = 0;
        g_fmvplay_vblank_next_state = 2;
        g_fmvplay_audio_sync_frame++;
        break;
    case FMV_VBLANK_SWAP_BUFFER:
        g_fmvplay_vblank_subcount++;
        g_fmv_ovl_fb_index ^= 1;
        osViSwapBuffer(g_fmv_ovl_fb_addrs[g_fmv_ovl_fb_index]);
        g_fmvplay_vblank_next_state = 3;
        break;
    case FMV_VBLANK_HOLD_FIELDS:
        g_fmvplay_vblank_subcount = 0;
        if (g_fmvplay_hold_fields_rem != 0) {
            if (mpeg_check_skip_button() != 0) {
                g_fmv_ovl_skip_flag = 1;
                g_fmvplay_hold_fields_rem = 0;
            } else {
                if (!(g_fmvplay_hold_fields_rem & 1)) {
                    g_fmvplay_audio_sync_frame++;
                }
                g_fmvplay_hold_fields_rem--;
            }
        } else {
            g_fmvplay_vblank_next_state = 4;
        }
        break;
    case FMV_VBLANK_WAIT_FRAME:
        g_fmvplay_vblank_subcount++;
        if (g_fmvplay_frame_ready_flag != 0) {
            g_fmvplay_frame_ready_flag = 0;
            g_fmvplay_back_fb_idx = g_fmv_ovl_fb_index ^ 1;
            fmvrsp_dispatch_yuv2rgb(&g_fmv_ovl_yuv_planes, g_fmv_ovl_fb_addrs[g_fmv_ovl_fb_index ^ 1]);
            g_fmvplay_audio_sync_frame++;
            g_fmvplay_vblank_next_state = 1;
        }
        break;
    }
    g_fmvplay_vblank_ticks++;
}

void fmvplay_rsp_done_callback(void) {
    extern volatile u32 g_fmvplay_rsp_job_kind;

    switch (g_fmvplay_rsp_job_kind) {
    case FMV_RSP_JOB_YUV2RGB_SYNC:
        osSendMesg(&g_fmvplay_rsp_done_mq, 0, 0);
        g_fmvplay_rsp_job_kind = 0;
        break;
    case FMV_RSP_JOB_FB_BLEND:
        g_fmvplay_rsp_job_kind = 0;
        break;
    case FMV_RSP_JOB_ASYNC_COMPLETE:
        g_fmvplay_rsp_job_kind = 0;
        break;
    }
}
