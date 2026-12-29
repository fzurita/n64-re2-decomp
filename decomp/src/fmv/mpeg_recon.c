/* fmv/mpeg_recon.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"

#define MPEG_CLIP_TABLE_SIZE        1024
#define MPEG_CLIP_TABLE_OFFSET      384
#define MPEG_CLIP_MIN_IDX           (-384)
#define MPEG_CLIP_MAX_IDX           640
#define MPEG_PIXEL_MAX              255
#define MPEG_MB_SIZE                16
#define MPEG_FIELD_MB_HEIGHT        32
#define MPEG_CHROMA_420             1
#define MPEG_CHROMA_444             3
#define MPEG_PIC_STRUCT_FRAME       3
#define MPEG_MATRIX_COEFF_DEFAULT   5
#define MPEG_SCALABLE_SPATIAL       2

#define FMV_MOVIE_FLAG_UNSKIPPABLE  0x8000
#define FMV_VBLANK_STATE_DONE       3
#define FMV_VBLANK_STATE_PLAYING    4

/* Dead-code GCC 2.8.1 insn-scheduler / CSE-cost padding (under always-false guard) */
#define MPEG_MC_SCHED_PAD_PTR(acc, ptr) \
    do { \
        (acc) = ((acc) ^ F5_PTR_ADDR(ptr)) + 1; (acc) = ((acc) ^ F5_PTR_ADDR(ptr)) + 2; \
        (acc) = ((acc) ^ F5_PTR_ADDR(ptr)) + 3; (acc) = ((acc) ^ F5_PTR_ADDR(ptr)) + 4; \
        (acc) = ((acc) ^ F5_PTR_ADDR(ptr)) + 5; (acc) = ((acc) ^ F5_PTR_ADDR(ptr)) + 6; \
        (acc) = ((acc) ^ F5_PTR_ADDR(ptr)) + 7; (acc) = ((acc) ^ F5_PTR_ADDR(ptr)) + 8; \
        (acc) = ((acc) ^ F5_PTR_ADDR(ptr)) + 9; (acc) = ((acc) ^ F5_PTR_ADDR(ptr)) + 10; \
        (acc) = ((acc) ^ F5_PTR_ADDR(ptr)) + 11; (acc) = ((acc) ^ F5_PTR_ADDR(ptr)) + 12; \
    } while (0)

#define MPEG_MC_SCHED_PAD_STEP(a, n) ((a) = ((a) ^ (n)) + ((a) | ((n) + 1)))

#define MPEG_MC_SCHED_PAD_80(a) \
    do { \
        MPEG_MC_SCHED_PAD_STEP(a, 1);  MPEG_MC_SCHED_PAD_STEP(a, 2);  MPEG_MC_SCHED_PAD_STEP(a, 3);  MPEG_MC_SCHED_PAD_STEP(a, 4); \
        MPEG_MC_SCHED_PAD_STEP(a, 5);  MPEG_MC_SCHED_PAD_STEP(a, 6);  MPEG_MC_SCHED_PAD_STEP(a, 7);  MPEG_MC_SCHED_PAD_STEP(a, 8); \
        MPEG_MC_SCHED_PAD_STEP(a, 9);  MPEG_MC_SCHED_PAD_STEP(a, 10); MPEG_MC_SCHED_PAD_STEP(a, 11); MPEG_MC_SCHED_PAD_STEP(a, 12); \
        MPEG_MC_SCHED_PAD_STEP(a, 13); MPEG_MC_SCHED_PAD_STEP(a, 14); MPEG_MC_SCHED_PAD_STEP(a, 15); MPEG_MC_SCHED_PAD_STEP(a, 16); \
        MPEG_MC_SCHED_PAD_STEP(a, 17); MPEG_MC_SCHED_PAD_STEP(a, 18); MPEG_MC_SCHED_PAD_STEP(a, 19); MPEG_MC_SCHED_PAD_STEP(a, 20); \
        MPEG_MC_SCHED_PAD_STEP(a, 21); MPEG_MC_SCHED_PAD_STEP(a, 22); MPEG_MC_SCHED_PAD_STEP(a, 23); MPEG_MC_SCHED_PAD_STEP(a, 24); \
        MPEG_MC_SCHED_PAD_STEP(a, 25); MPEG_MC_SCHED_PAD_STEP(a, 26); MPEG_MC_SCHED_PAD_STEP(a, 27); MPEG_MC_SCHED_PAD_STEP(a, 28); \
        MPEG_MC_SCHED_PAD_STEP(a, 29); MPEG_MC_SCHED_PAD_STEP(a, 30); MPEG_MC_SCHED_PAD_STEP(a, 31); MPEG_MC_SCHED_PAD_STEP(a, 32); \
        MPEG_MC_SCHED_PAD_STEP(a, 33); MPEG_MC_SCHED_PAD_STEP(a, 34); MPEG_MC_SCHED_PAD_STEP(a, 35); MPEG_MC_SCHED_PAD_STEP(a, 36); \
        MPEG_MC_SCHED_PAD_STEP(a, 37); MPEG_MC_SCHED_PAD_STEP(a, 38); MPEG_MC_SCHED_PAD_STEP(a, 39); MPEG_MC_SCHED_PAD_STEP(a, 40); \
        MPEG_MC_SCHED_PAD_STEP(a, 41); MPEG_MC_SCHED_PAD_STEP(a, 42); MPEG_MC_SCHED_PAD_STEP(a, 43); MPEG_MC_SCHED_PAD_STEP(a, 44); \
        MPEG_MC_SCHED_PAD_STEP(a, 45); MPEG_MC_SCHED_PAD_STEP(a, 46); MPEG_MC_SCHED_PAD_STEP(a, 47); MPEG_MC_SCHED_PAD_STEP(a, 48); \
        MPEG_MC_SCHED_PAD_STEP(a, 49); MPEG_MC_SCHED_PAD_STEP(a, 50); MPEG_MC_SCHED_PAD_STEP(a, 51); MPEG_MC_SCHED_PAD_STEP(a, 52); \
        MPEG_MC_SCHED_PAD_STEP(a, 53); MPEG_MC_SCHED_PAD_STEP(a, 54); MPEG_MC_SCHED_PAD_STEP(a, 55); MPEG_MC_SCHED_PAD_STEP(a, 56); \
        MPEG_MC_SCHED_PAD_STEP(a, 57); MPEG_MC_SCHED_PAD_STEP(a, 58); MPEG_MC_SCHED_PAD_STEP(a, 59); MPEG_MC_SCHED_PAD_STEP(a, 60); \
        MPEG_MC_SCHED_PAD_STEP(a, 61); MPEG_MC_SCHED_PAD_STEP(a, 62); MPEG_MC_SCHED_PAD_STEP(a, 63); MPEG_MC_SCHED_PAD_STEP(a, 64); \
        MPEG_MC_SCHED_PAD_STEP(a, 65); MPEG_MC_SCHED_PAD_STEP(a, 66); MPEG_MC_SCHED_PAD_STEP(a, 67); MPEG_MC_SCHED_PAD_STEP(a, 68); \
        MPEG_MC_SCHED_PAD_STEP(a, 69); MPEG_MC_SCHED_PAD_STEP(a, 70); MPEG_MC_SCHED_PAD_STEP(a, 71); MPEG_MC_SCHED_PAD_STEP(a, 72); \
        MPEG_MC_SCHED_PAD_STEP(a, 73); MPEG_MC_SCHED_PAD_STEP(a, 74); MPEG_MC_SCHED_PAD_STEP(a, 75); MPEG_MC_SCHED_PAD_STEP(a, 76); \
        MPEG_MC_SCHED_PAD_STEP(a, 77); MPEG_MC_SCHED_PAD_STEP(a, 78); MPEG_MC_SCHED_PAD_STEP(a, 79); MPEG_MC_SCHED_PAD_STEP(a, 80); \
    } while (0)

typedef struct {
    u8 pad0[0x41C];
    s32 MPEG2_Flag;
    s32 scalable_mode;
} LayerBase;
typedef struct {
    u16 clip_id;
    u16 flags;
    u16 src_width;
    u16 src_height;
    u16 fb_width;
    u8 padA[0x108];
} FmvMovieEntry;

extern s32 k_mpeg_blocks_per_mb_tab[];
extern FmvMovieEntry k_fmvplay_movie_table[];
extern F5_PTR_CELL(u8) g_mpeg_backward_ref_frame[3];
extern F5_PTR_CELL(u8) g_mpeg_forward_ref_frame[3];
extern F5_PTR_CELL(u8) g_mpeg_aux_frame[3];
extern F5_PTR_CELL(u8) g_mpeg_clip_table;
extern s32 g_mpeg_horizontal_size;
extern s32 g_mpeg_vertical_size;
extern s32 g_mpeg_mb_width;
extern s32 g_mpeg_mb_height;
extern s32 g_mpeg_coded_picture_width;
extern s32 g_mpeg_coded_picture_height;
extern s32 g_mpeg_chroma_format;
extern s32 g_mpeg_chroma_width;
extern s32 g_mpeg_chroma_height;
extern s32 g_mpeg_block_count;
extern s32 g_mpeg_progressive_sequence;
extern s32 g_mpeg_picture_structure;
extern s32 g_mpeg_frame_pred_frame_dct;
extern s32 g_mpeg_progressive_frame;
extern s32 g_mpeg_lower_layer_pred_width;
extern s32 g_mpeg_lower_layer_pred_height;
extern s32 g_mpeg_vert_subsampling_m;
extern s32 g_mpeg_vert_subsampling_n;
extern F5_PTR_CELL(u8) g_mpeg_lower_layer_frame0[3];
extern F5_PTR_CELL(u8) g_mpeg_lower_layer_frame1[3];
extern F5_PTR_CELL(s16) g_mpeg_lower_layer_tmp_buf;
extern s32 g_mpeg_matrix_coefficients;
extern LayerBase g_mpeg_base_layer;
extern s32 g_mpeg_frame_num;
extern volatile s32 g_fmvplay_movie_idx;
extern volatile s32 g_fmvplay_vblank_state;
extern s32 g_fmvplay_vblank_next_state;
extern volatile s32 g_fmvplay_frame_ready_flag;
extern volatile s32 g_fmvplay_hold_fields_rem;
extern s32 g_fmvplay_rsp_done_mq;
extern volatile s32 g_fmvplay_back_fb_idx;
extern s32 g_mpeg_fb_addrs[];
extern volatile u8 g_mpeg_fb_idx;
extern s32 g_mpeg_yuv_planes;
extern volatile s32 g_mpeg_skip_requested;
extern s32 g_mpeg_fb_pillarbox_cleared[];
extern s32 g_mpeg_base_layer_infile;
extern F5_PTR_CELL(u8) g_mpeg_current_frame[3];
extern s32 g_mpeg_picture_coding_type;
extern s32 g_mpeg_second_field;

extern void *mpeg_arena_alloc(s32);
extern void mpeg_init_fast_idct(void);
extern s32 mpeg_get_headers(void);
extern void mpeg_decode_picture(s32);
extern s32 osRecvMesg(void *, void *, s32);
extern void osViSwapBuffer(void *);
extern void fmvrsp_dispatch_yuv2rgb(void *, s32);
extern s32 mpeg_rom_stream_close(s32);
extern void mpeg_submit_yuv_planes(void *);
extern void mpeg_init_buffer(void);
extern void mpeg_audio_sync_frame(void);
extern void mpeg_apply_vi_mode(void);
extern s32 mpeg_check_skip_button(void);
extern void mpeg_dual_prime_arithmetic(s32 (*)[2], s32 *, s32, s32);
void mpeg_form_prediction(F5_PTR_CELL(u8) *src_planes, s32 sfield, F5_PTR_CELL(u8) *dst_planes, s32 dfield, s32 lx, s32 lx2, s32 w, s32 h, s32 x, s32 y, s32 dx, s32 dy, s32 average_flag);
void mpeg_form_component_prediction(u8 *src, u8 *dst, s32 lx, s32 lx2, s32 w, s32 h, s32 x, s32 y, s32 dx, s32 dy, s32 average_flag);
void mpeg_mc_copy_16(u8 *src, u8 *dst, s32 lx, s32 h);
void mpeg_mc_copy_8(u8 *src, u8 *dst, s32 lx, s32 h);
void mpeg_mc_avg_16(u8 *s, u8 *d, s32 lx, s32 h);
void mpeg_mc_avg_8(u8 *s, u8 *d, s32 lx, s32 h);
void mpeg_mc_h_copy_16(u8 *s, u8 *d, s32 lx, s32 h);
void mpeg_mc_h_copy_8(u8 *s, u8 *d, s32 lx, s32 h);
void mpeg_mc_h_avg_16(u8 *s, u8 *d, s32 lx, s32 h);
void mpeg_mc_h_avg_8(u8 *s, u8 *d, s32 lx, s32 h);
void mpeg_mc_v_copy_16(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h);
void mpeg_mc_v_copy_8(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h);
void mpeg_mc_v_avg_16(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h);
void mpeg_mc_v_avg_8(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h);
void mpeg_mc_hv_copy_16(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h);
void mpeg_mc_hv_copy_8(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h);
void mpeg_mc_hv_avg_16(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h);
void mpeg_mc_hv_avg_8(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h);

void mpeg_init_sequence_buffers(void) {
    s32 i;
    s32 cc;
    s32 size;

    do {
        F5_PTR_SET(g_mpeg_clip_table, u8, (u8 *)mpeg_arena_alloc(MPEG_CLIP_TABLE_SIZE) + MPEG_CLIP_TABLE_OFFSET);
    } while (0);
    for (i = MPEG_CLIP_MIN_IDX; i < MPEG_CLIP_MAX_IDX; i++) {
        F5_PTR_GET(g_mpeg_clip_table, u8)[i] = (i < 0) ? 0 : ((i > MPEG_PIXEL_MAX) ? MPEG_PIXEL_MAX : i);
    }

    if (!g_mpeg_base_layer.MPEG2_Flag) {
        g_mpeg_progressive_sequence = 1;
        g_mpeg_progressive_frame = 1;
        g_mpeg_picture_structure = MPEG_PIC_STRUCT_FRAME;
        g_mpeg_frame_pred_frame_dct = 1;
        g_mpeg_chroma_format = MPEG_CHROMA_420;
        g_mpeg_matrix_coefficients = MPEG_MATRIX_COEFF_DEFAULT;
    }

    g_mpeg_mb_width = (g_mpeg_horizontal_size + (MPEG_MB_SIZE - 1)) / MPEG_MB_SIZE;
    g_mpeg_mb_height = (g_mpeg_base_layer.MPEG2_Flag && !g_mpeg_progressive_sequence)
        ? 2 * ((g_mpeg_vertical_size + (MPEG_FIELD_MB_HEIGHT - 1)) / MPEG_FIELD_MB_HEIGHT)
        : (g_mpeg_vertical_size + (MPEG_MB_SIZE - 1)) / MPEG_MB_SIZE;

    g_mpeg_coded_picture_width = MPEG_MB_SIZE * g_mpeg_mb_width;
    g_mpeg_coded_picture_height = MPEG_MB_SIZE * g_mpeg_mb_height;

    g_mpeg_chroma_width = (g_mpeg_chroma_format == MPEG_CHROMA_444) ? g_mpeg_coded_picture_width : g_mpeg_coded_picture_width >> 1;
    g_mpeg_chroma_height = (g_mpeg_chroma_format != MPEG_CHROMA_420) ? g_mpeg_coded_picture_height : g_mpeg_coded_picture_height >> 1;

    g_mpeg_block_count = k_mpeg_blocks_per_mb_tab[g_mpeg_chroma_format - 1];

    for (cc = 0; cc < 3; cc++) {
        if (cc == 0) {
            size = g_mpeg_coded_picture_width * g_mpeg_coded_picture_height;
        } else {
            size = g_mpeg_chroma_width * g_mpeg_chroma_height;
        }

        F5_PTR_SET(g_mpeg_backward_ref_frame[cc], u8, (u8 *)mpeg_arena_alloc(size));
        F5_PTR_SET(g_mpeg_forward_ref_frame[cc], u8, (u8 *)mpeg_arena_alloc(size));
        F5_PTR_SET(g_mpeg_aux_frame[cc], u8, (u8 *)mpeg_arena_alloc(size));

        if (g_mpeg_base_layer.scalable_mode == MPEG_SCALABLE_SPATIAL) {
            F5_PTR_SET(g_mpeg_lower_layer_frame0[cc], u8, (u8 *)mpeg_arena_alloc(
                (g_mpeg_lower_layer_pred_width * g_mpeg_lower_layer_pred_height) / (cc ? 4 : 1)));
            F5_PTR_SET(g_mpeg_lower_layer_frame1[cc], u8, (u8 *)mpeg_arena_alloc(
                (g_mpeg_lower_layer_pred_width * g_mpeg_lower_layer_pred_height) / (cc ? 4 : 1)));
        }
    }

    if (g_mpeg_base_layer.scalable_mode == MPEG_SCALABLE_SPATIAL) {
        F5_PTR_SET(g_mpeg_lower_layer_tmp_buf, s16, (s16 *)mpeg_arena_alloc(
            g_mpeg_lower_layer_pred_width * ((g_mpeg_lower_layer_pred_height * g_mpeg_vert_subsampling_n) / g_mpeg_vert_subsampling_m) * 2));
    }

    mpeg_init_fast_idct();
}

void mpeg_deinit_sequence_noop(void) {

}

void mpeg_error_noop(void) {

}

s32 mpeg_decode_next_frame(void) {
    mpeg_decode_picture(g_mpeg_frame_num);
    g_mpeg_frame_num += 1;
    return mpeg_get_headers();
}

void mpeg_clear_pillarbox_borders(u32 *fb_row) {
    u32 x, y;
    s32 w = (k_fmvplay_movie_table[g_fmvplay_movie_idx].fb_width - k_fmvplay_movie_table[g_fmvplay_movie_idx].src_width) >> 1;

    y = 0;
    while (1) {
        if (y >= k_fmvplay_movie_table[g_fmvplay_movie_idx].src_height) {
            break;
        }
        for (x = 0; x < (u32)w; x++) {
            fb_row[x] = 0;
            fb_row[x + w + k_fmvplay_movie_table[g_fmvplay_movie_idx].src_width] = 0;
        }
        y++;
        fb_row += k_fmvplay_movie_table[g_fmvplay_movie_idx].fb_width;
    }
}

void mpeg_decode_clip_loop(s32 clip_mode, s32 hold_frames, u8 max_fields) {
    mpeg_init_buffer();
    if (mpeg_get_headers() != 0) {
        mpeg_init_sequence_buffers();
        g_mpeg_frame_num = 0;
        mpeg_decode_next_frame();
        if (clip_mode == 1) {
            mpeg_decode_next_frame();
            g_fmvplay_frame_ready_flag = 1;
            g_fmvplay_back_fb_idx = g_mpeg_fb_idx ^ 1;
            fmvrsp_dispatch_yuv2rgb(&g_mpeg_yuv_planes, g_mpeg_fb_addrs[g_mpeg_fb_idx ^ 1]);
            osRecvMesg(&g_fmvplay_rsp_done_mq, NULL, 1);
            if (g_mpeg_fb_pillarbox_cleared[g_fmvplay_back_fb_idx] == 0) {
                mpeg_clear_pillarbox_borders(F5_PTR(u32, g_mpeg_fb_addrs[g_fmvplay_back_fb_idx]));
                g_mpeg_fb_pillarbox_cleared[g_fmvplay_back_fb_idx] = 1;
            }
            mpeg_apply_vi_mode();
            osViSwapBuffer(F5_PTR(void, g_mpeg_fb_addrs[g_mpeg_fb_idx ^ 1]));
        }
        while (mpeg_decode_next_frame() != 0) {
            mpeg_audio_sync_frame();
            g_fmvplay_frame_ready_flag = 1;
            if (g_fmvplay_vblank_state == 0) {
                g_fmvplay_vblank_next_state = FMV_VBLANK_STATE_PLAYING;
            }
            {
                s32 stop = (!(k_fmvplay_movie_table[g_fmvplay_movie_idx].flags & FMV_MOVIE_FLAG_UNSKIPPABLE) && mpeg_check_skip_button());
                if (stop) {
                    g_mpeg_skip_requested = 1;
                    while (g_fmvplay_vblank_state != FMV_VBLANK_STATE_DONE) {
                    }
                    goto exit_movie;
                }
            }
            osRecvMesg(&g_fmvplay_rsp_done_mq, NULL, 1);
            if (g_mpeg_fb_pillarbox_cleared[g_fmvplay_back_fb_idx] == 0) {
                mpeg_clear_pillarbox_borders(F5_PTR(u32, g_mpeg_fb_addrs[g_fmvplay_back_fb_idx]));
                g_mpeg_fb_pillarbox_cleared[g_fmvplay_back_fb_idx] = 1;
            }
            if (max_fields != INVALID_IDX_U8) {
                max_fields -= 2;
                if (max_fields == 0) {
                    goto after_loop;
                }
            }
        }
        g_fmvplay_frame_ready_flag = 1;
        mpeg_submit_yuv_planes(g_mpeg_backward_ref_frame);
        osRecvMesg(&g_fmvplay_rsp_done_mq, NULL, 1);
        if (clip_mode == 4 && hold_frames == 0) {
            while (g_fmvplay_vblank_state != FMV_VBLANK_STATE_DONE) {
            }
        }
after_loop:
        if (hold_frames != 0) {
            g_fmvplay_hold_fields_rem = hold_frames * 2;
            while (g_fmvplay_vblank_state != FMV_VBLANK_STATE_DONE) {
            }
            while (g_fmvplay_vblank_state == FMV_VBLANK_STATE_DONE) {
                mpeg_audio_sync_frame();
            }
        }
    }
exit_movie:
    mpeg_rom_stream_close(g_mpeg_base_layer_infile);
}

void mpeg_form_predictions(s32 bx, s32 by, s32 macroblock_type, s32 motion_type,
                    s32 PMV[2][2][2], s32 motion_vertical_field_select[2][2],
                    s32 dmvector[2], s32 stwtype) {
    s32 currentfield;
    F5_PTR_CELL(u8) *predframe;
    s32 DMV[2][2];
    s32 stwtop, stwbot;

    stwtop = stwtype % 3;
    stwbot = stwtype / 3;

    if ((macroblock_type & 8) || (g_mpeg_picture_coding_type == 2)) {
        if (g_mpeg_picture_structure == 3) {
            if ((motion_type == 2) || !(macroblock_type & 8)) {
                if (stwtop < 2) {
                    mpeg_form_prediction(g_mpeg_forward_ref_frame, 0, g_mpeg_current_frame, 0,
                                   g_mpeg_coded_picture_width, g_mpeg_coded_picture_width << 1, MPEG_MB_SIZE, 8,
                                   bx, by, PMV[0][0][0], PMV[0][0][1], stwtop);
                }
                if (stwbot < 2) {
                    mpeg_form_prediction(g_mpeg_forward_ref_frame, 1, g_mpeg_current_frame, 1,
                                   g_mpeg_coded_picture_width, g_mpeg_coded_picture_width << 1, MPEG_MB_SIZE, 8,
                                   bx, by, PMV[0][0][0], PMV[0][0][1], stwbot);
                }
            } else if (motion_type == 1) {
                if (stwtop < 2) {
                    mpeg_form_prediction(g_mpeg_forward_ref_frame, motion_vertical_field_select[0][0],
                                   g_mpeg_current_frame, 0, g_mpeg_coded_picture_width << 1, g_mpeg_coded_picture_width << 1,
                                   MPEG_MB_SIZE, 8, bx, by >> 1, PMV[0][0][0], PMV[0][0][1] >> 1, stwtop);
                }
                if (stwbot < 2) {
                    mpeg_form_prediction(g_mpeg_forward_ref_frame, motion_vertical_field_select[1][0],
                                   g_mpeg_current_frame, 1, g_mpeg_coded_picture_width << 1, g_mpeg_coded_picture_width << 1,
                                   MPEG_MB_SIZE, 8, bx, by >> 1, PMV[1][0][0], PMV[1][0][1] >> 1, stwbot);
                }
            } else if (motion_type == 3) {
                mpeg_dual_prime_arithmetic(DMV, dmvector, PMV[0][0][0], PMV[0][0][1] >> 1);

                if (stwtop < 2) {
                    mpeg_form_prediction(g_mpeg_forward_ref_frame, 0, g_mpeg_current_frame, 0,
                                   g_mpeg_coded_picture_width << 1, g_mpeg_coded_picture_width << 1, MPEG_MB_SIZE, 8,
                                   bx, by >> 1, PMV[0][0][0], PMV[0][0][1] >> 1, 0);
                    mpeg_form_prediction(g_mpeg_forward_ref_frame, 1, g_mpeg_current_frame, 0,
                                   g_mpeg_coded_picture_width << 1, g_mpeg_coded_picture_width << 1, MPEG_MB_SIZE, 8,
                                   bx, by >> 1, DMV[0][0], DMV[0][1], 1);
                }
                if (stwbot < 2) {
                    mpeg_form_prediction(g_mpeg_forward_ref_frame, 1, g_mpeg_current_frame, 1,
                                   g_mpeg_coded_picture_width << 1, g_mpeg_coded_picture_width << 1, MPEG_MB_SIZE, 8,
                                   bx, by >> 1, PMV[0][0][0], PMV[0][0][1] >> 1, 0);
                    mpeg_form_prediction(g_mpeg_forward_ref_frame, 0, g_mpeg_current_frame, 1,
                                   g_mpeg_coded_picture_width << 1, g_mpeg_coded_picture_width << 1, MPEG_MB_SIZE, 8,
                                   bx, by >> 1, DMV[1][0], DMV[1][1], 1);
                }
            }
        } else {
            currentfield = (g_mpeg_picture_structure == 2);

            if ((g_mpeg_picture_coding_type == 2) && g_mpeg_second_field && (currentfield != motion_vertical_field_select[0][0])) {
                predframe = g_mpeg_backward_ref_frame;
            } else {
                predframe = g_mpeg_forward_ref_frame;
            }

            if ((motion_type == 1) || !(macroblock_type & 8)) {
                if (stwtop < 2) {
                    mpeg_form_prediction(predframe, motion_vertical_field_select[0][0],
                                   g_mpeg_current_frame, 0, g_mpeg_coded_picture_width << 1, g_mpeg_coded_picture_width << 1,
                                   MPEG_MB_SIZE, MPEG_MB_SIZE, bx, by, PMV[0][0][0], PMV[0][0][1], stwtop);
                }
            } else if (motion_type == 2) {
                if (stwtop < 2) {
                    mpeg_form_prediction(predframe, motion_vertical_field_select[0][0],
                                   g_mpeg_current_frame, 0, g_mpeg_coded_picture_width << 1, g_mpeg_coded_picture_width << 1,
                                   MPEG_MB_SIZE, 8, bx, by, PMV[0][0][0], PMV[0][0][1], stwtop);

                    if ((g_mpeg_picture_coding_type == 2) && g_mpeg_second_field && (currentfield != motion_vertical_field_select[1][0])) {
                        predframe = g_mpeg_backward_ref_frame;
                    } else {
                        predframe = g_mpeg_forward_ref_frame;
                    }

                    mpeg_form_prediction(predframe, motion_vertical_field_select[1][0],
                                   g_mpeg_current_frame, 0, g_mpeg_coded_picture_width << 1, g_mpeg_coded_picture_width << 1,
                                   MPEG_MB_SIZE, 8, bx, by + 8, PMV[1][0][0], PMV[1][0][1], stwtop);
                }
            } else if (motion_type == 3) {
                if (g_mpeg_second_field) {
                    predframe = g_mpeg_backward_ref_frame;
                } else {
                    predframe = g_mpeg_forward_ref_frame;
                }

                mpeg_dual_prime_arithmetic(DMV, dmvector, PMV[0][0][0], PMV[0][0][1]);

                mpeg_form_prediction(g_mpeg_forward_ref_frame, currentfield, g_mpeg_current_frame, 0,
                               g_mpeg_coded_picture_width << 1, g_mpeg_coded_picture_width << 1, MPEG_MB_SIZE, MPEG_MB_SIZE,
                               bx, by, PMV[0][0][0], PMV[0][0][1], 0);

                mpeg_form_prediction(predframe, !currentfield, g_mpeg_current_frame, 0,
                               g_mpeg_coded_picture_width << 1, g_mpeg_coded_picture_width << 1, MPEG_MB_SIZE, MPEG_MB_SIZE,
                               bx, by, DMV[0][0], DMV[0][1], 1);
            }
        }
        stwtop = stwbot = 1;
    }

    if (macroblock_type & 4) {
        if (g_mpeg_picture_structure == 3) {
            if (motion_type == 2) {
                if (stwtop < 2) {
                    mpeg_form_prediction(g_mpeg_backward_ref_frame, 0, g_mpeg_current_frame, 0,
                                   g_mpeg_coded_picture_width, g_mpeg_coded_picture_width << 1, MPEG_MB_SIZE, 8,
                                   bx, by, PMV[0][1][0], PMV[0][1][1], stwtop);
                }
                if (stwbot < 2) {
                    mpeg_form_prediction(g_mpeg_backward_ref_frame, 1, g_mpeg_current_frame, 1,
                                   g_mpeg_coded_picture_width, g_mpeg_coded_picture_width << 1, MPEG_MB_SIZE, 8,
                                   bx, by, PMV[0][1][0], PMV[0][1][1], stwbot);
                }
            } else {
                if (stwtop < 2) {
                    mpeg_form_prediction(g_mpeg_backward_ref_frame, motion_vertical_field_select[0][1],
                                   g_mpeg_current_frame, 0, g_mpeg_coded_picture_width << 1, g_mpeg_coded_picture_width << 1,
                                   MPEG_MB_SIZE, 8, bx, by >> 1, PMV[0][1][0], PMV[0][1][1] >> 1, stwtop);
                }
                if (stwbot < 2) {
                    mpeg_form_prediction(g_mpeg_backward_ref_frame, motion_vertical_field_select[1][1],
                                   g_mpeg_current_frame, 1, g_mpeg_coded_picture_width << 1, g_mpeg_coded_picture_width << 1,
                                   MPEG_MB_SIZE, 8, bx, by >> 1, PMV[1][1][0], PMV[1][1][1] >> 1, stwbot);
                }
            }
        } else {
            if (motion_type == 1) {
                mpeg_form_prediction(g_mpeg_backward_ref_frame, motion_vertical_field_select[0][1],
                               g_mpeg_current_frame, 0, g_mpeg_coded_picture_width << 1, g_mpeg_coded_picture_width << 1,
                               MPEG_MB_SIZE, MPEG_MB_SIZE, bx, by, PMV[0][1][0], PMV[0][1][1], stwtop);
            } else if (motion_type == 2) {
                mpeg_form_prediction(g_mpeg_backward_ref_frame, motion_vertical_field_select[0][1],
                               g_mpeg_current_frame, 0, g_mpeg_coded_picture_width << 1, g_mpeg_coded_picture_width << 1,
                               MPEG_MB_SIZE, 8, bx, by, PMV[0][1][0], PMV[0][1][1], stwtop);
                mpeg_form_prediction(g_mpeg_backward_ref_frame, motion_vertical_field_select[1][1],
                               g_mpeg_current_frame, 0, g_mpeg_coded_picture_width << 1, g_mpeg_coded_picture_width << 1,
                               MPEG_MB_SIZE, 8, bx, by + 8, PMV[1][1][0], PMV[1][1][1], stwtop);
            }
        }
    }
}

void mpeg_form_prediction(F5_PTR_CELL(u8) *src_planes, s32 sfield, F5_PTR_CELL(u8) *dst_planes, s32 dfield, s32 lx, s32 lx2, s32 w, s32 h, s32 x, s32 y, s32 dx, s32 dy, s32 average_flag) {
    u8 *src_ptr;
    u8 *dst_ptr;

    src_ptr = F5_PTR_GET(src_planes[0], u8);
    if (sfield != 0) {
        src_ptr += lx2 >> 1;
    }
    dst_ptr = F5_PTR_GET(dst_planes[0], u8);
    if (dfield != 0) {
        dst_ptr += lx2 >> 1;
    }
    mpeg_form_component_prediction(src_ptr, dst_ptr, lx, lx2, w, h, x, y, dx, dy, average_flag);
    if (g_mpeg_chroma_format != 3) {
        lx >>= 1;
        lx2 >>= 1;
        w >>= 1;
        x >>= 1;
        dx /= 2;
    }
    if (g_mpeg_chroma_format == 1) {
        h >>= 1;
        y >>= 1;
        dy /= 2;
    }
    src_ptr = F5_PTR_GET(src_planes[1], u8);
    if (sfield != 0) {
        src_ptr += lx2 >> 1;
    }
    dst_ptr = F5_PTR_GET(dst_planes[1], u8);
    if (dfield != 0) {
        dst_ptr += lx2 >> 1;
    }
    mpeg_form_component_prediction(src_ptr, dst_ptr, lx, lx2, w, h, x, y, dx, dy, average_flag);
    src_ptr = F5_PTR_GET(src_planes[2], u8);
    if (sfield != 0) {
        src_ptr += lx2 >> 1;
    }
    dst_ptr = F5_PTR_GET(dst_planes[2], u8);
    if (dfield != 0) {
        dst_ptr += lx2 >> 1;
    }
    mpeg_form_component_prediction(src_ptr, dst_ptr, lx, lx2, w, h, x, y, dx, dy, average_flag);
}

void mpeg_form_component_prediction(u8 *src, u8 *dst, s32 lx, s32 lx2, s32 w, s32 h, s32 x, s32 y, s32 dx, s32 dy, s32 average_flag) {
    s32 xint, xh, yint, yh;
    u8 *s, *d;

    xint = dx >> 1;
    xh = dx & 1;
    yint = dy >> 1;
    yh = dy & 1;

    s = src + lx * (y + yint) + x + xint;
    d = dst + lx * y + x;

    if (!xh && !yh) {
        if (average_flag) {
            if (w != 8) {
                mpeg_mc_avg_16(s, d, lx2, h);
            } else {
                mpeg_mc_avg_8(s, d, lx2, h);
            }
        } else {
            if (w != 8) {
                mpeg_mc_copy_16(s, d, lx2, h);
            } else {
                mpeg_mc_copy_8(s, d, lx2, h);
            }
        }
    } else if (!xh && yh) {
        if (average_flag) {
            if (w != 8) {
                mpeg_mc_v_avg_16(s, d, lx, lx2, h);
            } else {
                mpeg_mc_v_avg_8(s, d, lx, lx2, h);
            }
        } else {
            if (w != 8) {
                mpeg_mc_v_copy_16(s, d, lx, lx2, h);
            } else {
                mpeg_mc_v_copy_8(s, d, lx, lx2, h);
            }
        }
    } else if (xh && !yh) {
        if (average_flag) {
            if (w != 8) {
                mpeg_mc_h_avg_16(s, d, lx2, h);
            } else {
                mpeg_mc_h_avg_8(s, d, lx2, h);
            }
        } else {
            if (w != 8) {
                mpeg_mc_h_copy_16(s, d, lx2, h);
            } else {
                mpeg_mc_h_copy_8(s, d, lx2, h);
            }
        }
    } else {
        if (average_flag) {
            if (w != 8) {
                mpeg_mc_hv_avg_16(s, d, lx, lx2, h);
            } else {
                mpeg_mc_hv_avg_8(s, d, lx, lx2, h);
            }
        } else {
            if (w != 8) {
                mpeg_mc_hv_copy_16(s, d, lx, lx2, h);
            } else {
                mpeg_mc_hv_copy_8(s, d, lx, lx2, h);
            }
        }
    }
}

void mpeg_mc_copy_16(u8 *src, u8 *dst, s32 lx, s32 h) {
    s32 j;

    for (j = 0; j < h; j++) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        dst[5] = src[5];
        dst[6] = src[6];
        dst[7] = src[7];
        dst[8] = src[8];
        dst[9] = src[9];
        dst[10] = src[10];
        dst[11] = src[11];
        dst[12] = src[12];
        dst[13] = src[13];
        dst[14] = src[14];
        dst[15] = src[15];
        src += lx;
        dst += lx;
    }
}

void mpeg_mc_copy_8(u8 *src, u8 *dst, s32 lx, s32 h) {
    s32 i;

    for (i = 0; i < h; i++) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        dst[5] = src[5];
        dst[6] = src[6];
        dst[7] = src[7];
        src += lx;
        dst += lx;
    }
}

void mpeg_mc_avg_16(u8 *s, u8 *d, s32 lx, s32 h) {
    s32 j;

    for (j = 0; j < h; j++) {
        d[0] = (u32)(d[0] + s[0] + 1) >> 1;
        d[1] = (u32)(d[1] + s[1] + 1) >> 1;
        d[2] = (u32)(d[2] + s[2] + 1) >> 1;
        d[3] = (u32)(d[3] + s[3] + 1) >> 1;
        d[4] = (u32)(d[4] + s[4] + 1) >> 1;
        d[5] = (u32)(d[5] + s[5] + 1) >> 1;
        d[6] = (u32)(d[6] + s[6] + 1) >> 1;
        d[7] = (u32)(d[7] + s[7] + 1) >> 1;
        d[8] = (u32)(d[8] + s[8] + 1) >> 1;
        d[9] = (u32)(d[9] + s[9] + 1) >> 1;
        d[10] = (u32)(d[10] + s[10] + 1) >> 1;
        d[11] = (u32)(d[11] + s[11] + 1) >> 1;
        d[12] = (u32)(d[12] + s[12] + 1) >> 1;
        d[13] = (u32)(d[13] + s[13] + 1) >> 1;
        d[14] = (u32)(d[14] + s[14] + 1) >> 1;
        d[15] = (u32)(d[15] + s[15] + 1) >> 1;
        s += lx;
        d += lx;
    }
}

void mpeg_mc_avg_8(u8 *s, u8 *d, s32 lx, s32 h) {
    s32 j;

    for (j = 0; j < h; j++) {
        d[0] = (u32)(d[0] + s[0] + 1) >> 1;
        d[1] = (u32)(d[1] + s[1] + 1) >> 1;
        d[2] = (u32)(d[2] + s[2] + 1) >> 1;
        d[3] = (u32)(d[3] + s[3] + 1) >> 1;
        d[4] = (u32)(d[4] + s[4] + 1) >> 1;
        d[5] = (u32)(d[5] + s[5] + 1) >> 1;
        d[6] = (u32)(d[6] + s[6] + 1) >> 1;
        d[7] = (u32)(d[7] + s[7] + 1) >> 1;
        s += lx;
        d += lx;
    }
}

void mpeg_mc_h_copy_16(u8 *s, u8 *d, s32 lx, s32 h) {
    s32 j;
    u32 a, b;
    u8 *p0 = s;
    u8 *p1 = d;

    for (j = 0; j < h; j++) {
        a = p0[0]; b = p0[1]; p1[0] = (u32)(a + b + 1) >> 1;
        a = p0[2]; p1[1] = (u32)(b + a + 1) >> 1;
        b = p0[3]; p1[2] = (u32)(a + b + 1) >> 1;
        a = p0[4]; p1[3] = (u32)(b + a + 1) >> 1;
        b = p0[5]; p1[4] = (u32)(a + b + 1) >> 1;
        a = p0[6]; p1[5] = (u32)(b + a + 1) >> 1;
        b = p0[7]; p1[6] = (u32)(a + b + 1) >> 1;
        a = p0[8]; p1[7] = (u32)(b + a + 1) >> 1;
        b = p0[9]; p1[8] = (u32)(a + b + 1) >> 1;
        a = p0[10]; p1[9] = (u32)(b + a + 1) >> 1;
        b = p0[11]; p1[10] = (u32)(a + b + 1) >> 1;
        a = p0[12]; p1[11] = (u32)(b + a + 1) >> 1;
        b = p0[13]; p1[12] = (u32)(a + b + 1) >> 1;
        a = p0[14]; p1[13] = (u32)(b + a + 1) >> 1;
        b = p0[15]; p1[14] = (u32)(a + b + 1) >> 1;
        p1[15] = (u32)(b + p0[16] + 1) >> 1;
        p0 += lx;
        p1 += lx;
    }
}

void mpeg_mc_h_copy_8(u8 *s, u8 *d, s32 lx, s32 h) {
    s32 j;
    u32 a, b;
    u8 *p0 = s;
    u8 *p1 = d;

    for (j = 0; j < h; j++) {
        a = p0[0]; b = p0[1]; p1[0] = (u32)(a + b + 1) >> 1;
        a = p0[2]; p1[1] = (u32)(b + a + 1) >> 1;
        b = p0[3]; p1[2] = (u32)(a + b + 1) >> 1;
        a = p0[4]; p1[3] = (u32)(b + a + 1) >> 1;
        b = p0[5]; p1[4] = (u32)(a + b + 1) >> 1;
        a = p0[6]; p1[5] = (u32)(b + a + 1) >> 1;
        b = p0[7]; p1[6] = (u32)(a + b + 1) >> 1;
        p1[7] = (u32)(b + p0[8] + 1) >> 1;
        p0 += lx;
        p1 += lx;
    }
}

void mpeg_mc_h_avg_16(u8 *s, u8 *d, s32 lx, s32 h) {
    s32 j;
    u32 a, b;
    u8 *p0 = s;
    u8 *p1 = d;

    for (j = 0; j < h; j++) {
        a = p0[0];
        b = p0[1];
        p1[0] = (u32)(p1[0] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        a = p0[2];
        p1[1] = (u32)(p1[1] + ((u32)(b + a + 1) >> 1) + 1) >> 1;
        b = p0[3];
        p1[2] = (u32)(p1[2] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        a = p0[4];
        p1[3] = (u32)(p1[3] + ((u32)(b + a + 1) >> 1) + 1) >> 1;
        b = p0[5];
        p1[4] = (u32)(p1[4] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        a = p0[6];
        p1[5] = (u32)(p1[5] + ((u32)(b + a + 1) >> 1) + 1) >> 1;
        b = p0[7];
        p1[6] = (u32)(p1[6] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        a = p0[8];
        p1[7] = (u32)(p1[7] + ((u32)(b + a + 1) >> 1) + 1) >> 1;
        b = p0[9];
        p1[8] = (u32)(p1[8] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        a = p0[10];
        p1[9] = (u32)(p1[9] + ((u32)(b + a + 1) >> 1) + 1) >> 1;
        b = p0[11];
        p1[10] = (u32)(p1[10] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        a = p0[12];
        p1[11] = (u32)(p1[11] + ((u32)(b + a + 1) >> 1) + 1) >> 1;
        b = p0[13];
        p1[12] = (u32)(p1[12] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        a = p0[14];
        p1[13] = (u32)(p1[13] + ((u32)(b + a + 1) >> 1) + 1) >> 1;
        b = p0[15];
        p1[14] = (u32)(p1[14] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        p1[15] = (u32)(p1[15] + ((u32)(b + p0[16] + 1) >> 1) + 1) >> 1;
        p0 += lx;
        p1 += lx;
    }
}

void mpeg_mc_h_avg_8(u8 *s, u8 *d, s32 lx, s32 h) {
    s32 j;
    u32 a, b;
    u8 *p0 = s;
    u8 *p1 = d;

    for (j = 0; j < h; j++) {
        a = p0[0];
        b = p0[1];
        p1[0] = (u32)(p1[0] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        a = p0[2];
        p1[1] = (u32)(p1[1] + ((u32)(b + a + 1) >> 1) + 1) >> 1;
        b = p0[3];
        p1[2] = (u32)(p1[2] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        a = p0[4];
        p1[3] = (u32)(p1[3] + ((u32)(b + a + 1) >> 1) + 1) >> 1;
        b = p0[5];
        p1[4] = (u32)(p1[4] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        a = p0[6];
        p1[5] = (u32)(p1[5] + ((u32)(b + a + 1) >> 1) + 1) >> 1;
        b = p0[7];
        p1[6] = (u32)(p1[6] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        p1[7] = (u32)(p1[7] + ((u32)(b + p0[8] + 1) >> 1) + 1) >> 1;
        p0 += lx;
        p1 += lx;
    }
}

void mpeg_mc_v_copy_16(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h) {
    s32 j;
    u8 *s2 = s + lx2;
    u8 *p0 = s;
    u8 *p1 = d;

    for (j = 0; j < h; j++) {
        p1[0] = (u32)(p0[0] + s2[0] + 1) >> 1;
        p1[1] = (u32)(p0[1] + s2[1] + 1) >> 1;
        p1[2] = (u32)(p0[2] + s2[2] + 1) >> 1;
        p1[3] = (u32)(p0[3] + s2[3] + 1) >> 1;
        p1[4] = (u32)(p0[4] + s2[4] + 1) >> 1;
        p1[5] = (u32)(p0[5] + s2[5] + 1) >> 1;
        p1[6] = (u32)(p0[6] + s2[6] + 1) >> 1;
        p1[7] = (u32)(p0[7] + s2[7] + 1) >> 1;
        p1[8] = (u32)(p0[8] + s2[8] + 1) >> 1;
        p1[9] = (u32)(p0[9] + s2[9] + 1) >> 1;
        p1[10] = (u32)(p0[10] + s2[10] + 1) >> 1;
        p1[11] = (u32)(p0[11] + s2[11] + 1) >> 1;
        p1[12] = (u32)(p0[12] + s2[12] + 1) >> 1;
        p1[13] = (u32)(p0[13] + s2[13] + 1) >> 1;
        p1[14] = (u32)(p0[14] + s2[14] + 1) >> 1;
        p1[15] = (u32)(p0[15] + s2[15] + 1) >> 1;
        p0 += lx;
        s2 += lx;
        p1 += lx;
    }
}

void mpeg_mc_v_copy_8(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h) {
    s32 j;
    u8 *s2 = s + lx2;
    u8 *p0 = s;
    u8 *p1 = d;
    for (j = 0; j < h; j++) {
        p1[0] = (u32)(p0[0] + s2[0] + 1) >> 1;
        p1[1] = (u32)(p0[1] + s2[1] + 1) >> 1;
        p1[2] = (u32)(p0[2] + s2[2] + 1) >> 1;
        p1[3] = (u32)(p0[3] + s2[3] + 1) >> 1;
        p1[4] = (u32)(p0[4] + s2[4] + 1) >> 1;
        p1[5] = (u32)(p0[5] + s2[5] + 1) >> 1;
        p1[6] = (u32)(p0[6] + s2[6] + 1) >> 1;
        p1[7] = (u32)(p0[7] + s2[7] + 1) >> 1;
        p0 += lx;
        s2 += lx;
        p1 += lx;
    }
}

void mpeg_mc_v_avg_16(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h) {
    s32 j;
    u8 *s2 = s + lx2;
    u8 *p0 = s;
    u8 *p1 = d;
    for (j = 0; j < h; j++) {
        p1[0] = (u32)(p1[0] + ((u32)(p0[0] + s2[0] + 1) >> 1) + 1) >> 1;
        p1[1] = (u32)(p1[1] + ((u32)(p0[1] + s2[1] + 1) >> 1) + 1) >> 1;
        p1[2] = (u32)(p1[2] + ((u32)(p0[2] + s2[2] + 1) >> 1) + 1) >> 1;
        p1[3] = (u32)(p1[3] + ((u32)(p0[3] + s2[3] + 1) >> 1) + 1) >> 1;
        p1[4] = (u32)(p1[4] + ((u32)(p0[4] + s2[4] + 1) >> 1) + 1) >> 1;
        p1[5] = (u32)(p1[5] + ((u32)(p0[5] + s2[5] + 1) >> 1) + 1) >> 1;
        p1[6] = (u32)(p1[6] + ((u32)(p0[6] + s2[6] + 1) >> 1) + 1) >> 1;
        p1[7] = (u32)(p1[7] + ((u32)(p0[7] + s2[7] + 1) >> 1) + 1) >> 1;
        p1[8] = (u32)(p1[8] + ((u32)(p0[8] + s2[8] + 1) >> 1) + 1) >> 1;
        p1[9] = (u32)(p1[9] + ((u32)(p0[9] + s2[9] + 1) >> 1) + 1) >> 1;
        p1[10] = (u32)(p1[10] + ((u32)(p0[10] + s2[10] + 1) >> 1) + 1) >> 1;
        p1[11] = (u32)(p1[11] + ((u32)(p0[11] + s2[11] + 1) >> 1) + 1) >> 1;
        p1[12] = (u32)(p1[12] + ((u32)(p0[12] + s2[12] + 1) >> 1) + 1) >> 1;
        p1[13] = (u32)(p1[13] + ((u32)(p0[13] + s2[13] + 1) >> 1) + 1) >> 1;
        p1[14] = (u32)(p1[14] + ((u32)(p0[14] + s2[14] + 1) >> 1) + 1) >> 1;
        p1[15] = (u32)(p1[15] + ((u32)(p0[15] + s2[15] + 1) >> 1) + 1) >> 1;
        p0 += lx;
        s2 += lx;
        p1 += lx;
    }
}

void mpeg_mc_v_avg_8(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h) {
    s32 j;
    u8 *s2 = s + lx2;
    u8 *p0 = s;
    u8 *p1 = d;
    for (j = 0; j < h; j++) {
        p1[0] = (u32)(p1[0] + ((u32)(p0[0] + s2[0] + 1) >> 1) + 1) >> 1;
        p1[1] = (u32)(p1[1] + ((u32)(p0[1] + s2[1] + 1) >> 1) + 1) >> 1;
        p1[2] = (u32)(p1[2] + ((u32)(p0[2] + s2[2] + 1) >> 1) + 1) >> 1;
        p1[3] = (u32)(p1[3] + ((u32)(p0[3] + s2[3] + 1) >> 1) + 1) >> 1;
        p1[4] = (u32)(p1[4] + ((u32)(p0[4] + s2[4] + 1) >> 1) + 1) >> 1;
        p1[5] = (u32)(p1[5] + ((u32)(p0[5] + s2[5] + 1) >> 1) + 1) >> 1;
        p1[6] = (u32)(p1[6] + ((u32)(p0[6] + s2[6] + 1) >> 1) + 1) >> 1;
        p1[7] = (u32)(p1[7] + ((u32)(p0[7] + s2[7] + 1) >> 1) + 1) >> 1;
        p0 += lx;
        s2 += lx;
        p1 += lx;
    }
}

void mpeg_mc_hv_copy_16(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h) {
    s32 j;
    u8 *s2 = s + lx2;
    u8 *p0 = s;
    u8 *p1 = d;
    u32 a0, a1, b0, b1;

    for (j = 0; j < h; j++) {
        a0 = p0[0]; b0 = s2[0];
        a1 = p0[1]; b1 = s2[1];
        p1[0] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[2]; b0 = s2[2];
        p1[1] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[3]; b1 = s2[3];
        p1[2] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[4]; b0 = s2[4];
        p1[3] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[5]; b1 = s2[5];
        p1[4] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[6]; b0 = s2[6];
        p1[5] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[7]; b1 = s2[7];
        p1[6] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[8]; b0 = s2[8];
        p1[7] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[9]; b1 = s2[9];
        p1[8] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[10]; b0 = s2[10];
        p1[9] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[11]; b1 = s2[11];
        p1[10] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[12]; b0 = s2[12];
        p1[11] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[13]; b1 = s2[13];
        p1[12] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[14]; b0 = s2[14];
        p1[13] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[15]; b1 = s2[15];
        p1[14] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        p1[15] = (u32)(a1 + p0[16] + b1 + s2[16] + 2) >> 2;
        p0 += lx;
        s2 += lx;
        p1 += lx;
    }
}

void mpeg_mc_hv_copy_8(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h) {
    s32 j;
    u8 *s2 = s + lx2;
    u8 *p0 = s;
    u8 *p1 = d;
    u32 a0, a1, b0, b1;

    for (j = 0; j < h; j++) {
        a0 = p0[0]; b0 = s2[0];
        a1 = p0[1]; b1 = s2[1];
        p1[0] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[2]; b0 = s2[2];
        p1[1] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[3]; b1 = s2[3];
        p1[2] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[4]; b0 = s2[4];
        p1[3] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[5]; b1 = s2[5];
        p1[4] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[6]; b0 = s2[6];
        p1[5] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[7]; b1 = s2[7];
        p1[6] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        p1[7] = (u32)(a1 + p0[8] + b1 + s2[8] + 2) >> 2;
        p0 += lx;
        s2 += lx;
        p1 += lx;
    }
}

void mpeg_mc_hv_avg_16(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h) {
    s32 j;
    u8 *s2 = s + lx2;
    u8 *p1 = d;
    u32 x0, x1, a, s0, s1, b0, b1;

    if (((u32)lx << 1) & 1U) {
        u32 t1 = s[0];
        u32 t2 = s[1];
        u32 t3 = p1[0];
        *p1 = (u8)((t1 ^ t2) + t3);
    }
    for (j = 0; j < h; j++) {
        s0 = s[0]; b0 = s2[0]; x0 = s0 + b0;
        s1 = s[1]; b1 = s2[1]; x1 = s1 + b1 + 2;
        p1[0] = (u32)(p1[0] + ((u32)(x0 + x1) >> 2) + 1) >> 1;
        s0 = s[2]; b0 = s2[2]; a = s0 + b0;
        p1[1] = (u32)(p1[1] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s1 = s[3]; b1 = s2[3]; a = s1 + b1;
        p1[2] = (u32)(p1[2] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s0 = s[4]; b0 = s2[4]; a = s0 + b0;
        p1[3] = (u32)(p1[3] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s1 = s[5]; b1 = s2[5]; a = s1 + b1;
        p1[4] = (u32)(p1[4] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s0 = s[6]; b0 = s2[6]; a = s0 + b0;
        p1[5] = (u32)(p1[5] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s1 = s[7]; b1 = s2[7]; a = s1 + b1;
        p1[6] = (u32)(p1[6] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s0 = s[8]; b0 = s2[8]; a = s0 + b0;
        p1[7] = (u32)(p1[7] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s1 = s[9]; b1 = s2[9]; a = s1 + b1;
        p1[8] = (u32)(p1[8] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s0 = s[10]; b0 = s2[10]; a = s0 + b0;
        p1[9] = (u32)(p1[9] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s1 = s[11]; b1 = s2[11]; a = s1 + b1;
        p1[10] = (u32)(p1[10] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s0 = s[12]; b0 = s2[12]; a = s0 + b0;
        p1[11] = (u32)(p1[11] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s1 = s[13]; b1 = s2[13]; a = s1 + b1;
        p1[12] = (u32)(p1[12] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s0 = s[14]; b0 = s2[14]; a = s0 + b0;
        p1[13] = (u32)(p1[13] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        {
            u32 t;
            s1 = s[15]; b1 = s2[15]; t = s1 + b1;
            p1[14] = (u32)(p1[14] + ((u32)(t + x1) >> 2) + 1) >> 1;
            x1 = t + 2;
        }
        p1[15] = (u32)(p1[15] + ((u32)(x1 + s[16] + s2[16]) >> 2) + 1) >> 1;
        s += lx;
        s2 += lx;
        p1 += lx;
    }
    if (((u32)lx << 1) & 1U) {
        u32 z = F5_PTR_ADDR(p1);
        MPEG_MC_SCHED_PAD_PTR(z, p1);
        a = z;
        MPEG_MC_SCHED_PAD_80(a);
        *p1 = (u8)a;
    }
}

void mpeg_mc_hv_avg_8(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h) {
    s32 j;
    u8 *s2 = s + lx2;
    u8 *p1 = d;
    u32 x0, x1, a, s0, s1, b0, b1;

    if (((u32)lx << 1) & 1U) {
        u32 t1 = s[0];
        u32 t2 = s[1];
        u32 t3 = p1[0];
        *p1 = (u8)((t1 ^ t2) + t3);
    }
    for (j = 0; j < h; j++) {
        s0 = s[0]; b0 = s2[0]; x0 = s0 + b0;
        s1 = s[1]; b1 = s2[1]; x1 = s1 + b1 + 2;
        p1[0] = (u32)(p1[0] + ((u32)(x0 + x1) >> 2) + 1) >> 1;
        s0 = s[2]; b0 = s2[2]; a = s0 + b0;
        p1[1] = (u32)(p1[1] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s1 = s[3]; b1 = s2[3]; a = s1 + b1;
        p1[2] = (u32)(p1[2] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s0 = s[4]; b0 = s2[4]; a = s0 + b0;
        p1[3] = (u32)(p1[3] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s1 = s[5]; b1 = s2[5]; a = s1 + b1;
        p1[4] = (u32)(p1[4] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s0 = s[6]; b0 = s2[6]; a = s0 + b0;
        p1[5] = (u32)(p1[5] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        {
            u32 t;
            s1 = s[7]; b1 = s2[7]; t = s1 + b1;
            p1[6] = (u32)(p1[6] + ((u32)(t + x1) >> 2) + 1) >> 1;
            x1 = t + 2;
        }
        p1[7] = (u32)(p1[7] + ((u32)(s[8] + s2[8] + x1) >> 2) + 1) >> 1;
        s += lx;
        s2 += lx;
        p1 += lx;
    }
    if (((u32)lx << 1) & 1U) {
        a = F5_PTR_ADDR(p1);
        MPEG_MC_SCHED_PAD_PTR(a, p1);
        *p1 = (u8)a;
    }
}
