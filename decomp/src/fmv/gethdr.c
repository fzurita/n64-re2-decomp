/* fmv/gethdr.c (17 TUs, profile=gcc281_o2_asn64) */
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

extern s32 Get_Bits32(void);
extern void Flush_Buffer32(void);
extern s32 Get_Bits1(void);
extern u32 Show_Bits(s32);
extern void Flush_Buffer(s32);
extern s32 Get_Bits(s32);
s32 Get_Hdr(void);
void next_start_code(void);
void sequence_header(void);
void group_of_pictures_header(void);
void picture_header(void);
void extension_and_user_data(void);
void sequence_extension(void);
void sequence_display_extension(void);
void quant_matrix_extension(void);
void sequence_scalable_extension(void);
void picture_display_extension(void);
void picture_coding_extension(void);
void picture_spatial_scalable_extension(void);
void picture_temporal_scalable_extension(void);
void extra_bit_information(void);

s32 mpeg_get_headers(void) {
    s32 ret;

    F5_PTR_SET(g_mpeg_cur_layer, MpegLayerData, &g_mpeg_base_layer);
    ret = Get_Hdr();
    if (*(s32 *)&g_mpeg_two_streams != 0) {
        F5_PTR_SET(g_mpeg_cur_layer, MpegLayerData, &g_mpeg_enhan_layer);
        Get_Hdr();
        F5_PTR_SET(g_mpeg_cur_layer, MpegLayerData, &g_mpeg_base_layer);
    }
    return ret;
}

s32 Get_Hdr(void) {
    u32 code;

    for (;;) {
        next_start_code();
        code = Get_Bits32();
        switch (code) {
        case MPEG_SC_SEQUENCE_HEADER:
            sequence_header();
            break;
        case MPEG_SC_GROUP_START:
            group_of_pictures_header();
            break;
        case MPEG_SC_PICTURE_START:
            picture_header();
            return 1;
        case MPEG_SC_SEQUENCE_END:
            return 0;
        default:
            break;
        }
    }
}

void next_start_code(void) {
    s32 start_code;
    s32 flush_bits;

    flush_bits = F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->incnt;
    flush_bits &= 7;
    do {
        Flush_Buffer(flush_bits);
        start_code = Show_Bits(MPEG_BITS_START_CODE_PREFIX);
        flush_bits = 8;
    } while (start_code != 1);
}

void sequence_header(void) {
    s32 i;

    g_mpeg_horizontal_size = Get_Bits(MPEG_BITS_FRAME_SIZE);
    g_mpeg_vertical_size = Get_Bits(MPEG_BITS_FRAME_SIZE);
    Get_Bits(4);
    Get_Bits(4);
    Get_Bits(MPEG_BITS_BIT_RATE);
    Flush_Buffer(1);
    Get_Bits(MPEG_BITS_VBV_BUFFER_SIZE);
    Get_Bits(1);
    if (Get_Bits(1)) {
        for (i = 0; i < MPEG_QMAT_SIZE; i++) {
            F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->intra_quantizer_matrix[k_mpeg_zigzag_scan[i]] = Get_Bits(8);
        }
    } else {
        for (i = 0; i < MPEG_QMAT_SIZE; i++) {
            F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->intra_quantizer_matrix[i] = k_mpeg_default_intra_qmat[i];
        }
    }
    if (Get_Bits(1)) {
        for (i = 0; i < MPEG_QMAT_SIZE; i++) {
            F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->non_intra_quantizer_matrix[k_mpeg_zigzag_scan[i]] = Get_Bits(8);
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
    extension_and_user_data();
}

void group_of_pictures_header(void) {
    Get_Bits(1);
    Get_Bits(5);
    Get_Bits(6);
    Flush_Buffer(1);
    Get_Bits(6);
    Get_Bits(6);
    Get_Bits(1);
    Get_Bits(1);
    extension_and_user_data();
}

void picture_header(void) {
    F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->pict_scal = 0;
    Get_Bits(MPEG_BITS_TEMPORAL_REF);
    g_mpeg_picture_coding_type = Get_Bits(3);
    Get_Bits(MPEG_BITS_VBV_DELAY);
    if ((u32)(g_mpeg_picture_coding_type - 2) < 2U) {
        g_mpeg_full_pel_fwd_vec = Get_Bits(1);
        g_mpeg_f_code_fwd = Get_Bits(3) - 1;
    }
    if (g_mpeg_picture_coding_type == 3) {
        g_mpeg_full_pel_bwd_vec = Get_Bits(1);
        g_mpeg_f_code_bwd = Get_Bits(3) - 1;
    }
    extra_bit_information();
    extension_and_user_data();
}

s32 slice_header(void) {
    s32 q_scale_code;
    s32 slice_vert_pos_ext;

    if (F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->mpeg2_flag != 0) {
        slice_vert_pos_ext = 0;
        if (g_mpeg_vertical_size >= MPEG_VERT_SIZE_SLICE_EXT_MIN) {
            slice_vert_pos_ext = Get_Bits(3);
        }
    } else {
        slice_vert_pos_ext = 0;
    }
    if (F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->scalable_mode == 1) {
        F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->priority_breakpoint = Get_Bits(7);
    }
    q_scale_code = Get_Bits(5);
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
    if (Get_Bits(1) != 0) {
        Get_Bits(1);
        Flush_Buffer(7);
        extra_bit_information();
    }
    return slice_vert_pos_ext;
}

void extension_and_user_data(void) {
    u32 code;
    s32 ext_ID;

    next_start_code();
    while ((code = Show_Bits(MPEG_BITS_START_CODE)) == MPEG_SC_EXTENSION_START || code == MPEG_SC_USER_DATA) {
        if (code == MPEG_SC_EXTENSION_START) {
            Flush_Buffer32();
            ext_ID = Get_Bits(4);
            switch (ext_ID) {
            case MPEG_EXT_SEQUENCE:
                sequence_extension();
                break;
            case MPEG_EXT_SEQUENCE_DISPLAY:
                sequence_display_extension();
                break;
            case MPEG_EXT_QUANT_MATRIX:
                quant_matrix_extension();
                break;
            case MPEG_EXT_SEQUENCE_SCALABLE:
                sequence_scalable_extension();
                break;
            case MPEG_EXT_PICTURE_DISPLAY:
                picture_display_extension();
                break;
            case MPEG_EXT_PICTURE_CODING:
                picture_coding_extension();
                break;
            case MPEG_EXT_PICTURE_SPATIAL_SCALABLE:
                picture_spatial_scalable_extension();
                break;
            case MPEG_EXT_PICTURE_TEMPORAL_SCALABLE:
                picture_temporal_scalable_extension();
                break;
            default:
                break;
            }
        } else {
            Flush_Buffer32();
        }
        next_start_code();
    }
}

void sequence_extension(void) {
    s32 horiz_size_ext;
    s32 vert_size_ext;
    MpegLayerData *layer;

    layer = F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData);
    layer->mpeg2_flag = 1;
    layer->scalable_mode = 0;
    Get_Bits(8);
    g_mpeg_progressive_sequence = Get_Bits(1);
    g_mpeg_chroma_format = Get_Bits(2);
    horiz_size_ext = Get_Bits(2);
    vert_size_ext = Get_Bits(2);
    Get_Bits(MPEG_BITS_BIT_RATE_EXT);
    Flush_Buffer(1);
    Get_Bits(8);
    Get_Bits(1);
    Get_Bits(2);
    Get_Bits(5);
    g_mpeg_horizontal_size = (horiz_size_ext << 12) | (g_mpeg_horizontal_size & MPEG_SIZE_12BIT_MASK);
    g_mpeg_vertical_size = (vert_size_ext << 12) | (g_mpeg_vertical_size & MPEG_SIZE_12BIT_MASK);
}

void sequence_display_extension(void) {
    Get_Bits(3);
    if (Get_Bits(1) != 0) {
        Get_Bits(8);
        Get_Bits(8);
        g_mpeg_matrix_coefficients = Get_Bits(8);
    }
    Get_Bits(MPEG_BITS_DISPLAY_SIZE);
    Flush_Buffer(1);
    Get_Bits(MPEG_BITS_DISPLAY_SIZE);
}

void quant_matrix_extension(void) {
    s32 i;

    if (Get_Bits(1)) {
        for (i = 0; i < MPEG_QMAT_SIZE; i++) {
            F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->chroma_intra_quantizer_matrix[k_mpeg_zigzag_scan[i]] =
                F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->intra_quantizer_matrix[k_mpeg_zigzag_scan[i]] = Get_Bits(8);
        }
    }
    if (Get_Bits(1)) {
        for (i = 0; i < MPEG_QMAT_SIZE; i++) {
            F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->chroma_non_intra_quantizer_matrix[k_mpeg_zigzag_scan[i]] =
                F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->non_intra_quantizer_matrix[k_mpeg_zigzag_scan[i]] = Get_Bits(8);
        }
    }
    if (Get_Bits(1)) {
        for (i = 0; i < MPEG_QMAT_SIZE; i++) {
            F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->chroma_intra_quantizer_matrix[k_mpeg_zigzag_scan[i]] = Get_Bits(8);
        }
    }
    if (Get_Bits(1)) {
        for (i = 0; i < MPEG_QMAT_SIZE; i++) {
            F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->chroma_non_intra_quantizer_matrix[k_mpeg_zigzag_scan[i]] = Get_Bits(8);
        }
    }
}

void sequence_scalable_extension(void) {
    F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->scalable_mode = Get_Bits(2) + 1;
    Get_Bits(4);
    if (F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->scalable_mode == 2) {
        g_mpeg_lower_layer_pred_width = Get_Bits(MPEG_BITS_LOWER_LAYER_SIZE);
        Flush_Buffer(1);
        g_mpeg_lower_layer_pred_height = Get_Bits(MPEG_BITS_LOWER_LAYER_SIZE);
        g_mpeg_horiz_subsampling_m = Get_Bits(5);
        g_mpeg_horiz_subsampling_n = Get_Bits(5);
        g_mpeg_vert_subsampling_m = Get_Bits(5);
        g_mpeg_vert_subsampling_n = Get_Bits(5);
    }
}

void picture_display_extension(void) {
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
        frame_center_horiz_off[i] = Get_Bits(MPEG_BITS_FRAME_CENTER_OFF);
        Flush_Buffer(1);
        frame_center_vert_off[i] = Get_Bits(MPEG_BITS_FRAME_CENTER_OFF);
        Flush_Buffer(1);
    }
}

void picture_coding_extension(void) {
    g_mpeg_f_code_fwd_h = Get_Bits(4) - 1;
    g_mpeg_f_code_fwd_v = Get_Bits(4) - 1;
    g_mpeg_f_code_bwd_h = Get_Bits(4) - 1;
    g_mpeg_f_code_bwd_v = Get_Bits(4) - 1;
    g_mpeg_intra_dc_precision = Get_Bits(2);
    g_mpeg_picture_structure = Get_Bits(2);
    g_mpeg_top_field_first = Get_Bits(1);
    g_mpeg_frame_pred_frame_dct = Get_Bits(1);
    g_mpeg_concealment_mvs = Get_Bits(1);
    F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->q_scale_type = Get_Bits(1);
    g_mpeg_intra_vlc_format = Get_Bits(1);
    F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->alternate_scan = Get_Bits(1);
    g_mpeg_repeat_first_field = Get_Bits(1);
    Get_Bits(1);
    g_mpeg_progressive_frame = Get_Bits(1);
    if (Get_Bits(1) != 0) {
        Get_Bits(1);
        Get_Bits(3);
        Get_Bits(1);
        Get_Bits(7);
        Get_Bits(8);
    }
}

void picture_spatial_scalable_extension(void) {
    s32 *p;

    F5_PTR_GET(g_mpeg_cur_layer, MpegLayerData)->pict_scal = 1;
    g_mpeg_lower_layer_temp_ref = Get_Bits(MPEG_BITS_TEMPORAL_REF);
    Flush_Buffer(1);
    p = &g_mpeg_lower_layer_horiz_off;
    *p = Get_Bits(MPEG_BITS_SPATIAL_OFFSET);
    if (*p >= MPEG_SPATIAL_OFF_SIGN_BIT) {
        *p -= MPEG_SPATIAL_OFF_SIGN_WRAP;
    }
    Flush_Buffer(1);
    p = &g_mpeg_lower_layer_vert_off;
    *p = Get_Bits(MPEG_BITS_SPATIAL_OFFSET);
    if (*p >= MPEG_SPATIAL_OFF_SIGN_BIT) {
        *p -= MPEG_SPATIAL_OFF_SIGN_WRAP;
    }
    g_mpeg_stw_table_idx = Get_Bits(2);
    g_mpeg_lower_layer_prog_frame = Get_Bits(1);
    g_mpeg_lower_layer_deint_field = Get_Bits(1);
}

void picture_temporal_scalable_extension(void) {

}

void extra_bit_information(void) {
    do {
        if (Get_Bits1() == 0) {
            break;
        }
        Flush_Buffer(8);
    } while (1);
}
