/* fmv/mpeg_motion.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"

#define MPEG_MV_RANGE_BASE          0x10
#define MPEG_PIC_STRUCT_TOP_FIELD   1
#define MPEG_PIC_STRUCT_FRAME       3
#define MPEG_BGM_WORK_OFFSET        0x3B807
#define MPEG_BGM_WORK_ALIGN_MASK    (~7)
#define MPEG_BGM_BANK_SLOT          8
#define MPEG_VOL_MAX                0x7F
#define MPEG_VOL_PCT_DENOM          100U
#define MPEG_SPEECH_PAN_CENTER      0x3F
#define MPEG_AUDIO_MODE_SILENCE     3

typedef struct {
    s32 a;
    s32 b;
} Pair8;
typedef struct {
    u16 audio_mode;
    u8 pad02[0xAA];
    u16 speech_bank_id;
    u16 speech_volume;
    u8 padB0[2];
    s16 speech_clip_ids[16];
    s16 speech_cue_frames[16];
    s16 bgm_archive_ids[4];
    s16 bgm_cue_frames[4];
    s16 bgm_song_ids[4];
    s16 bgm_group_ids[4];
} FmvMovieEntry;

extern FmvMovieEntry k_fmvplay_movie_table[];
extern volatile s32 g_fmvplay_movie_idx;
extern s32 g_mpeg_picture_structure;
extern s32 g_mpeg_top_field_first;
extern s32 g_arena_asset_work_buf;
extern u8 g_snd_bgm_master_vol;
extern volatile s32 g_fmvplay_audio_sync_frame;
extern volatile s32 g_mpeg_speech_cue_idx;
extern volatile s32 g_mpeg_bgm_cue_idx;
extern volatile s32 g_mpeg_cur_speech_handle;
extern volatile s32 g_mpeg_prev_speech_handle;
extern volatile s32 g_mpeg_cur_bgm_handle;

extern s32 mpeg_get_bits(s32);
extern s32 mpeg_get_motion_code(void);
extern s32 mpeg_get_dmvector(void);
extern s32 rom_archive_load_entry(s32, void *, s32, void *);
extern u16 se_bank_push_group(u16, u16, u16);
extern void sndSeqVolume(u8, u16, s32, s32);
extern u32 sndSeqPlay(u16, u16, void *, void *);
extern u16 se_bank_remove_group(u16, u16);
extern void sndSeqStop(s32);
extern s32 speech_player_play(s32, s32, s32, s32, s32, s32, s32);
extern u8 speech_player_stop(s32);
extern void sndSilence(void);
void mpeg_motion_vector(s32 *PMV, s32 *dmvector, s32 h_r_size, s32 v_r_size, s32 dmv, s32 mvscale, s32 full_pel_vector);
void mpeg_decode_motion_vector(s32 *pred, s32 r_size, s32 motion_code, s32 motion_residual, s32 full_pel_vector);

void mpeg_motion_vectors(Pair8 *PMV, s32 *dmvector, s32 *motion_vertical_field_select, s32 s, s32 motion_vector_count, s32 mv_format, s32 h_r_size, s32 v_r_size, s32 dmv, s32 mvscale) {
    s32 field_select;

    if (motion_vector_count == 1) {
        if ((mv_format == 0) && (dmv == 0)) {
            field_select = mpeg_get_bits(1);
            motion_vertical_field_select[s] = field_select;
            motion_vertical_field_select[s + 2] = field_select;
        }
        mpeg_motion_vector(&PMV[s].a, dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
        PMV[s + 2].a = PMV[s].a;
        PMV[s + 2].b = PMV[s].b;
        return;
    }
    motion_vertical_field_select[s] = mpeg_get_bits(1);
    mpeg_motion_vector(&PMV[s].a, dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
    motion_vertical_field_select[s + 2] = mpeg_get_bits(1);
    mpeg_motion_vector(&PMV[s + 2].a, dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
}

void mpeg_motion_vector(s32 *PMV, s32 *dmvector, s32 h_r_size, s32 v_r_size, s32 dmv, s32 mvscale, s32 full_pel_vector) {
    s32 motion_code;
    s32 motion_residual;

    motion_code = mpeg_get_motion_code();
    motion_residual = (h_r_size != 0 && motion_code != 0) ? mpeg_get_bits(h_r_size) : 0;
    mpeg_decode_motion_vector(&PMV[0], h_r_size, motion_code, motion_residual, full_pel_vector);
    if (dmv) {
        dmvector[0] = mpeg_get_dmvector();
    }

    motion_code = mpeg_get_motion_code();
    motion_residual = (v_r_size != 0 && motion_code != 0) ? mpeg_get_bits(v_r_size) : 0;
    if (mvscale) {
        PMV[1] >>= 1;
    }
    mpeg_decode_motion_vector(&PMV[1], v_r_size, motion_code, motion_residual, full_pel_vector);
    if (mvscale) {
        PMV[1] <<= 1;
    }
    if (dmv) {
        dmvector[1] = mpeg_get_dmvector();
    }
}

void mpeg_decode_motion_vector(s32 *pred, s32 r_size, s32 motion_code, s32 motion_residual, s32 full_pel_vector) {
    s32 vec;
    s32 lim;

    vec = *pred;
    lim = MPEG_MV_RANGE_BASE << r_size;
    if (full_pel_vector != 0) {
        vec >>= 1;
    }
    if (motion_code > 0) {
        s32 next = vec + 1;
        vec = next + (((motion_code - 1) << r_size) + motion_residual);
        if (vec >= lim) {
            vec -= lim * 2;
        }
    } else if (motion_code < 0) {
        s32 next = vec - 1;
        vec = next - (((-motion_code - 1) << r_size) + motion_residual);
        if (vec < -lim) {
            vec += lim * 2;
        }
    }
    *pred = vec;
    if (full_pel_vector != 0) {
        *pred = vec * 2;
    }
}

void mpeg_dual_prime_arithmetic(s32 DMV[][2], s32 *dmvector, s32 mvx, s32 mvy) {
    if (g_mpeg_picture_structure == MPEG_PIC_STRUCT_FRAME) {
        if (g_mpeg_top_field_first) {
            DMV[0][0] = (mvx > 0 ? (mvx + 1) >> 1 : mvx >> 1) + dmvector[0];
            DMV[0][1] = (mvy > 0 ? (mvy + 1) >> 1 : mvy >> 1) + dmvector[1] - 1;
            DMV[1][0] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[1][1] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        } else {
            DMV[0][0] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[0][1] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            DMV[1][0] = (mvx > 0 ? (mvx + 1) >> 1 : mvx >> 1) + dmvector[0];
            DMV[1][1] = (mvy > 0 ? (mvy + 1) >> 1 : mvy >> 1) + dmvector[1] + 1;
        }
    } else {
        s32 y;
        DMV[0][0] = (mvx > 0 ? (mvx + 1) >> 1 : mvx >> 1) + dmvector[0];
        y = (mvy > 0 ? (mvy + 1) >> 1 : mvy >> 1) + dmvector[1];
        DMV[0][1] = y;
        if (g_mpeg_picture_structure == MPEG_PIC_STRUCT_TOP_FIELD) {
            DMV[0][1] = y - 1;
        } else {
            DMV[0][1] = y + 1;
        }
    }
}

s32 mpeg_audio_start_bgm(s32 archive_id, s32 group_id, s32 song_id) {
    s32 seq_handle;

    rom_archive_load_entry(archive_id, F5_PTR(void, (g_arena_asset_work_buf + MPEG_BGM_WORK_OFFSET) & MPEG_BGM_WORK_ALIGN_MASK), 0, NULL);
    group_id = (u16)group_id;
    se_bank_push_group(group_id, MPEG_BGM_BANK_SLOT, 1);
    seq_handle = sndSeqPlay(group_id, (u16)song_id, F5_PTR(void, (g_arena_asset_work_buf + MPEG_BGM_WORK_OFFSET) & MPEG_BGM_WORK_ALIGN_MASK), NULL);
    sndSeqVolume(((u32)(g_snd_bgm_master_vol * MPEG_VOL_MAX) / MPEG_VOL_PCT_DENOM) & BYTE_MASK, 0, seq_handle, 0);
    return seq_handle;
}

void mpeg_audio_stop_bgm(s32 seq_handle) {
    sndSeqStop(seq_handle);
    se_bank_remove_group(MPEG_BGM_BANK_SLOT, 1);
}

void mpeg_audio_sync_frame(void) {
    if ((g_fmvplay_audio_sync_frame & ~1) == k_fmvplay_movie_table[g_fmvplay_movie_idx].speech_cue_frames[g_mpeg_speech_cue_idx]) {
        s32 handle;
        if (g_mpeg_prev_speech_handle != -1) {
            speech_player_stop(g_mpeg_prev_speech_handle);
        }
        handle = speech_player_play(
            k_fmvplay_movie_table[g_fmvplay_movie_idx].speech_clip_ids[g_mpeg_speech_cue_idx],
            k_fmvplay_movie_table[g_fmvplay_movie_idx].speech_bank_id,
            MPEG_VOL_MAX,
            ((u32)(k_fmvplay_movie_table[g_fmvplay_movie_idx].speech_volume * g_snd_bgm_master_vol) / MPEG_VOL_PCT_DENOM) & BYTE_MASK,
            MPEG_SPEECH_PAN_CENTER,
            MPEG_SPEECH_PAN_CENTER,
            0
        );
        g_mpeg_prev_speech_handle = g_mpeg_cur_speech_handle;
        g_mpeg_cur_speech_handle = handle;
        g_mpeg_speech_cue_idx++;
    }
    if ((g_fmvplay_audio_sync_frame & ~1) == k_fmvplay_movie_table[g_fmvplay_movie_idx].bgm_cue_frames[g_mpeg_bgm_cue_idx]) {
        if (g_mpeg_cur_bgm_handle != -1) {
            mpeg_audio_stop_bgm(g_mpeg_cur_bgm_handle);
        }
        g_mpeg_cur_bgm_handle = mpeg_audio_start_bgm(
            k_fmvplay_movie_table[g_fmvplay_movie_idx].bgm_archive_ids[g_mpeg_bgm_cue_idx],
            k_fmvplay_movie_table[g_fmvplay_movie_idx].bgm_group_ids[g_mpeg_bgm_cue_idx],
            k_fmvplay_movie_table[g_fmvplay_movie_idx].bgm_song_ids[g_mpeg_bgm_cue_idx]
        );
        g_mpeg_bgm_cue_idx++;
    }
}

void mpeg_audio_stop_all(void) {
    if (g_mpeg_cur_speech_handle != -1) {
        speech_player_stop(g_mpeg_cur_speech_handle);
        g_mpeg_cur_speech_handle = -1;
    }
    if (g_mpeg_prev_speech_handle != -1) {
        speech_player_stop(g_mpeg_prev_speech_handle);
        g_mpeg_prev_speech_handle = -1;
    }
    if (g_mpeg_cur_bgm_handle != -1) {
        mpeg_audio_stop_bgm(g_mpeg_cur_bgm_handle);
        g_mpeg_cur_bgm_handle = -1;
    }
    if (k_fmvplay_movie_table[g_fmvplay_movie_idx].audio_mode == MPEG_AUDIO_MODE_SILENCE) {
        sndSilence();
    }
}
