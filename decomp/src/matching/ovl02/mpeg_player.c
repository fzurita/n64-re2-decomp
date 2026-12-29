/* Merged Pure-C TU: ovl02/ovl02_mod_09 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s32 w[20];
} Copy80;
typedef struct {
    u8 pad0[8];
    u16 width;
    u16 height;
    u8 padC[0x112 - 0xC];
} FmvMovieDims;
typedef struct {
    u32 cap;
    u32 *buf;
    u32 head;
    u32 tail;
} RingBuf;
typedef struct {
    u8 pad0[0x19A3C];
    u32 system_flags;
} GameState;
typedef struct {
    u8 pad0[0xC];
    s16 clip_ids[0x28];
    u8 clip_flags[0x28];
    u8 clip_frame_rates[0x28];
    u8 padAC[0x66];
} MovieEntry;

extern s32 g_os_tv_type;
extern Copy80 k_vi_mode_ntsc_lpn2;
extern Copy80 k_vi_mode_mpal_lpn2;
extern Copy80 g_n64_sched_vi_mode_pending;
extern Copy80 g_n64_sched_vi_mode_active;
extern volatile s32 g_fmvplay_movie_idx;
extern s32 g_pad_ring_mgr;
extern volatile s32 g_z104_heap_base;
extern s32 g_gfx_cur_fb_idx;
extern GameState g_game_state;
extern s32 g_mpeg_last_fb_addr;
extern s32 g_gfx_bg_zbuf_scratch_addr;
extern s32 g_fmvplay_display_mode;
extern s32 g_mpeg_fb_addrs[];
extern volatile u8 g_mpeg_fb_idx;
extern volatile s32 g_mpeg_clip_segment_idx;
extern volatile s32 g_mpeg_speech_cue_idx;
extern volatile s32 g_mpeg_bgm_cue_idx;
extern volatile s32 g_mpeg_skip_requested;
extern volatile s32 g_mpeg_cur_speech_handle;
extern volatile s32 g_mpeg_prev_speech_handle;
extern volatile s32 g_mpeg_cur_bgm_handle;
extern s32 g_mpeg_saved_video_mode;
extern volatile s32 g_mpeg_fb_pillarbox_cleared[2];

extern void osViSetMode();
extern s32 osViSetSpecialFeatures();
extern s32 pad_ring_get_port();
extern s32 pad_ring_poll_all();
extern s32 rom_archive_get_unpacked_size(s32);
extern s32 gfx_get_video_mode_idx(void);
extern void gfx_apply_video_mode_entry(s32);
extern void fmvplay_finish_movie(void);
extern void fmvplay_init_display_state(void);
extern void mpeg_clip_open(s32);
extern void mpeg_audio_stop_all(void);
extern void mpeg_decode_clip_loop(s32, s32, s32);

void mpeg_setup_vi_mode(s32 arg0, s32 arg1) {
    Copy80 mode;
    Copy80 *src;

    if (g_os_tv_type == 2) {
        src = &k_vi_mode_mpal_lpn2;
    } else {
        src = &k_vi_mode_ntsc_lpn2;
    }
    mode = *src;
    mode.w[2] = 0x108;
    mode.w[10] = 0x838;
    mode.w[15] = 0x418;
    mode.w[8] = 0x1A6;
    mode.w[11] = 0x300;
    mode.w[16] = 0x300;
    mode.w[7] = 0x6802F0;
    mode.w[12] = 0x7301AD;
    mode.w[17] = 0x7501AF;
    g_n64_sched_vi_mode_pending = mode;
}

void mpeg_apply_vi_mode(void) {
    extern FmvMovieDims k_fmvplay_movie_table[];

    mpeg_setup_vi_mode(k_fmvplay_movie_table[g_fmvplay_movie_idx].width, k_fmvplay_movie_table[g_fmvplay_movie_idx].height);
    g_n64_sched_vi_mode_active = g_n64_sched_vi_mode_pending;
    osViSetMode(&g_n64_sched_vi_mode_active);
    osViSetSpecialFeatures(2);
    osViSetSpecialFeatures(8);
    osViSetSpecialFeatures(0x20);
    osViSetSpecialFeatures(0x40);
}

void mpeg_init_pad_handle(void) {
    extern s32 g_mpeg_pad_ring_buf;

    *(s32 *)((s32)&g_mpeg_pad_ring_buf) = pad_ring_get_port(g_pad_ring_mgr, 0);
}

u32 mpeg_check_skip_button(void) {
    extern RingBuf **g_mpeg_pad_ring_buf;

    RingBuf *rb;
    u32 t1, t0, a3, v0, a1, a0;
    s32 idx;
    u16 *v1;
    u32 mask;

    pad_ring_poll_all(g_pad_ring_mgr);
    rb = *g_mpeg_pad_ring_buf;
    t1 = rb->tail;
    t0 = rb->head;
    mask = 0x1000;
    for (a3 = 0; ; a3++) {
        s32 flag;
        if (t1 == t0) {
            v0 = 0;
        } else if (t0 < t1) {
            v0 = t1 - t0;
        } else {
            v0 = rb->cap - (t0 - t1);
        }
        v1 = NULL;
        if (v0 >= a3) {
            a1 = rb->tail;
            a0 = a3 + 1;
            if (a1 < a0) {
                idx = rb->cap - (a0 - a1);
            } else {
                idx = a1 - a0;
            }
            v1 = (u16 *)&rb->buf[idx];
        }
        if (v1 != NULL) {
            flag = (u16)(v1[1] & mask);
        } else {
            flag = 0;
        }
        if (flag == 0) {
            break;
        }
    }
    return a3;
}

void mpeg_play_movie(void) {
    extern MovieEntry k_fmvplay_movie_table[];

    s32 flag;
    s32 mode;
    s32 cont;

    g_mpeg_saved_video_mode = gfx_get_video_mode_idx();
    g_mpeg_fb_pillarbox_cleared[1] = 0;
    g_mpeg_fb_pillarbox_cleared[0] = 0;
    g_z104_heap_base = g_gfx_bg_zbuf_scratch_addr;
    g_mpeg_clip_segment_idx = 0;
    g_mpeg_speech_cue_idx = 0;
    g_mpeg_bgm_cue_idx = 0;
    g_mpeg_cur_speech_handle = -1;
    g_mpeg_prev_speech_handle = -1;
    g_mpeg_cur_bgm_handle = -1;
    g_mpeg_fb_idx = (g_gfx_cur_fb_idx != 0);
    mpeg_init_pad_handle();
    fmvplay_init_display_state();
    g_game_state.system_flags |= 0x8000;
    do {
        flag = 0;
        if (k_fmvplay_movie_table[g_fmvplay_movie_idx].clip_ids[g_mpeg_clip_segment_idx] == -1 ||
            rom_archive_get_unpacked_size(k_fmvplay_movie_table[g_fmvplay_movie_idx].clip_ids[g_mpeg_clip_segment_idx]) == 0) {
            flag = 1;
        }
        if (flag != 0) {
            s32 idx;
            k_fmvplay_movie_table[g_fmvplay_movie_idx].clip_ids[g_mpeg_clip_segment_idx] = 0x9AF;
            idx = g_mpeg_clip_segment_idx;
            k_fmvplay_movie_table[g_fmvplay_movie_idx].clip_frame_rates[idx] = 0x10;
        }
        mpeg_clip_open(k_fmvplay_movie_table[g_fmvplay_movie_idx].clip_ids[g_mpeg_clip_segment_idx]);
        if (g_mpeg_clip_segment_idx == 0) {
            mode = 1;
        } else {
            s32 last = 0;
            if (k_fmvplay_movie_table[g_fmvplay_movie_idx].clip_ids[g_mpeg_clip_segment_idx + 1] == -1 ||
                g_mpeg_clip_segment_idx + 1 == 0x28) {
                last = 1;
            }
            mode = last ? 4 : 2;
        }
        mpeg_decode_clip_loop(mode, k_fmvplay_movie_table[g_fmvplay_movie_idx].clip_frame_rates[g_mpeg_clip_segment_idx], k_fmvplay_movie_table[g_fmvplay_movie_idx].clip_flags[g_mpeg_clip_segment_idx]);
        g_mpeg_clip_segment_idx++;
        cont = 0;
        if (g_mpeg_skip_requested == 0) {
            cont = (k_fmvplay_movie_table[g_fmvplay_movie_idx].clip_ids[g_mpeg_clip_segment_idx] != -1);
        }
    } while (cont != 0);
    mpeg_audio_stop_all();
    g_mpeg_last_fb_addr = g_mpeg_fb_addrs[g_mpeg_fb_idx];
    fmvplay_finish_movie();
    gfx_apply_video_mode_entry(g_mpeg_saved_video_mode);
    g_fmvplay_display_mode = 4;
}
