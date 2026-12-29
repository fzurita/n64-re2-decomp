/* fmv/mpeg_picture.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

#define MPEG_SLICE_START_CODE_MIN   0x101
#define MPEG_SLICE_START_CODE_MAX   0x1AF
#define MPEG_MB_INTRA               0x01
#define MPEG_MB_PATTERN             0x02
#define MPEG_MB_MOTION_BACKWARD     0x04
#define MPEG_MB_MOTION_FORWARD      0x08
#define MPEG_MB_QUANT               0x10
#define MPEG_MB_WEIGHT              0x20
#define MPEG_MB_CLASS4              0x40
#define MPEG_DCT_BLOCK_SIZE         0x40
#define MPEG_CLIP_OFFSET_INTRA      128
#define MPEG_START_CODE_PREFIX_BITS 23
#define MPEG_START_CODE_BITS        32
#define MPEG_MACROBLOCK_SIZE        16

typedef struct { F5_PTR_CELL(u8) p; } PtrBox;
typedef struct {
    F5_PTR_CELL(u8) Rdbfr;
    u8 pad04[4];
    F5_PTR_CELL(u8) Rdptr;
    u32 Bfr;
    s32 Incnt;
    u8 pad14[4];
    F5_PTR_CELL(u8) Rdmax;
    s32 intra_quantizer_matrix[64];
    s32 non_intra_quantizer_matrix[64];
    s32 chroma_intra_quantizer_matrix[64];
    s32 chroma_non_intra_quantizer_matrix[64];
    s32 MPEG2_Flag;
    s32 scalable_mode;
    s32 q_scale_type;
    s32 alternate_scan;
    s32 intra_vlc_format;
    s32 priority_breakpoint;
    s32 quantizer_scale;
    s16 block[12][64];
} LayerData;

extern F5_PTR_CELL(u8) g_mpeg_current_frame[3];
extern F5_PTR_CELL(u8) g_mpeg_backward_ref_frame[3];
extern F5_PTR_CELL(u8) g_mpeg_forward_ref_frame[3];
extern F5_PTR_CELL(u8) g_mpeg_aux_frame[3];
extern s32 g_mpeg_coded_picture_width;
extern s32 g_mpeg_chroma_width;
extern s32 g_mpeg_picture_coding_type;
extern s32 g_mpeg_picture_structure;
extern s32 g_mpeg_second_field;
extern s32 g_mpeg_spatial_ref_flag;
extern u8 k_mpeg_nonlinear_qscale[];
extern s32 g_mpeg_mb_width;
extern s32 g_mpeg_mb_height;
extern s32 g_mpeg_chroma_format;
extern s32 g_mpeg_block_count;
extern s32 g_mpeg_f_code_fwd;
extern s32 g_mpeg_f_code_bwd;
extern s32 g_mpeg_full_pel_fwd_vec;
extern s32 g_mpeg_full_pel_bwd_vec;
extern s32 g_mpeg_fault_flag;
extern s32 g_mpeg_f_code_fwd_h;
extern s32 g_mpeg_f_code_fwd_v;
extern s32 g_mpeg_f_code_bwd_h;
extern s32 g_mpeg_f_code_bwd_v;
extern s32 g_mpeg_concealment_mvs;
extern s32 g_mpeg_two_streams;
extern LayerData g_mpeg_base_layer;
extern LayerData g_mpeg_enhan_layer;
extern F5_PTR_CELL(LayerData) g_mpeg_cur_layer;
extern u8 k_mpeg_stw_type_table[3][4];
extern u8 k_mpeg_stw_class_table[9];
extern s32 g_mpeg_frame_pred_frame_dct;
extern s32 g_mpeg_stw_table_idx;
extern s32 g_mpeg_base_layer_blocks;
extern s32 g_mpeg_enhan_layer_blocks;
extern F5_PTR_CELL(u8) g_mpeg_clip_table;

extern s32 mpeg_show_bits(s32);
extern void mpeg_flush_buffer(s32);
extern void mpeg_flush_buffer32(void);
extern s32 mpeg_get_bits(s32);
extern void mpeg_decode_mpeg1_intra_block(s32, s32 *);
extern void mpeg_decode_mpeg1_non_intra_block(s32);
extern void mpeg_decode_mpeg2_intra_block(s32, s32 *);
extern void mpeg_decode_mpeg2_non_intra_block(s32);
extern void mpeg_next_start_code(void);
extern s32 mpeg_slice_header(void);
extern s32 mpeg_get_coded_block_pattern(void);
extern s32 mpeg_get_mb_addr_increment(void);
extern void mpeg_fast_idct(s16 *);
extern void mpeg_motion_vectors(s32 (*)[2][2], s32 *, s32 (*)[2], s32, s32, s32, s32, s32, s32, s32);
extern void mpeg_motion_vector(s32 *, s32 *, s32, s32, s32, s32, s32);
extern void mpeg_form_predictions(s32, s32, s32, s32, s32 (*)[2][2], s32 (*)[2], s32 *, s32);
extern s32 mpeg_get_macroblock_type(void);
extern void mpeg_submit_yuv_planes(void *);
void mpeg_decode_picture_data(s32 framenum);
void mpeg_macroblock_modes(s32 *pmacroblock_type, s32 *pstype, s32 *pstwtype,
                    s32 *pmotion_type, s32 *pmotion_vector_count,
                    s32 *pmv_format, s32 *pdmv, s32 *pmvscale, s32 *pdct_type);
void mpeg_clear_block(s32 comp);
void mpeg_sum_block(s32 comp);
void mpeg_add_block(s32 comp, s32 bx, s32 by, s32 dct_type, s32 addflag);

void mpeg_decode_picture(s32 framenum) {
    s32 cc;
    u8 *tmp;

    if (g_mpeg_picture_structure == 3 && g_mpeg_second_field) {
        g_mpeg_second_field = 0;
    }

    for (cc = 0; cc < 3; cc++) {
        if (g_mpeg_picture_coding_type == 3) {
            F5_PTR_SET(((PtrBox *)g_mpeg_current_frame)[cc].p, u8, F5_PTR_GET(g_mpeg_aux_frame[cc], u8));
        } else {
            if (!g_mpeg_second_field) {
                tmp = F5_PTR_GET(g_mpeg_forward_ref_frame[cc], u8);
                F5_PTR_SET(g_mpeg_forward_ref_frame[cc], u8, F5_PTR_GET(g_mpeg_backward_ref_frame[cc], u8));
                F5_PTR_SET(g_mpeg_backward_ref_frame[cc], u8, tmp);
            }
            F5_PTR_SET(((PtrBox *)g_mpeg_current_frame)[cc].p, u8, F5_PTR_GET(g_mpeg_backward_ref_frame[cc], u8));
        }
        if (g_mpeg_picture_structure == 2) {
            PtrBox *b = &((PtrBox *)g_mpeg_current_frame)[cc]; u8 *v = F5_PTR_GET(b->p, u8); if (cc == 0) v += g_mpeg_coded_picture_width; else v += g_mpeg_chroma_width; F5_PTR_SET(b->p, u8, v);
        }
    }

    mpeg_decode_picture_data(framenum);

    if (framenum != 0) {
        if ((g_mpeg_picture_structure == 3 || g_mpeg_second_field) && !g_mpeg_spatial_ref_flag) {
            if (g_mpeg_picture_coding_type == 3) {
                mpeg_submit_yuv_planes(g_mpeg_aux_frame);
            } else {
                mpeg_submit_yuv_planes(g_mpeg_forward_ref_frame);
            }
        }
    }

    if (g_mpeg_picture_structure != 3) {
        g_mpeg_second_field = !g_mpeg_second_field;
    }
}

void mpeg_output_last_frame(void) {
    mpeg_submit_yuv_planes(g_mpeg_backward_ref_frame);
}

void mpeg_decode_picture_data(s32 framenum) {
    s32 MBA, MBAmax, MBAinc;
    s32 snr_MBA, snr_MBAinc;
    s32 macroblock_type, motion_type, dct_type;
    s32 stwtype, stwclass;
    s32 mv_count, mv_format, dmv, mvscale;
    s32 snr_macroblock_type, snr_dct_type, dummy;
    s32 cbp, snr_cbp;
    s32 comp;
    s32 bx, by;
    s32 code;
    s32 slice_vert_pos_ext;
    s32 quantizer_scale_code;
    s32 dc_dct_pred[3];
    s32 PMV[2][2][2];
    s32 motion_vertical_field_select[2][2];
    s32 dmvector[2];

    MBAmax = g_mpeg_mb_width * g_mpeg_mb_height;
    if (g_mpeg_picture_structure != 3) {
        MBAmax >>= 1;
    }

    MBA = 0;
    MBAinc = 0;

    if (g_mpeg_two_streams && g_mpeg_enhan_layer.scalable_mode == 3) {
        snr_MBA = 0;
        snr_MBAinc = 0;
    }

    g_mpeg_fault_flag = 0;

    for (;;) {
        F5_PTR_SET(g_mpeg_cur_layer, LayerData, &g_mpeg_base_layer);

        if (MBAinc == 0) {
            if (g_mpeg_base_layer.scalable_mode == 1 && g_mpeg_base_layer.priority_breakpoint == 1) {
                F5_PTR_SET(g_mpeg_cur_layer, LayerData, &g_mpeg_enhan_layer);
            }

            if (!mpeg_show_bits(MPEG_START_CODE_PREFIX_BITS) || g_mpeg_fault_flag) {
resync:
                g_mpeg_fault_flag = 0;
                F5_PTR_SET(g_mpeg_cur_layer, LayerData, &g_mpeg_base_layer);

                if (MBA >= MBAmax) {
                    return;
                }

                mpeg_next_start_code();
                code = mpeg_show_bits(MPEG_START_CODE_BITS);

                if (code < MPEG_SLICE_START_CODE_MIN || code > MPEG_SLICE_START_CODE_MAX) {
                    return;
                }

                mpeg_flush_buffer32();
                slice_vert_pos_ext = mpeg_slice_header();

                if (g_mpeg_base_layer.scalable_mode == 1) {
                    F5_PTR_SET(g_mpeg_cur_layer, LayerData, &g_mpeg_enhan_layer);
                    mpeg_next_start_code();
                    code = mpeg_show_bits(MPEG_START_CODE_BITS);
                    if (code < MPEG_SLICE_START_CODE_MIN || code > MPEG_SLICE_START_CODE_MAX) {
                        return;
                    }
                    mpeg_flush_buffer32();
                    slice_vert_pos_ext = mpeg_slice_header();
                    if (g_mpeg_base_layer.priority_breakpoint != 1) {
                        F5_PTR_SET(g_mpeg_cur_layer, LayerData, &g_mpeg_base_layer);
                    }
                }

                MBAinc = mpeg_get_mb_addr_increment();
                if (g_mpeg_fault_flag) {
                    goto resync;
                }

                dc_dct_pred[0] = dc_dct_pred[1] = dc_dct_pred[2] = 0;
                PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
                PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;

                MBA = ((slice_vert_pos_ext << 7) + (code & BYTE_MASK) - 1) * g_mpeg_mb_width + MBAinc - 1;
                MBAinc = 1;
            } else {
                if (MBA >= MBAmax) {
                    return;
                }

                if (g_mpeg_base_layer.scalable_mode == 1 && g_mpeg_base_layer.priority_breakpoint == 1) {
                    F5_PTR_SET(g_mpeg_cur_layer, LayerData, &g_mpeg_enhan_layer);
                }

                MBAinc = mpeg_get_mb_addr_increment();
                if (g_mpeg_fault_flag) {
                    goto resync;
                }
            }
        }

        if (MBA >= MBAmax) {
            return;
        }

        if (MBAinc == 1) {
            if (g_mpeg_base_layer.scalable_mode == 1) {
                if (g_mpeg_base_layer.priority_breakpoint < 3) {
                    F5_PTR_SET(g_mpeg_cur_layer, LayerData, &g_mpeg_enhan_layer);
                } else {
                    F5_PTR_SET(g_mpeg_cur_layer, LayerData, &g_mpeg_base_layer);
                }
            }

            mpeg_macroblock_modes(&macroblock_type, &stwtype, &stwclass,
                           &motion_type, &mv_count, &mv_format, &dmv, &mvscale,
                           &dct_type);

            if (g_mpeg_fault_flag) {
                goto resync;
            }

            if (macroblock_type & MPEG_MB_QUANT) {
                quantizer_scale_code = mpeg_get_bits(5);
                if (F5_PTR_GET(g_mpeg_cur_layer, LayerData)->MPEG2_Flag) {
                    F5_PTR_GET(g_mpeg_cur_layer, LayerData)->quantizer_scale = F5_PTR_GET(g_mpeg_cur_layer, LayerData)->q_scale_type ? k_mpeg_nonlinear_qscale[quantizer_scale_code] : (quantizer_scale_code << 1);
                } else {
                    F5_PTR_GET(g_mpeg_cur_layer, LayerData)->quantizer_scale = quantizer_scale_code;
                }

                if (g_mpeg_base_layer.scalable_mode == 1) {
                    g_mpeg_base_layer.quantizer_scale = F5_PTR_GET(g_mpeg_cur_layer, LayerData)->quantizer_scale;
                }
            }

            if ((macroblock_type & 8) || ((macroblock_type & 1) && g_mpeg_concealment_mvs)) {
                if (F5_PTR_GET(g_mpeg_cur_layer, LayerData)->MPEG2_Flag) {
                    mpeg_motion_vectors(PMV, dmvector, motion_vertical_field_select,
                                   0, mv_count, mv_format, g_mpeg_f_code_fwd_h, g_mpeg_f_code_fwd_v,
                                   dmv, mvscale);
                } else {
                    mpeg_motion_vector(PMV[0][0], dmvector, g_mpeg_f_code_fwd, g_mpeg_f_code_fwd, 0, 0, g_mpeg_full_pel_fwd_vec);
                }
            }

            if (g_mpeg_fault_flag) {
                goto resync;
            }

            if (macroblock_type & 4) {
                if (F5_PTR_GET(g_mpeg_cur_layer, LayerData)->MPEG2_Flag) {
                    mpeg_motion_vectors(PMV, dmvector, motion_vertical_field_select,
                                   1, mv_count, mv_format, g_mpeg_f_code_bwd_h, g_mpeg_f_code_bwd_v,
                                   0, mvscale);
                } else {
                    mpeg_motion_vector(PMV[0][1], dmvector, g_mpeg_f_code_bwd, g_mpeg_f_code_bwd, 0, 0, g_mpeg_full_pel_bwd_vec);
                }
            }

            if (g_mpeg_fault_flag) {
                goto resync;
            }

            if ((macroblock_type & 1) && g_mpeg_concealment_mvs) {
                mpeg_flush_buffer(1);
            }

            if (g_mpeg_base_layer.scalable_mode == 1 && g_mpeg_base_layer.priority_breakpoint == 3) {
                F5_PTR_SET(g_mpeg_cur_layer, LayerData, &g_mpeg_enhan_layer);
            }

            if (macroblock_type & 2) {
                cbp = mpeg_get_coded_block_pattern();
                if (g_mpeg_chroma_format == 2) {
                    cbp = (cbp << 2) | mpeg_get_bits(2);
                } else if (g_mpeg_chroma_format == 3) {
                    cbp = (cbp << 6) | mpeg_get_bits(6);
                }
            } else {
                cbp = (macroblock_type & 1) ? (1 << g_mpeg_block_count) - 1 : 0;
            }

            if (g_mpeg_fault_flag) {
                goto resync;
            }

            for (comp = 0; comp < g_mpeg_block_count; comp++) {
                if (g_mpeg_base_layer.scalable_mode == 1) {
                    F5_PTR_SET(g_mpeg_cur_layer, LayerData, &g_mpeg_base_layer);
                }

                mpeg_clear_block(comp);

                if (cbp & (1 << (g_mpeg_block_count - 1 - comp))) {
                    if (macroblock_type & 1) {
                        if (F5_PTR_GET(g_mpeg_cur_layer, LayerData)->MPEG2_Flag) {
                            mpeg_decode_mpeg2_intra_block(comp, dc_dct_pred);
                        } else {
                            mpeg_decode_mpeg1_intra_block(comp, dc_dct_pred);
                        }
                    } else {
                        if (F5_PTR_GET(g_mpeg_cur_layer, LayerData)->MPEG2_Flag) {
                            mpeg_decode_mpeg2_non_intra_block(comp);
                        } else {
                            mpeg_decode_mpeg1_non_intra_block(comp);
                        }
                    }
                    if (g_mpeg_fault_flag) {
                        goto resync;
                    }
                }
            }

            if (!(macroblock_type & 1)) {
                dc_dct_pred[0] = dc_dct_pred[1] = dc_dct_pred[2] = 0;
            }

            if ((macroblock_type & 1) && !g_mpeg_concealment_mvs) {
                PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
                PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;
            }

            if ((g_mpeg_picture_coding_type == 2) && !(macroblock_type & (8 | 1))) {
                PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
                if (g_mpeg_picture_structure == 3) {
                    motion_type = 2;
                } else {
                    motion_type = 1;
                    motion_vertical_field_select[0][0] = (g_mpeg_picture_structure == 2);
                }
            }

            if (stwclass == 4) {
                PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
                PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;
            }
        } else {
            if (g_mpeg_base_layer.scalable_mode == 1) {
                F5_PTR_SET(g_mpeg_cur_layer, LayerData, &g_mpeg_base_layer);
            }

            for (comp = 0; comp < g_mpeg_block_count; comp++) {
                mpeg_clear_block(comp);
            }

            dc_dct_pred[0] = dc_dct_pred[1] = dc_dct_pred[2] = 0;

            if (g_mpeg_picture_coding_type == 2) {
                PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
            }

            if (g_mpeg_picture_structure == 3) {
                motion_type = 2;
            } else {
                motion_type = 1;
                motion_vertical_field_select[0][0] = motion_vertical_field_select[0][1] = (g_mpeg_picture_structure == 2);
            }

            cbp = 0;
            stwtype = (g_mpeg_picture_coding_type == 1) ? 8 : 0;
            macroblock_type &= ~1;
        }

        snr_cbp = 0;

        if (g_mpeg_two_streams && g_mpeg_enhan_layer.scalable_mode == 3) {
            F5_PTR_SET(g_mpeg_cur_layer, LayerData, &g_mpeg_enhan_layer);

            if (snr_MBAinc == 0) {
                if (!mpeg_show_bits(MPEG_START_CODE_PREFIX_BITS)) {
                    mpeg_next_start_code();
                    code = mpeg_show_bits(MPEG_START_CODE_BITS);
                    if (code < MPEG_SLICE_START_CODE_MIN || code > MPEG_SLICE_START_CODE_MAX) {
                        return;
                    }
                    mpeg_flush_buffer32();
                    slice_vert_pos_ext = mpeg_slice_header();
                    snr_MBAinc = mpeg_get_mb_addr_increment();
                    snr_MBA = ((slice_vert_pos_ext << 7) + (code & BYTE_MASK) - 1) * g_mpeg_mb_width + snr_MBAinc - 1;
                    snr_MBAinc = 1;
                } else {
                    if (snr_MBA >= MBAmax) {
                        return;
                    }
                    snr_MBAinc = mpeg_get_mb_addr_increment();
                }
            }

            if (snr_MBA != MBA) {
                return;
            }

            if (snr_MBAinc == 1) {
                mpeg_macroblock_modes(&snr_macroblock_type, &dummy, &dummy,
                               &dummy, &dummy, &dummy, &dummy, &dummy,
                               &snr_dct_type);

                if (snr_macroblock_type & 2) {
                    dct_type = snr_dct_type;
                }

                if (snr_macroblock_type & MPEG_MB_QUANT) {
                    quantizer_scale_code = mpeg_get_bits(5);
                    F5_PTR_GET(g_mpeg_cur_layer, LayerData)->quantizer_scale = F5_PTR_GET(g_mpeg_cur_layer, LayerData)->q_scale_type ? k_mpeg_nonlinear_qscale[quantizer_scale_code] : (quantizer_scale_code << 1);
                }

                if (snr_macroblock_type & 2) {
                    snr_cbp = mpeg_get_coded_block_pattern();
                    if (g_mpeg_chroma_format == 2) {
                        snr_cbp = (snr_cbp << 2) | mpeg_get_bits(2);
                    } else if (g_mpeg_chroma_format == 3) {
                        snr_cbp = (snr_cbp << 6) | mpeg_get_bits(6);
                    }
                } else {
                    snr_cbp = 0;
                }

                for (comp = 0; comp < g_mpeg_block_count; comp++) {
                    mpeg_clear_block(comp);
                    if (snr_cbp & (1 << (g_mpeg_block_count - 1 - comp))) {
                        mpeg_decode_mpeg2_non_intra_block(comp);
                    }
                }
            } else {
                for (comp = 0; comp < g_mpeg_block_count; comp++) {
                    mpeg_clear_block(comp);
                }
            }

            F5_PTR_SET(g_mpeg_cur_layer, LayerData, &g_mpeg_base_layer);
        }

        bx = MPEG_MACROBLOCK_SIZE * (MBA % g_mpeg_mb_width);
        by = MPEG_MACROBLOCK_SIZE * (MBA / g_mpeg_mb_width);

        if (!(macroblock_type & 1)) {
            mpeg_form_predictions(bx, by, macroblock_type, motion_type, PMV,
                           motion_vertical_field_select, dmvector, stwtype);
        }

        if (g_mpeg_base_layer.scalable_mode == 1) {
            F5_PTR_SET(g_mpeg_cur_layer, LayerData, &g_mpeg_base_layer);
        }

        comp = 0;
        while (comp < g_mpeg_block_count) {
            if (((cbp | snr_cbp) >> (g_mpeg_block_count - 1 - comp)) & 1) {
                if (g_mpeg_two_streams && g_mpeg_enhan_layer.scalable_mode == 3 && ((snr_cbp >> (g_mpeg_block_count - 1 - comp)) & 1)) {
                    mpeg_sum_block(comp);
                }
                mpeg_fast_idct(F5_PTR_GET(g_mpeg_cur_layer, LayerData)->block[comp]);
                mpeg_add_block(comp, bx, by, dct_type, (macroblock_type & 1) == 0);
            }
            comp++;
        }

        MBA++;
        MBAinc--;

        if (g_mpeg_two_streams && g_mpeg_enhan_layer.scalable_mode == 3) {
            snr_MBA++;
            snr_MBAinc--;
        }
    }
}

void mpeg_macroblock_modes(s32 *pmacroblock_type, s32 *pstype, s32 *pstwtype,
                    s32 *pmotion_type, s32 *pmotion_vector_count,
                    s32 *pmv_format, s32 *pdmv, s32 *pmvscale, s32 *pdct_type) {
    s32 macroblock_type;
    s32 stwtype, stwcode, stwclass;
    s32 motion_type, motion_vector_count, mv_format, dmv, mvscale;
    s32 dct_type;

    macroblock_type = mpeg_get_macroblock_type();

    if (g_mpeg_fault_flag)
        return;

    if (macroblock_type & MPEG_MB_WEIGHT) {
        if (g_mpeg_stw_table_idx != 0) {
            stwcode = mpeg_get_bits(2);
            stwtype = k_mpeg_stw_type_table[g_mpeg_stw_table_idx - 1][stwcode];
        } else {
            stwtype = 4;
        }
    } else {
        stwtype = (macroblock_type & MPEG_MB_CLASS4) ? 8 : 0;
    }

    stwclass = k_mpeg_stw_class_table[stwtype];

    if (macroblock_type & (MPEG_MB_MOTION_FORWARD | MPEG_MB_MOTION_BACKWARD)) {
        if (g_mpeg_picture_structure == 3) {
            motion_type = g_mpeg_frame_pred_frame_dct ? 2 : mpeg_get_bits(2);
        } else {
            motion_type = mpeg_get_bits(2);
        }
    } else if ((macroblock_type & MPEG_MB_INTRA) && g_mpeg_concealment_mvs) {
        motion_type = (g_mpeg_picture_structure == 3) ? 2 : 1;
    }

    if (g_mpeg_picture_structure == 3) {
        motion_vector_count = (motion_type == 1 && stwclass < 2) ? 2 : 1;
        mv_format = (motion_type == 2) ? 1 : 0;
    } else {
        motion_vector_count = (motion_type == 2) ? 2 : 1;
        mv_format = 0;
    }

    dmv = (motion_type == 3);
    mvscale = ((mv_format == 0) && (g_mpeg_picture_structure == 3));

    if ((g_mpeg_picture_structure == 3) && (!g_mpeg_frame_pred_frame_dct) && (macroblock_type & (MPEG_MB_INTRA | MPEG_MB_PATTERN))) {
        dct_type = mpeg_get_bits(1);
    } else {
        dct_type = 0;
    }

    *pmacroblock_type = macroblock_type;
    *pstype = stwtype;
    *pstwtype = stwclass;
    *pmotion_type = motion_type;
    *pmotion_vector_count = motion_vector_count;
    *pmv_format = mv_format;
    *pdmv = dmv;
    *pmvscale = mvscale;
    *pdct_type = dct_type;
}

void mpeg_clear_block(s32 comp) {
    s64 *p = (s64 *)F5_PTR_GET(g_mpeg_cur_layer, LayerData)->block[comp];
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;
    p[14] = 0;
    p[15] = 0;
}

void mpeg_sum_block(s32 comp) {
    s32 block_offset;
    s32 i;
    u16 *enhan_ptr;
    u16 *base_ptr;
    u16 enhan_val;

    block_offset = comp << 7;
    base_ptr = (u16 *)((u8 *)&g_mpeg_base_layer_blocks + block_offset);
    enhan_ptr = (u16 *)((u8 *)&g_mpeg_enhan_layer_blocks + block_offset);
    i = 0;
    do {
        enhan_val = *enhan_ptr;
        enhan_ptr += 1;
        i += 1;
        *base_ptr += enhan_val;
        base_ptr += 1;
    } while (i < MPEG_DCT_BLOCK_SIZE);
}

void mpeg_add_block(s32 comp, s32 bx, s32 by, s32 dct_type, s32 addflag) {
    s32 cc, i, iincr;
    u8 *rfp;
    s16 *bp;
    u8 *clp;

    clp = F5_PTR_GET(g_mpeg_clip_table, u8) + (addflag ? 0 : MPEG_CLIP_OFFSET_INTRA);

    cc = (comp < 4) ? 0 : (comp & 1) + 1;

    if (cc == 0) {
        if (g_mpeg_picture_structure == 3) {
            if (dct_type) {
                rfp = F5_PTR_GET(g_mpeg_current_frame[0], u8) + g_mpeg_coded_picture_width * (by + ((comp & 2) >> 1)) + bx + ((comp & 1) << 3);
                iincr = g_mpeg_coded_picture_width << 1;
            } else {
                rfp = F5_PTR_GET(g_mpeg_current_frame[0], u8) + g_mpeg_coded_picture_width * (by + ((comp & 2) << 2)) + bx + ((comp & 1) << 3);
                iincr = g_mpeg_coded_picture_width;
            }
        } else {
            rfp = F5_PTR_GET(g_mpeg_current_frame[0], u8) + (g_mpeg_coded_picture_width << 1) * (by + ((comp & 2) << 2)) + bx + ((comp & 1) << 3);
            iincr = g_mpeg_coded_picture_width << 1;
        }
    } else {
        if (g_mpeg_chroma_format != 3) {
            bx >>= 1;
        }
        if (g_mpeg_chroma_format == 1) {
            by >>= 1;
        }
        if (g_mpeg_picture_structure == 3) {
            if (dct_type && (g_mpeg_chroma_format != 1)) {
                rfp = F5_PTR_GET(g_mpeg_current_frame[cc], u8) + g_mpeg_chroma_width * (by + ((comp & 2) >> 1)) + bx + (comp & 8);
                iincr = g_mpeg_chroma_width << 1;
            } else {
                rfp = F5_PTR_GET(g_mpeg_current_frame[cc], u8) + g_mpeg_chroma_width * (by + ((comp & 2) << 2)) + bx + (comp & 8);
                iincr = g_mpeg_chroma_width;
            }
        } else {
            rfp = F5_PTR_GET(g_mpeg_current_frame[cc], u8) + (g_mpeg_chroma_width << 1) * (by + ((comp & 2) << 2)) + bx + (comp & 8);
            iincr = g_mpeg_chroma_width << 1;
        }
    }

    bp = F5_PTR_GET(g_mpeg_cur_layer, LayerData)->block[comp];

    if (addflag) {
        for (i = 0; i < 8; i++) {
            rfp[0] = clp[bp[0] + rfp[0]];
            rfp[1] = clp[bp[1] + rfp[1]];
            rfp[2] = clp[bp[2] + rfp[2]];
            rfp[3] = clp[bp[3] + rfp[3]];
            rfp[4] = clp[bp[4] + rfp[4]];
            rfp[5] = clp[bp[5] + rfp[5]];
            rfp[6] = clp[bp[6] + rfp[6]];
            rfp[7] = clp[bp[7] + rfp[7]];
            rfp += iincr;
            bp += 8;
        }
    } else {
        for (i = 0; i < 8; i++) {
            rfp[0] = clp[bp[0]];
            rfp[1] = clp[bp[1]];
            rfp[2] = clp[bp[2]];
            rfp[3] = clp[bp[3]];
            rfp[4] = clp[bp[4]];
            rfp[5] = clp[bp[5]];
            rfp[6] = clp[bp[6]];
            rfp[7] = clp[bp[7]];
            rfp += iincr;
            bp += 8;
        }
    }
}
