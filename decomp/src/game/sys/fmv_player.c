/* game/sys/fmv_player.c (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

#define FMV_MOVIE_FLAG_CLEAR_BG0     0x0001
#define FMV_MOVIE_FLAG_SKIPPABLE     0x0020
#define FMV_MOVIE_FLAG_CLEAR_BG2_0   0x0040
#define FMV_MOVIE_FLAG_CLEAR_BG2_MAX 0x0080
#define FMV_MOVIE_FLAG_SCENARIO_A    0x1000
#define FMV_MOVIE_FLAG_SCENARIO_B    0x2000

#define FMV_SYS_FLAG_PLAYING         0x0200
#define FMV_SYS_FLAG_PAUSE_WORLD     0x8000

#define FMV_COMMON_FLAG_FADE_IN      0xC3
#define FMV_FADE_START_ALPHA         0x0200
#define FMV_FADE_STEP_RATE           (-0x1800)
#define FMV_FADE_CHANNEL_MASK        7
#define FMV_DISPLAY_MODE_DEFAULT     3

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

extern FmvGameState g_game_state;
extern FmvMovieDesc k_fmvplay_movie_table[];
extern volatile s32 g_fmvplay_movie_idx;
extern volatile s32 g_fmv_ovl_skip_flag;
extern volatile u32 g_fmvplay_rsp_job_kind;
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
extern void osViSwapBuffer(void *);
extern void fmvrsp_dispatch_yuv2rgb(void *, s32);
extern void fmvrsp_dispatch_fb_blend(s32, s32);
extern s32 mpeg_check_skip_button(void);
extern s32 osSendMesg(void *, s32, s32);

void fmvplay_start_movie(s32 movie_id) {
    s32 mask;
    s32 flag;
    s32 da = movie_id, db = mask;

    mask = (g_game_state.scenario_flags < 0) ? FMV_MOVIE_FLAG_SCENARIO_B : FMV_MOVIE_FLAG_SCENARIO_A;
    g_fmvplay_movie_idx = 0;
    while ((da ^= db, db ^= da, da ^= db, db ^= da, k_fmvplay_movie_table[g_fmvplay_movie_idx].movie_id != movie_id) || !(k_fmvplay_movie_table[g_fmvplay_movie_idx].flags & mask)) {
        g_fmvplay_movie_idx++;
        if (g_fmvplay_movie_idx >= k_fmvplay_movie_count) {
            break;
        }
    }
    flag = (g_fmv_ovl_skip_flag != 0 && (k_fmvplay_movie_table[g_fmvplay_movie_idx].flags & FMV_MOVIE_FLAG_SKIPPABLE));
    if (!flag) {
        g_fmv_ovl_skip_flag = 0;
        g_game_state.sys_flags = (g_game_state.sys_flags | FMV_SYS_FLAG_PLAYING) & ~FMV_SYS_FLAG_PAUSE_WORLD;
        gfx_request_screen_reset();
        pad_rumble_reset_all();
        g_pad_rumble_stop_req = 1;
    }
}

void fmvplay_finish_movie(void) {
    if (k_fmvplay_movie_table[g_fmvplay_movie_idx].flags & FMV_MOVIE_FLAG_CLEAR_BG0) {
        fade_set_bg_clear_mode(0, 0);
    }
    if (k_fmvplay_movie_table[g_fmvplay_movie_idx].flags & FMV_MOVIE_FLAG_CLEAR_BG2_0) {
        fade_set_bg_clear_mode(2, 0);
    }
    if (k_fmvplay_movie_table[g_fmvplay_movie_idx].flags & FMV_MOVIE_FLAG_CLEAR_BG2_MAX) {
        fade_set_bg_clear_mode(2, HALFWORD_MASK);
    }
    g_game_state.sys_flags &= ~FMV_SYS_FLAG_PAUSE_WORLD;
    g_game_state.sys_flags &= ~FMV_SYS_FLAG_PLAYING;
    if (bitflag_test(&g_common_flags, FMV_COMMON_FLAG_FADE_IN) != 0) {
        bitflag_clear(&g_common_flags, FMV_COMMON_FLAG_FADE_IN);
        fade_start_channel(FMV_FADE_START_ALPHA, FMV_FADE_STEP_RATE, FMV_FADE_CHANNEL_MASK, 1);
    }
}

void fmvplay_init_display_state(void) {
    osCreateMesgQueue(&g_fmvplay_rsp_done_mq, &g_fmvplay_rsp_done_msg_buf, 1);
    g_fmvplay_vblank_state = g_fmvplay_vblank_next_state = FMV_VBLANK_IDLE;
    g_fmvplay_rsp_job_kind = 0;
    g_fmvplay_vblank_ticks = 0;
    g_fmvplay_display_mode = FMV_DISPLAY_MODE_DEFAULT;
}

void fmvplay_step_vblank_pipeline(void) {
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
        g_fmvplay_vblank_next_state = FMV_VBLANK_SWAP_BUFFER;
        g_fmvplay_audio_sync_frame++;
        break;
    case FMV_VBLANK_SWAP_BUFFER:
        g_fmvplay_vblank_subcount++;
        g_fmv_ovl_fb_index ^= 1;
        osViSwapBuffer(F5_PTR(void, g_fmv_ovl_fb_addrs[g_fmv_ovl_fb_index]));
        g_fmvplay_vblank_next_state = FMV_VBLANK_HOLD_FIELDS;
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
            g_fmvplay_vblank_next_state = FMV_VBLANK_WAIT_FRAME;
        }
        break;
    case FMV_VBLANK_WAIT_FRAME:
        g_fmvplay_vblank_subcount++;
        if (g_fmvplay_frame_ready_flag != 0) {
            g_fmvplay_frame_ready_flag = 0;
            g_fmvplay_back_fb_idx = g_fmv_ovl_fb_index ^ 1;
            fmvrsp_dispatch_yuv2rgb(&g_fmv_ovl_yuv_planes, g_fmv_ovl_fb_addrs[g_fmv_ovl_fb_index ^ 1]);
            g_fmvplay_audio_sync_frame++;
            g_fmvplay_vblank_next_state = FMV_VBLANK_DISPATCH_BLEND;
        }
        break;
    }
    g_fmvplay_vblank_ticks++;
}

void fmvplay_rsp_done_callback(void) {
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
