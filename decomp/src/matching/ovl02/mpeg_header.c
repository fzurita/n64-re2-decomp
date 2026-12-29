/* Merged Pure-C TU: ovl02/ovl02_mod_05 (17 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef enum MpegStartCode {
    MPEG_SC_PICTURE_START   = 0x100,
    MPEG_SC_SEQUENCE_HEADER = 0x1B3,
    MPEG_SC_SEQUENCE_END    = 0x1B7,
    MPEG_SC_GROUP_START     = 0x1B8
} MpegStartCode;

typedef enum MpegExtensionId {
    MPEG_EXT_SEQUENCE                  = 1,
    MPEG_EXT_SEQUENCE_DISPLAY          = 2,
    MPEG_EXT_QUANT_MATRIX              = 3,
    MPEG_EXT_SEQUENCE_SCALABLE         = 5,
    MPEG_EXT_PICTURE_DISPLAY           = 7,
    MPEG_EXT_PICTURE_CODING            = 8,
    MPEG_EXT_PICTURE_SPATIAL_SCALABLE  = 9,
    MPEG_EXT_PICTURE_TEMPORAL_SCALABLE = 10
} MpegExtensionId;

typedef struct {
    u8 pad0[0x1C];
    s32 intra_quantizer_matrix[64];
    s32 non_intra_quantizer_matrix[64];
    s32 chroma_intra_quantizer_matrix[64];
    s32 chroma_non_intra_quantizer_matrix[64];
} LayerData;
typedef struct {
    u8 pad[0x41C];
    s32 mpeg2_flag;
    s32 scalable_mode;
    s32 q_scale_type;
    u8 pad2[8];
    void *priority_breakpoint;
    s32 quantizer_scale;
} MpegSliceLayer;
typedef struct {
    u8 pad[0x1C];
    s32 intra[64];
    s32 non_intra[64];
    s32 chroma_intra[64];
    s32 chroma_non_intra[64];
} MpegQuantMatrixLayer;

extern s32 g_mpeg_two_streams;
extern s32 g_mpeg_base_layer;
extern s32 g_mpeg_enhan_layer;
extern s32 g_mpeg_horizontal_size;
extern s32 g_mpeg_vertical_size;
extern u8 k_mpeg_zigzag_scan[];
extern u8 k_mpeg_default_intra_qmat[];
extern s32 g_mpeg_picture_coding_type;
extern s32 g_mpeg_f_code_fwd;
extern s32 g_mpeg_f_code_bwd;
extern s32 g_mpeg_full_pel_fwd_vec;
extern s32 g_mpeg_full_pel_bwd_vec;
extern u8 k_mpeg_nonlinear_qscale[];
extern s32 g_mpeg_chroma_format;
extern s32 g_mpeg_progressive_sequence;
extern s32 g_mpeg_matrix_coefficients;
extern s32 g_mpeg_lower_layer_pred_width;
extern s32 g_mpeg_lower_layer_pred_height;
extern s32 g_mpeg_horiz_subsampling_m;
extern s32 g_mpeg_horiz_subsampling_n;
extern s32 g_mpeg_vert_subsampling_m;
extern s32 g_mpeg_vert_subsampling_n;
extern s32 g_mpeg_picture_structure;
extern s32 g_mpeg_repeat_first_field;
extern s32 g_mpeg_f_code_fwd_h;
extern s32 g_mpeg_f_code_fwd_v;
extern s32 g_mpeg_f_code_bwd_h;
extern s32 g_mpeg_f_code_bwd_v;
extern s32 g_mpeg_intra_dc_precision;
extern s32 g_mpeg_top_field_first;
extern s32 g_mpeg_frame_pred_frame_dct;
extern s32 g_mpeg_concealment_mvs;
extern s32 g_mpeg_intra_vlc_format;
extern s32 g_mpeg_progressive_frame;
extern s32 g_mpeg_stw_table_idx;
extern s32 g_mpeg_lower_layer_temp_ref;
extern s32 g_mpeg_lower_layer_horiz_off;
extern s32 g_mpeg_lower_layer_vert_off;
extern s32 g_mpeg_lower_layer_prog_frame;
extern s32 g_mpeg_lower_layer_deint_field;

extern u32 mpeg_get_bits32();
extern void mpeg_flush_buffer32(void);
extern s32 mpeg_get_bits1();
s32 mpeg_get_hdr(void);
s32 mpeg_next_start_code(void);
void mpeg_sequence_header(void);
void mpeg_gop_header(void);
void mpeg_picture_header(void);
void mpeg_extension_and_user_data(void);
void mpeg_sequence_extension(void);
void mpeg_sequence_display_extension(void);
void mpeg_quant_matrix_extension(void);
void mpeg_sequence_scalable_extension(void);
void mpeg_picture_display_extension(void);
void mpeg_picture_coding_extension(void);
void mpeg_picture_spatial_scalable_extension(void);
void mpeg_picture_temporal_scalable_extension(void);
void mpeg_extra_bit_information(void);

s32 mpeg_get_headers(void) {
    extern s32 g_mpeg_cur_layer;

    s32 temp_s1;

    *(s32 *)((s32)&g_mpeg_cur_layer) = ((s32)&g_mpeg_base_layer);
    temp_s1 = mpeg_get_hdr();
    if (*(s32 *)((s32)&g_mpeg_two_streams) != 0) {
        *(s32 *)((s32)&g_mpeg_cur_layer) = ((s32)&g_mpeg_enhan_layer);
        mpeg_get_hdr();
        *(s32 *)((s32)&g_mpeg_cur_layer) = ((s32)&g_mpeg_base_layer);
    }
    return temp_s1;
}

s32 mpeg_get_hdr(void) {
    u32 code;

    for (;;) {
        mpeg_next_start_code();
        code = mpeg_get_bits32();
        switch (code) {
        case MPEG_SC_SEQUENCE_HEADER:
            mpeg_sequence_header();
            break;
        case MPEG_SC_GROUP_START:
            mpeg_gop_header();
            break;
        case MPEG_SC_PICTURE_START:
            mpeg_picture_header();
            return 1;
        case MPEG_SC_SEQUENCE_END:
            return 0;
        default:
            break;
        }
    }
}

s32 mpeg_next_start_code(void) {
    extern s32 mpeg_show_bits();
    extern s32 mpeg_flush_buffer();
    extern s32 g_mpeg_cur_layer;

    s32 temp_v0;
    s32 var_a0;

    var_a0 = (*(s32 *)((s8 *)(g_mpeg_cur_layer) + (0x10)));
    var_a0 &= 7;
    do {
        mpeg_flush_buffer(var_a0);
        temp_v0 = mpeg_show_bits(0x18);
        var_a0 = 8;
    } while (temp_v0 != 1);
    return temp_v0;
}

void mpeg_sequence_header(void) {
    extern void mpeg_flush_buffer(s32);
    extern s32 mpeg_get_bits(s32);
    extern LayerData *g_mpeg_cur_layer;

    s32 i;

    g_mpeg_horizontal_size = mpeg_get_bits(12);
    g_mpeg_vertical_size = mpeg_get_bits(12);
    mpeg_get_bits(4);
    mpeg_get_bits(4);
    mpeg_get_bits(18);
    mpeg_flush_buffer(1);
    mpeg_get_bits(10);
    mpeg_get_bits(1);
    if (mpeg_get_bits(1)) {
        for (i = 0; i < 64; i++) {
            g_mpeg_cur_layer->intra_quantizer_matrix[k_mpeg_zigzag_scan[i]] = mpeg_get_bits(8);
        }
    } else {
        for (i = 0; i < 64; i++) {
            g_mpeg_cur_layer->intra_quantizer_matrix[i] = k_mpeg_default_intra_qmat[i];
        }
    }
    if (mpeg_get_bits(1)) {
        for (i = 0; i < 64; i++) {
            g_mpeg_cur_layer->non_intra_quantizer_matrix[k_mpeg_zigzag_scan[i]] = mpeg_get_bits(8);
        }
    } else {
        for (i = 0; i < 64; i++) {
            g_mpeg_cur_layer->non_intra_quantizer_matrix[i] = 16;
        }
    }
    for (i = 0; i < 64; i++) {
        g_mpeg_cur_layer->chroma_intra_quantizer_matrix[i] = g_mpeg_cur_layer->intra_quantizer_matrix[i];
        g_mpeg_cur_layer->chroma_non_intra_quantizer_matrix[i] = g_mpeg_cur_layer->non_intra_quantizer_matrix[i];
    }
    mpeg_extension_and_user_data();
}

void mpeg_gop_header(void) {
    extern s32 mpeg_flush_buffer();
    extern s32 mpeg_get_bits();

    mpeg_get_bits(1);
    mpeg_get_bits(5);
    mpeg_get_bits(6);
    mpeg_flush_buffer(1);
    mpeg_get_bits(6);
    mpeg_get_bits(6);
    mpeg_get_bits(1);
    mpeg_get_bits(1);
    mpeg_extension_and_user_data();
}

void mpeg_picture_header(void) {
    extern s32 mpeg_get_bits();
    extern s32 g_mpeg_cur_layer;

    (*(s32 *)((s8 *)(*(void **)((s32)&g_mpeg_cur_layer)) + (0x42C))) = 0;
    mpeg_get_bits(0xA);
    *(s32 *)((s32)&g_mpeg_picture_coding_type) = mpeg_get_bits(3);
    mpeg_get_bits(0x10);
    if ((u32) (*(s32 *)((s32)&g_mpeg_picture_coding_type) - 2) < 2U) {
        *(s32 *)((s32)&g_mpeg_full_pel_fwd_vec) = mpeg_get_bits(1);
        *(s32 *)((s32)&g_mpeg_f_code_fwd) = mpeg_get_bits(3) - 1;
    }
    if (*(s32 *)((s32)&g_mpeg_picture_coding_type) == 3) {
        *(s32 *)((s32)&g_mpeg_full_pel_bwd_vec) = mpeg_get_bits(1);
        *(s32 *)((s32)&g_mpeg_f_code_bwd) = mpeg_get_bits(3) - 1;
    }
    mpeg_extra_bit_information();
    mpeg_extension_and_user_data();
}

void *mpeg_slice_header(void) {
    extern s32 mpeg_flush_buffer();
    extern void *mpeg_get_bits();
    extern MpegSliceLayer *g_mpeg_cur_layer;

    s32 temp_a0;
    void *var_s1;

    if (g_mpeg_cur_layer->mpeg2_flag != 0) {
        var_s1 = NULL;
        if (g_mpeg_vertical_size >= 0xAF1) {
            var_s1 = mpeg_get_bits(3);
        }
    } else {
        var_s1 = NULL;
    }
    if (g_mpeg_cur_layer->scalable_mode == 1) {
        g_mpeg_cur_layer->priority_breakpoint = mpeg_get_bits(7);
    }
    temp_a0 = (s32) mpeg_get_bits(5);
    {
        MpegSliceLayer *p = g_mpeg_cur_layer;
        s32 v;
        if (p->mpeg2_flag != 0) {
            if (p->q_scale_type != 0) {
                v = k_mpeg_nonlinear_qscale[temp_a0];
            } else {
                v = temp_a0 * 2;
            }
        } else {
            v = temp_a0;
        }
        p->quantizer_scale = v;
    }
    if (mpeg_get_bits(1) != NULL) {
        mpeg_get_bits(1);
        mpeg_flush_buffer(7);
        mpeg_extra_bit_information();
    }
    return var_s1;
}

void mpeg_extension_and_user_data(void) {
    extern u32 mpeg_show_bits(s32);
    extern u32 mpeg_get_bits(s32);

    u32 code;
    s32 ext_ID;

    mpeg_next_start_code();
    while ((code = mpeg_show_bits(32)) == 0x1B5 || code == 0x1B2) {
        if (code == 0x1B5) {
            mpeg_flush_buffer32();
            ext_ID = mpeg_get_bits(4);
            switch (ext_ID) {
            case MPEG_EXT_SEQUENCE:
                mpeg_sequence_extension();
                break;
            case MPEG_EXT_SEQUENCE_DISPLAY:
                mpeg_sequence_display_extension();
                break;
            case MPEG_EXT_QUANT_MATRIX:
                mpeg_quant_matrix_extension();
                break;
            case MPEG_EXT_SEQUENCE_SCALABLE:
                mpeg_sequence_scalable_extension();
                break;
            case MPEG_EXT_PICTURE_DISPLAY:
                mpeg_picture_display_extension();
                break;
            case MPEG_EXT_PICTURE_CODING:
                mpeg_picture_coding_extension();
                break;
            case MPEG_EXT_PICTURE_SPATIAL_SCALABLE:
                mpeg_picture_spatial_scalable_extension();
                break;
            case MPEG_EXT_PICTURE_TEMPORAL_SCALABLE:
                mpeg_picture_temporal_scalable_extension();
                break;
            default:
                break;
            }
        } else {
            mpeg_flush_buffer32();
        }
        mpeg_next_start_code();
    }
}

void mpeg_sequence_extension(void) {
    extern s32 mpeg_flush_buffer();
    extern s32 mpeg_get_bits();
    extern s32 g_mpeg_cur_layer;

    s32 temp_s0;
    s32 temp_s1;
    void *temp_v1;

    temp_v1 = *(void **)((s32)&g_mpeg_cur_layer);
    (*(s32 *)((s8 *)(temp_v1) + (0x41C))) = 1;
    (*(s32 *)((s8 *)(temp_v1) + (0x420))) = 0;
    mpeg_get_bits(8);
    *(s32 *)((s32)&g_mpeg_progressive_sequence) = mpeg_get_bits(1);
    *(s32 *)((s32)&g_mpeg_chroma_format) = mpeg_get_bits(2);
    temp_s0 = mpeg_get_bits(2);
    temp_s1 = mpeg_get_bits(2);
    mpeg_get_bits(0xC);
    mpeg_flush_buffer(1);
    mpeg_get_bits(8);
    mpeg_get_bits(1);
    mpeg_get_bits(2);
    mpeg_get_bits(5);
    *(s32 *)((s32)&g_mpeg_horizontal_size) = (temp_s0 << 0xC) | (*(s32 *)((s32)&g_mpeg_horizontal_size) & 0xFFF);
    *(s32 *)((s32)&g_mpeg_vertical_size) = (temp_s1 << 0xC) | (*(s32 *)((s32)&g_mpeg_vertical_size) & 0xFFF);
}

void mpeg_sequence_display_extension(void) {
    extern s32 mpeg_flush_buffer();
    extern s32 mpeg_get_bits();

    mpeg_get_bits(3);
    if (mpeg_get_bits(1) != 0) {
        mpeg_get_bits(8);
        mpeg_get_bits(8);
        *(s32 *)((s32)&g_mpeg_matrix_coefficients) = mpeg_get_bits(8);
    }
    mpeg_get_bits(0xE);
    mpeg_flush_buffer(1);
    mpeg_get_bits(0xE);
}

void mpeg_quant_matrix_extension(void) {
    extern s32 mpeg_get_bits(s32);
    extern MpegQuantMatrixLayer *g_mpeg_cur_layer;

    s32 i;

    if (mpeg_get_bits(1)) {
        for (i = 0; i < 64; i++) {
            g_mpeg_cur_layer->chroma_intra[k_mpeg_zigzag_scan[i]] =
                g_mpeg_cur_layer->intra[k_mpeg_zigzag_scan[i]] = mpeg_get_bits(8);
        }
    }
    if (mpeg_get_bits(1)) {
        for (i = 0; i < 64; i++) {
            g_mpeg_cur_layer->chroma_non_intra[k_mpeg_zigzag_scan[i]] =
                g_mpeg_cur_layer->non_intra[k_mpeg_zigzag_scan[i]] = mpeg_get_bits(8);
        }
    }
    if (mpeg_get_bits(1)) {
        for (i = 0; i < 64; i++) {
            g_mpeg_cur_layer->chroma_intra[k_mpeg_zigzag_scan[i]] = mpeg_get_bits(8);
        }
    }
    if (mpeg_get_bits(1)) {
        for (i = 0; i < 64; i++) {
            g_mpeg_cur_layer->chroma_non_intra[k_mpeg_zigzag_scan[i]] = mpeg_get_bits(8);
        }
    }
}

void mpeg_sequence_scalable_extension(void) {
    extern s32 mpeg_flush_buffer();
    extern s32 mpeg_get_bits();
    extern s32 g_mpeg_cur_layer;

    (*(s32 *)((s8 *)(*(void **)((s32)&g_mpeg_cur_layer)) + (0x420))) = (s32) (mpeg_get_bits(2) + 1);
    mpeg_get_bits(4);
    if ((*(s32 *)((s8 *)(*(void **)((s32)&g_mpeg_cur_layer)) + (0x420))) == 2) {
        *(s32 *)((s32)&g_mpeg_lower_layer_pred_width) = mpeg_get_bits(0xE);
        mpeg_flush_buffer(1);
        *(s32 *)((s32)&g_mpeg_lower_layer_pred_height) = mpeg_get_bits(0xE);
        *(s32 *)((s32)&g_mpeg_horiz_subsampling_m) = mpeg_get_bits(5);
        *(s32 *)((s32)&g_mpeg_horiz_subsampling_n) = mpeg_get_bits(5);
        *(s32 *)((s32)&g_mpeg_vert_subsampling_m) = mpeg_get_bits(5);
        *(s32 *)((s32)&g_mpeg_vert_subsampling_n) = mpeg_get_bits(5);
    }
}

void mpeg_picture_display_extension(void) {
    extern s32 mpeg_flush_buffer();
    extern s32 mpeg_get_bits();

    s16 sp10[4];
    s16 sp18[4];
    s32 i;
    s32 n;

    if ((g_mpeg_progressive_sequence != 0) || (g_mpeg_picture_structure != 3)) {
        n = 1;
    } else {
        n = 2;
        if (g_mpeg_repeat_first_field != 0) {
            n = 3;
        }
    }
    for (i = 0; i < n; i++) {
        sp10[i] = mpeg_get_bits(0x10);
        mpeg_flush_buffer(1);
        sp18[i] = mpeg_get_bits(0x10);
        mpeg_flush_buffer(1);
    }
}

void mpeg_picture_coding_extension(void) {
    extern s32 mpeg_get_bits();
    extern s32 g_mpeg_cur_layer;

    *(s32 *)((s32)&g_mpeg_f_code_fwd_h) = mpeg_get_bits(4) - 1;
    *(s32 *)((s32)&g_mpeg_f_code_fwd_v) = mpeg_get_bits(4) - 1;
    *(s32 *)((s32)&g_mpeg_f_code_bwd_h) = mpeg_get_bits(4) - 1;
    *(s32 *)((s32)&g_mpeg_f_code_bwd_v) = mpeg_get_bits(4) - 1;
    *(s32 *)((s32)&g_mpeg_intra_dc_precision) = mpeg_get_bits(2);
    *(s32 *)((s32)&g_mpeg_picture_structure) = mpeg_get_bits(2);
    *(s32 *)((s32)&g_mpeg_top_field_first) = mpeg_get_bits(1);
    *(s32 *)((s32)&g_mpeg_frame_pred_frame_dct) = mpeg_get_bits(1);
    *(s32 *)((s32)&g_mpeg_concealment_mvs) = mpeg_get_bits(1);
    (*(s32 *)((s8 *)(*(void **)((s32)&g_mpeg_cur_layer)) + (0x424))) = mpeg_get_bits(1);
    *(s32 *)((s32)&g_mpeg_intra_vlc_format) = mpeg_get_bits(1);
    (*(s32 *)((s8 *)(*(void **)((s32)&g_mpeg_cur_layer)) + (0x428))) = mpeg_get_bits(1);
    *(s32 *)((s32)&g_mpeg_repeat_first_field) = mpeg_get_bits(1);
    mpeg_get_bits(1);
    *(s32 *)((s32)&g_mpeg_progressive_frame) = mpeg_get_bits(1);
    if (mpeg_get_bits(1) != 0) {
        mpeg_get_bits(1);
        mpeg_get_bits(3);
        mpeg_get_bits(1);
        mpeg_get_bits(7);
        mpeg_get_bits(8);
    }
}

void mpeg_picture_spatial_scalable_extension(void) {
    extern s32 mpeg_flush_buffer();
    extern s32 mpeg_get_bits();
    extern s32 g_mpeg_cur_layer;

    s32 *p;

    (*(s32 *)((s8 *)(g_mpeg_cur_layer) + (0x42C))) = 1;
    g_mpeg_lower_layer_temp_ref = mpeg_get_bits(0xA);
    mpeg_flush_buffer(1);
    p = &g_mpeg_lower_layer_horiz_off;
    *p = mpeg_get_bits(0xF);
    if (*p >= 0x4000) {
        *p -= 0x8000;
    }
    mpeg_flush_buffer(1);
    p = &g_mpeg_lower_layer_vert_off;
    *p = mpeg_get_bits(0xF);
    if (*p >= 0x4000) {
        *p -= 0x8000;
    }
    g_mpeg_stw_table_idx = mpeg_get_bits(2);
    g_mpeg_lower_layer_prog_frame = mpeg_get_bits(1);
    g_mpeg_lower_layer_deint_field = mpeg_get_bits(1);
}

void mpeg_picture_temporal_scalable_extension(void) {

}

void mpeg_extra_bit_information(void) {
    extern s32 mpeg_flush_buffer();

    do {
        if (mpeg_get_bits1() == 0) {
            break;
        }
        mpeg_flush_buffer(8);
    } while (1);
}
