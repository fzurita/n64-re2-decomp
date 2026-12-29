/* fmv/mpeg_header.c (17 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"

typedef enum MpegStartCode {
    MPEG_SC_PICTURE_START   = 0x100,
    MPEG_SC_USER_DATA       = 0x1B2,
    MPEG_SC_SEQUENCE_HEADER = 0x1B3,
    MPEG_SC_EXTENSION_START = 0x1B5,
    MPEG_SC_SEQUENCE_END    = 0x1B7,
    MPEG_SC_GROUP_START     = 0x1B8
} MpegStartCode;

#define MPEG_VERT_SIZE_SLICE_EXT_MIN 0xAF1
#define MPEG_SIZE_12BIT_MASK         0xFFF
#define MPEG_SPATIAL_OFF_SIGN_BIT    0x4000
#define MPEG_SPATIAL_OFF_SIGN_WRAP   0x8000
#define MPEG_QMAT_SIZE               64
#define MPEG_DEFAULT_NON_INTRA_QVAL  16
#define MPEG_BITS_START_CODE_PREFIX  24
#define MPEG_BITS_START_CODE         32
#define MPEG_BITS_FRAME_SIZE         12
#define MPEG_BITS_BIT_RATE           18
#define MPEG_BITS_VBV_BUFFER_SIZE    10
#define MPEG_BITS_TEMPORAL_REF       10
#define MPEG_BITS_VBV_DELAY          16
#define MPEG_BITS_BIT_RATE_EXT       12
#define MPEG_BITS_DISPLAY_SIZE       14
#define MPEG_BITS_LOWER_LAYER_SIZE   14
#define MPEG_BITS_FRAME_CENTER_OFF   16
#define MPEG_BITS_SPATIAL_OFFSET     15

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
    u8 pad0[0x10];
    s32 incnt;
    u8 pad14[8];
    s32 intra_quantizer_matrix[64];
    s32 non_intra_quantizer_matrix[64];
    s32 chroma_intra_quantizer_matrix[64];
    s32 chroma_non_intra_quantizer_matrix[64];
    s32 mpeg2_flag;
    s32 scalable_mode;
    s32 q_scale_type;
    s32 alternate_scan;
    s32 pict_scal;
    s32 priority_breakpoint;
    s32 quantizer_scale;
} MpegLayerData;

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
extern F5_PTR_CELL(MpegLayerData) g_mpeg_cur_layer;

extern s32 mpeg_get_bits32(void);
extern void mpeg_flush_buffer32(void);
extern s32 mpeg_get_bits1(void);
extern u32 mpeg_show_bits(s32);
extern void mpeg_flush_buffer(s32);
extern s32 mpeg_get_bits(s32);
s32 mpeg_get_hdr(void);
void mpeg_next_start_code(void);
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
    s32 ret;

    F5_PTR_SET(g_mpeg_cur_layer, MpegLayerData, &g_mpeg_base_layer);
    ret = mpeg_get_hdr();
    if (*(s32 *)&g_mpeg_two_streams != 0) {
        F5_PTR_SET(g_mpeg_cur_layer, MpegLayerData, &g_mpeg_enhan_layer);
        mpeg_get_hdr();
        F5_PTR_SET(g_mpeg_cur_layer, MpegLayerData, &g_mpeg_base_layer);
    }
    return ret;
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

void mpeg_next_start_code(void) {
    s32 start_code;
    s32 flush_bits;

    flush_bits = F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->incnt;
    flush_bits &= 7;
    do {
        mpeg_flush_buffer(flush_bits);
        start_code = mpeg_show_bits(MPEG_BITS_START_CODE_PREFIX);
        flush_bits = 8;
    } while (start_code != 1);
}

void mpeg_sequence_header(void) {
    s32 i;

    g_mpeg_horizontal_size = mpeg_get_bits(MPEG_BITS_FRAME_SIZE);
    g_mpeg_vertical_size = mpeg_get_bits(MPEG_BITS_FRAME_SIZE);
    mpeg_get_bits(4);
    mpeg_get_bits(4);
    mpeg_get_bits(MPEG_BITS_BIT_RATE);
    mpeg_flush_buffer(1);
    mpeg_get_bits(MPEG_BITS_VBV_BUFFER_SIZE);
    mpeg_get_bits(1);
    if (mpeg_get_bits(1)) {
        for (i = 0; i < MPEG_QMAT_SIZE; i++) {
            F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->intra_quantizer_matrix[k_mpeg_zigzag_scan[i]] = mpeg_get_bits(8);
        }
    } else {
        for (i = 0; i < MPEG_QMAT_SIZE; i++) {
            F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->intra_quantizer_matrix[i] = k_mpeg_default_intra_qmat[i];
        }
    }
    if (mpeg_get_bits(1)) {
        for (i = 0; i < MPEG_QMAT_SIZE; i++) {
            F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->non_intra_quantizer_matrix[k_mpeg_zigzag_scan[i]] = mpeg_get_bits(8);
        }
    } else {
        for (i = 0; i < MPEG_QMAT_SIZE; i++) {
            F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->non_intra_quantizer_matrix[i] = MPEG_DEFAULT_NON_INTRA_QVAL;
        }
    }
    for (i = 0; i < MPEG_QMAT_SIZE; i++) {
        F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->chroma_intra_quantizer_matrix[i] = F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->intra_quantizer_matrix[i];
        F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->chroma_non_intra_quantizer_matrix[i] = F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->non_intra_quantizer_matrix[i];
    }
    mpeg_extension_and_user_data();
}

void mpeg_gop_header(void) {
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
    F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->pict_scal = 0;
    mpeg_get_bits(MPEG_BITS_TEMPORAL_REF);
    g_mpeg_picture_coding_type = mpeg_get_bits(3);
    mpeg_get_bits(MPEG_BITS_VBV_DELAY);
    if ((u32)(g_mpeg_picture_coding_type - 2) < 2U) {
        g_mpeg_full_pel_fwd_vec = mpeg_get_bits(1);
        g_mpeg_f_code_fwd = mpeg_get_bits(3) - 1;
    }
    if (g_mpeg_picture_coding_type == 3) {
        g_mpeg_full_pel_bwd_vec = mpeg_get_bits(1);
        g_mpeg_f_code_bwd = mpeg_get_bits(3) - 1;
    }
    mpeg_extra_bit_information();
    mpeg_extension_and_user_data();
}

s32 mpeg_slice_header(void) {
    s32 q_scale_code;
    s32 slice_vert_pos_ext;

    if (F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->mpeg2_flag != 0) {
        slice_vert_pos_ext = 0;
        if (g_mpeg_vertical_size >= MPEG_VERT_SIZE_SLICE_EXT_MIN) {
            slice_vert_pos_ext = mpeg_get_bits(3);
        }
    } else {
        slice_vert_pos_ext = 0;
    }
    if (F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->scalable_mode == 1) {
        F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->priority_breakpoint = mpeg_get_bits(7);
    }
    q_scale_code = mpeg_get_bits(5);
    {
        MpegLayerData *p = F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData);
        s32 v;
        if (p->mpeg2_flag != 0) {
            if (p->q_scale_type != 0) {
                v = k_mpeg_nonlinear_qscale[q_scale_code];
            } else {
                v = q_scale_code * 2;
            }
        } else {
            v = q_scale_code;
        }
        p->quantizer_scale = v;
    }
    if (mpeg_get_bits(1) != 0) {
        mpeg_get_bits(1);
        mpeg_flush_buffer(7);
        mpeg_extra_bit_information();
    }
    return slice_vert_pos_ext;
}

void mpeg_extension_and_user_data(void) {
    u32 code;
    s32 ext_ID;

    mpeg_next_start_code();
    while ((code = mpeg_show_bits(MPEG_BITS_START_CODE)) == MPEG_SC_EXTENSION_START || code == MPEG_SC_USER_DATA) {
        if (code == MPEG_SC_EXTENSION_START) {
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
    s32 horiz_size_ext;
    s32 vert_size_ext;
    MpegLayerData *layer;

    layer = F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData);
    layer->mpeg2_flag = 1;
    layer->scalable_mode = 0;
    mpeg_get_bits(8);
    g_mpeg_progressive_sequence = mpeg_get_bits(1);
    g_mpeg_chroma_format = mpeg_get_bits(2);
    horiz_size_ext = mpeg_get_bits(2);
    vert_size_ext = mpeg_get_bits(2);
    mpeg_get_bits(MPEG_BITS_BIT_RATE_EXT);
    mpeg_flush_buffer(1);
    mpeg_get_bits(8);
    mpeg_get_bits(1);
    mpeg_get_bits(2);
    mpeg_get_bits(5);
    g_mpeg_horizontal_size = (horiz_size_ext << 12) | (g_mpeg_horizontal_size & MPEG_SIZE_12BIT_MASK);
    g_mpeg_vertical_size = (vert_size_ext << 12) | (g_mpeg_vertical_size & MPEG_SIZE_12BIT_MASK);
}

void mpeg_sequence_display_extension(void) {
    mpeg_get_bits(3);
    if (mpeg_get_bits(1) != 0) {
        mpeg_get_bits(8);
        mpeg_get_bits(8);
        g_mpeg_matrix_coefficients = mpeg_get_bits(8);
    }
    mpeg_get_bits(MPEG_BITS_DISPLAY_SIZE);
    mpeg_flush_buffer(1);
    mpeg_get_bits(MPEG_BITS_DISPLAY_SIZE);
}

void mpeg_quant_matrix_extension(void) {
    s32 i;

    if (mpeg_get_bits(1)) {
        for (i = 0; i < MPEG_QMAT_SIZE; i++) {
            F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->chroma_intra_quantizer_matrix[k_mpeg_zigzag_scan[i]] =
                F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->intra_quantizer_matrix[k_mpeg_zigzag_scan[i]] = mpeg_get_bits(8);
        }
    }
    if (mpeg_get_bits(1)) {
        for (i = 0; i < MPEG_QMAT_SIZE; i++) {
            F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->chroma_non_intra_quantizer_matrix[k_mpeg_zigzag_scan[i]] =
                F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->non_intra_quantizer_matrix[k_mpeg_zigzag_scan[i]] = mpeg_get_bits(8);
        }
    }
    if (mpeg_get_bits(1)) {
        for (i = 0; i < MPEG_QMAT_SIZE; i++) {
            F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->chroma_intra_quantizer_matrix[k_mpeg_zigzag_scan[i]] = mpeg_get_bits(8);
        }
    }
    if (mpeg_get_bits(1)) {
        for (i = 0; i < MPEG_QMAT_SIZE; i++) {
            F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->chroma_non_intra_quantizer_matrix[k_mpeg_zigzag_scan[i]] = mpeg_get_bits(8);
        }
    }
}

void mpeg_sequence_scalable_extension(void) {
    F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->scalable_mode = mpeg_get_bits(2) + 1;
    mpeg_get_bits(4);
    if (F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->scalable_mode == 2) {
        g_mpeg_lower_layer_pred_width = mpeg_get_bits(MPEG_BITS_LOWER_LAYER_SIZE);
        mpeg_flush_buffer(1);
        g_mpeg_lower_layer_pred_height = mpeg_get_bits(MPEG_BITS_LOWER_LAYER_SIZE);
        g_mpeg_horiz_subsampling_m = mpeg_get_bits(5);
        g_mpeg_horiz_subsampling_n = mpeg_get_bits(5);
        g_mpeg_vert_subsampling_m = mpeg_get_bits(5);
        g_mpeg_vert_subsampling_n = mpeg_get_bits(5);
    }
}

void mpeg_picture_display_extension(void) {
    s16 frame_center_horiz_off[4];
    s16 frame_center_vert_off[4];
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
        frame_center_horiz_off[i] = mpeg_get_bits(MPEG_BITS_FRAME_CENTER_OFF);
        mpeg_flush_buffer(1);
        frame_center_vert_off[i] = mpeg_get_bits(MPEG_BITS_FRAME_CENTER_OFF);
        mpeg_flush_buffer(1);
    }
}

void mpeg_picture_coding_extension(void) {
    g_mpeg_f_code_fwd_h = mpeg_get_bits(4) - 1;
    g_mpeg_f_code_fwd_v = mpeg_get_bits(4) - 1;
    g_mpeg_f_code_bwd_h = mpeg_get_bits(4) - 1;
    g_mpeg_f_code_bwd_v = mpeg_get_bits(4) - 1;
    g_mpeg_intra_dc_precision = mpeg_get_bits(2);
    g_mpeg_picture_structure = mpeg_get_bits(2);
    g_mpeg_top_field_first = mpeg_get_bits(1);
    g_mpeg_frame_pred_frame_dct = mpeg_get_bits(1);
    g_mpeg_concealment_mvs = mpeg_get_bits(1);
    F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->q_scale_type = mpeg_get_bits(1);
    g_mpeg_intra_vlc_format = mpeg_get_bits(1);
    F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->alternate_scan = mpeg_get_bits(1);
    g_mpeg_repeat_first_field = mpeg_get_bits(1);
    mpeg_get_bits(1);
    g_mpeg_progressive_frame = mpeg_get_bits(1);
    if (mpeg_get_bits(1) != 0) {
        mpeg_get_bits(1);
        mpeg_get_bits(3);
        mpeg_get_bits(1);
        mpeg_get_bits(7);
        mpeg_get_bits(8);
    }
}

void mpeg_picture_spatial_scalable_extension(void) {
    s32 *p;

    F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->pict_scal = 1;
    g_mpeg_lower_layer_temp_ref = mpeg_get_bits(MPEG_BITS_TEMPORAL_REF);
    mpeg_flush_buffer(1);
    p = &g_mpeg_lower_layer_horiz_off;
    *p = mpeg_get_bits(MPEG_BITS_SPATIAL_OFFSET);
    if (*p >= MPEG_SPATIAL_OFF_SIGN_BIT) {
        *p -= MPEG_SPATIAL_OFF_SIGN_WRAP;
    }
    mpeg_flush_buffer(1);
    p = &g_mpeg_lower_layer_vert_off;
    *p = mpeg_get_bits(MPEG_BITS_SPATIAL_OFFSET);
    if (*p >= MPEG_SPATIAL_OFF_SIGN_BIT) {
        *p -= MPEG_SPATIAL_OFF_SIGN_WRAP;
    }
    g_mpeg_stw_table_idx = mpeg_get_bits(2);
    g_mpeg_lower_layer_prog_frame = mpeg_get_bits(1);
    g_mpeg_lower_layer_deint_field = mpeg_get_bits(1);
}

void mpeg_picture_temporal_scalable_extension(void) {

}

void mpeg_extra_bit_information(void) {
    do {
        if (mpeg_get_bits1() == 0) {
            break;
        }
        mpeg_flush_buffer(8);
    } while (1);
}
