/* fmv/mpeg_player.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "n64_pad.h"

#define OS_TV_TYPE_MPAL             2
#define FMV_VI_WIDTH_PX             0x108
#define FMV_VI_ORIGIN_EVEN          0x838
#define FMV_VI_ORIGIN_ODD           0x418
#define FMV_VI_X_SCALE              0x1A6
#define FMV_VI_Y_SCALE              0x300
#define FMV_VI_H_START              0x6802F0
#define FMV_VI_V_START_EVEN         0x7301AD
#define FMV_VI_V_START_ODD          0x7501AF
#define FMV_VI_FEAT_GAMMA_OFF       0x02
#define FMV_VI_FEAT_GAMMA_DITHER_OFF 0x08
#define FMV_VI_FEAT_DIVOT_OFF       0x20
#define FMV_VI_FEAT_DITHER_FILTER_ON 0x40
#define SYS_FLG_FMV_ACTIVE          0x8000
#define FMV_FALLBACK_CLIP_ID        0x9AF
#define FMV_FALLBACK_FRAME_RATE     0x10
#define FMV_MAX_CLIP_SEGMENTS       0x28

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
    RE2_PTR_CELL(u32) buf;
    u32 head;
    u32 tail;
} RingBuf;
typedef struct {
    u8 pad0[0x19A3C];
    u32 system_flags;
} GameState;
typedef struct {
    u8 pad0[8];
    u16 width;
    u16 height;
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
extern volatile s32 g_zlib_heap_base;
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
extern MovieEntry k_fmvplay_movie_table[];
extern RE2_PTR_CELL(RE2_PTR_CELL(RingBuf)) g_mpeg_pad_ring_buf;

extern void osViSetMode(void *);
extern void osViSetSpecialFeatures(u32);
extern void *pad_ring_get_port(void *, u32);
extern void pad_ring_poll_all(void *);
extern s32 rom_archive_get_unpacked_size(s32);
extern s32 gfx_get_video_mode_idx(void);
extern void gfx_apply_video_mode_entry(s32);
extern void fmvplay_finish_movie(void);
extern void fmvplay_init_display_state(void);
extern void mpeg_clip_open(s32);
extern void mpeg_audio_stop_all(void);
extern void mpeg_decode_clip_loop(s32, s32, s32);

void mpeg_setup_vi_mode(s32 width, s32 height) {
    Copy80 mode;
    Copy80 *src;

    if (g_os_tv_type == OS_TV_TYPE_MPAL) {
        src = &k_vi_mode_mpal_lpn2;
    } else {
        src = &k_vi_mode_ntsc_lpn2;
    }
    mode = *src;
    mode.w[2] = FMV_VI_WIDTH_PX;
    mode.w[10] = FMV_VI_ORIGIN_EVEN;
    mode.w[15] = FMV_VI_ORIGIN_ODD;
    mode.w[8] = FMV_VI_X_SCALE;
    mode.w[11] = FMV_VI_Y_SCALE;
    mode.w[16] = FMV_VI_Y_SCALE;
    mode.w[7] = FMV_VI_H_START;
    mode.w[12] = FMV_VI_V_START_EVEN;
    mode.w[17] = FMV_VI_V_START_ODD;
    g_n64_sched_vi_mode_pending = mode;
}

void mpeg_apply_vi_mode(void) {
    mpeg_setup_vi_mode(k_fmvplay_movie_table[g_fmvplay_movie_idx].width, k_fmvplay_movie_table[g_fmvplay_movie_idx].height);
    g_n64_sched_vi_mode_active = g_n64_sched_vi_mode_pending;
    osViSetMode(&g_n64_sched_vi_mode_active);
    osViSetSpecialFeatures(FMV_VI_FEAT_GAMMA_OFF);
    osViSetSpecialFeatures(FMV_VI_FEAT_GAMMA_DITHER_OFF);
    osViSetSpecialFeatures(FMV_VI_FEAT_DIVOT_OFF);
    osViSetSpecialFeatures(FMV_VI_FEAT_DITHER_FILTER_ON);
}

void mpeg_init_pad_handle(void) {
    void *p = pad_ring_get_port(RE2_PTR(void, g_pad_ring_mgr), 0);
    RE2_PTR_SET(g_mpeg_pad_ring_buf, RE2_PTR_CELL(RingBuf), p);
}

u32 mpeg_check_skip_button(void) {
    RingBuf *rb;
    u32 t1, t0, a3, v0, a1, a0;
    s32 idx;
    u16 *v1;
    u32 mask;

    pad_ring_poll_all(RE2_PTR(void, g_pad_ring_mgr));
    rb = RE2_PTR_LOAD(RE2_PTR_GET(g_mpeg_pad_ring_buf, RE2_PTR_CELL(RingBuf)), RingBuf);
    t1 = rb->tail;
    t0 = rb->head;
    mask = START_BUTTON;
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
            v1 = (u16 *)&RE2_PTR_GET(rb->buf, u32)[idx];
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
    s32 flag;
    s32 mode;
    s32 cont;

    g_mpeg_saved_video_mode = gfx_get_video_mode_idx();
    g_mpeg_fb_pillarbox_cleared[1] = 0;
    g_mpeg_fb_pillarbox_cleared[0] = 0;
    g_zlib_heap_base = g_gfx_bg_zbuf_scratch_addr;
    g_mpeg_clip_segment_idx = 0;
    g_mpeg_speech_cue_idx = 0;
    g_mpeg_bgm_cue_idx = 0;
    g_mpeg_cur_speech_handle = -1;
    g_mpeg_prev_speech_handle = -1;
    g_mpeg_cur_bgm_handle = -1;
    g_mpeg_fb_idx = (g_gfx_cur_fb_idx != 0);
    mpeg_init_pad_handle();
    fmvplay_init_display_state();
    g_game_state.system_flags |= SYS_FLG_FMV_ACTIVE;
    do {
        flag = 0;
        if (k_fmvplay_movie_table[g_fmvplay_movie_idx].clip_ids[g_mpeg_clip_segment_idx] == -1 ||
            rom_archive_get_unpacked_size(k_fmvplay_movie_table[g_fmvplay_movie_idx].clip_ids[g_mpeg_clip_segment_idx]) == 0) {
            flag = 1;
        }
        if (flag != 0) {
            s32 idx;
            k_fmvplay_movie_table[g_fmvplay_movie_idx].clip_ids[g_mpeg_clip_segment_idx] = FMV_FALLBACK_CLIP_ID;
            idx = g_mpeg_clip_segment_idx;
            k_fmvplay_movie_table[g_fmvplay_movie_idx].clip_frame_rates[idx] = FMV_FALLBACK_FRAME_RATE;
        }
        mpeg_clip_open(k_fmvplay_movie_table[g_fmvplay_movie_idx].clip_ids[g_mpeg_clip_segment_idx]);
        if (g_mpeg_clip_segment_idx == 0) {
            mode = 1;
        } else {
            s32 last = 0;
            if (k_fmvplay_movie_table[g_fmvplay_movie_idx].clip_ids[g_mpeg_clip_segment_idx + 1] == -1 ||
                g_mpeg_clip_segment_idx + 1 == FMV_MAX_CLIP_SEGMENTS) {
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
