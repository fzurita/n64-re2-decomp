typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 *Rdbfr;
    u8 pad04[4];
    u8 *Rdptr;
    u32 Bfr;
    s32 Incnt;
    u8 pad14[4];
    u8 *Rdmax;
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

extern s32 ovl02_8017bbb0(s32);
extern void ovl02_8017bbe8(s32);
extern s32 ovl02_8017bd8c(void);
extern s32 ovl02_8017bec8(s32);
extern void ovl02_8017bf30(s32, s32 *);
extern void ovl02_8017c38c(s32);
extern void ovl02_8017c788(s32, s32 *);
extern void ovl02_8017cc94(s32);
extern void ovl02_8017d214(void);
extern s32 ovl02_8017d524(void);
extern void ovl02_8017ebb8(s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
extern void ovl02_8017ede4(s32);
extern void ovl02_8017ee88(s32);
extern void ovl02_8017eed4(s32, s32, s32, s32, s32);
extern s32 ovl02_8017f7dc(void);
extern s32 ovl02_8017f870(void);
extern void ovl02_8017ff78(s16 *);
extern void ovl02_80180150(s32 (*)[2][2], s32 *, s32 (*)[2], s32, s32, s32, s32, s32, s32, s32);
extern void ovl02_801802a8(s32 *, s32 *, s32, s32, s32, s32, s32);
extern void ovl02_801818a0(s32, s32, s32, s32, s32 (*)[2][2], s32 (*)[2], s32 *, s32);

extern u8 ovl02_D_80185560[];
extern s32 ovl02_D_8018574c; /* mb_width */
extern s32 ovl02_D_80185750; /* mb_height */
extern s32 ovl02_D_8018575c; /* chroma_format */
extern s32 ovl02_D_80185768; /* block_count */
extern s32 ovl02_D_8018576c; /* picture_coding_type */
extern s32 ovl02_D_80185770; /* forward_f_code */
extern s32 ovl02_D_80185774; /* backward_f_code */
extern s32 ovl02_D_80185778; /* full_pel_forward_vector */
extern s32 ovl02_D_8018577c; /* full_pel_backward_vector */
extern s32 ovl02_D_80185780; /* Fault_Flag */
extern s32 ovl02_D_8018578c; /* f_code[0][0] */
extern s32 ovl02_D_80185790; /* f_code[0][1] */
extern s32 ovl02_D_80185794; /* f_code[1][0] */
extern s32 ovl02_D_80185798; /* f_code[1][1] */
extern s32 ovl02_D_801857a0; /* picture_structure */
extern s32 ovl02_D_801857ac; /* concealment_motion_vectors */
extern s32 ovl02_D_80185810; /* Two_Streams */
extern LayerData ovl02_D_80185824; /* base */
extern LayerData ovl02_D_8018625c; /* enhan */
extern LayerData *ovl02_D_80186c94; /* ld */

void ovl02_8017df6c(void) {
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

    MBAmax = ovl02_D_8018574c * ovl02_D_80185750;
    if (ovl02_D_801857a0 != 3) {
        MBAmax >>= 1;
    }

    MBA = 0;
    MBAinc = 0;

    if (ovl02_D_80185810 && ovl02_D_8018625c.scalable_mode == 3) {
        snr_MBA = 0;
        snr_MBAinc = 0;
    }

    ovl02_D_80185780 = 0;

    for (;;) {
        ovl02_D_80186c94 = &ovl02_D_80185824;

        if (MBAinc == 0) {
            if (ovl02_D_80185824.scalable_mode == 1 && ovl02_D_80185824.priority_breakpoint == 1) {
                ovl02_D_80186c94 = &ovl02_D_8018625c;
            }

            if (!ovl02_8017bbb0(23) || ovl02_D_80185780) {
resync:
                ovl02_D_80185780 = 0;
                ovl02_D_80186c94 = &ovl02_D_80185824;

                if (MBA >= MBAmax) {
                    return;
                }

                ovl02_8017d214();
                code = ovl02_8017bbb0(32);

                if (code < 0x101 || code > 0x1AF) {
                    return;
                }

                ovl02_8017bd8c();
                slice_vert_pos_ext = ovl02_8017d524();

                if (ovl02_D_80185824.scalable_mode == 1) {
                    ovl02_D_80186c94 = &ovl02_D_8018625c;
                    ovl02_8017d214();
                    code = ovl02_8017bbb0(32);
                    if (code < 0x101 || code > 0x1AF) {
                        return;
                    }
                    ovl02_8017bd8c();
                    slice_vert_pos_ext = ovl02_8017d524();
                    if (ovl02_D_80185824.priority_breakpoint != 1) {
                        ovl02_D_80186c94 = &ovl02_D_80185824;
                    }
                }

                MBAinc = ovl02_8017f870();
                if (ovl02_D_80185780) {
                    goto resync;
                }

                dc_dct_pred[0] = dc_dct_pred[1] = dc_dct_pred[2] = 0;
                PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
                PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;

                MBA = ((slice_vert_pos_ext << 7) + (code & 255) - 1) * ovl02_D_8018574c + MBAinc - 1;
                MBAinc = 1;
            } else {
                if (MBA >= MBAmax) {
                    return;
                }

                if (ovl02_D_80185824.scalable_mode == 1 && ovl02_D_80185824.priority_breakpoint == 1) {
                    ovl02_D_80186c94 = &ovl02_D_8018625c;
                }

                MBAinc = ovl02_8017f870();
                if (ovl02_D_80185780) {
                    goto resync;
                }
            }
        }

        if (MBA >= MBAmax) {
            return;
        }

        if (MBAinc == 1) {
            if (ovl02_D_80185824.scalable_mode == 1) {
                if (ovl02_D_80185824.priority_breakpoint < 3) {
                    ovl02_D_80186c94 = &ovl02_D_8018625c;
                } else {
                    ovl02_D_80186c94 = &ovl02_D_80185824;
                }
            }

            ovl02_8017ebb8(&macroblock_type, &stwtype, &stwclass,
                           &motion_type, &mv_count, &mv_format, &dmv, &mvscale,
                           &dct_type);

            if (ovl02_D_80185780) {
                goto resync;
            }

            if (macroblock_type & 0x10) {
                quantizer_scale_code = ovl02_8017bec8(5);
                if (ovl02_D_80186c94->MPEG2_Flag) {
                    ovl02_D_80186c94->quantizer_scale = ovl02_D_80186c94->q_scale_type ? ovl02_D_80185560[quantizer_scale_code] : (quantizer_scale_code << 1);
                } else {
                    ovl02_D_80186c94->quantizer_scale = quantizer_scale_code;
                }

                if (ovl02_D_80185824.scalable_mode == 1) {
                    ovl02_D_80185824.quantizer_scale = ovl02_D_80186c94->quantizer_scale;
                }
            }

            if ((macroblock_type & 8) || ((macroblock_type & 1) && ovl02_D_801857ac)) {
                if (ovl02_D_80186c94->MPEG2_Flag) {
                    ovl02_80180150(PMV, dmvector, motion_vertical_field_select,
                                   0, mv_count, mv_format, ovl02_D_8018578c, ovl02_D_80185790,
                                   dmv, mvscale);
                } else {
                    ovl02_801802a8(PMV[0][0], dmvector, ovl02_D_80185770, ovl02_D_80185770, 0, 0, ovl02_D_80185778);
                }
            }

            if (ovl02_D_80185780) {
                goto resync;
            }

            if (macroblock_type & 4) {
                if (ovl02_D_80186c94->MPEG2_Flag) {
                    ovl02_80180150(PMV, dmvector, motion_vertical_field_select,
                                   1, mv_count, mv_format, ovl02_D_80185794, ovl02_D_80185798,
                                   0, mvscale);
                } else {
                    ovl02_801802a8(PMV[0][1], dmvector, ovl02_D_80185774, ovl02_D_80185774, 0, 0, ovl02_D_8018577c);
                }
            }

            if (ovl02_D_80185780) {
                goto resync;
            }

            if ((macroblock_type & 1) && ovl02_D_801857ac) {
                ovl02_8017bbe8(1);
            }

            if (ovl02_D_80185824.scalable_mode == 1 && ovl02_D_80185824.priority_breakpoint == 3) {
                ovl02_D_80186c94 = &ovl02_D_8018625c;
            }

            if (macroblock_type & 2) {
                cbp = ovl02_8017f7dc();
                if (ovl02_D_8018575c == 2) {
                    cbp = (cbp << 2) | ovl02_8017bec8(2);
                } else if (ovl02_D_8018575c == 3) {
                    cbp = (cbp << 6) | ovl02_8017bec8(6);
                }
            } else {
                cbp = (macroblock_type & 1) ? (1 << ovl02_D_80185768) - 1 : 0;
            }

            if (ovl02_D_80185780) {
                goto resync;
            }

            for (comp = 0; comp < ovl02_D_80185768; comp++) {
                if (ovl02_D_80185824.scalable_mode == 1) {
                    ovl02_D_80186c94 = &ovl02_D_80185824;
                }

                ovl02_8017ede4(comp);

                if (cbp & (1 << (ovl02_D_80185768 - 1 - comp))) {
                    if (macroblock_type & 1) {
                        if (ovl02_D_80186c94->MPEG2_Flag) {
                            ovl02_8017c788(comp, dc_dct_pred);
                        } else {
                            ovl02_8017bf30(comp, dc_dct_pred);
                        }
                    } else {
                        if (ovl02_D_80186c94->MPEG2_Flag) {
                            ovl02_8017cc94(comp);
                        } else {
                            ovl02_8017c38c(comp);
                        }
                    }
                    if (ovl02_D_80185780) {
                        goto resync;
                    }
                }
            }

            if (!(macroblock_type & 1)) {
                dc_dct_pred[0] = dc_dct_pred[1] = dc_dct_pred[2] = 0;
            }

            if ((macroblock_type & 1) && !ovl02_D_801857ac) {
                PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
                PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;
            }

            if ((ovl02_D_8018576c == 2) && !(macroblock_type & (8 | 1))) {
                PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
                if (ovl02_D_801857a0 == 3) {
                    motion_type = 2;
                } else {
                    motion_type = 1;
                    motion_vertical_field_select[0][0] = (ovl02_D_801857a0 == 2);
                }
            }

            if (stwclass == 4) {
                PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
                PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;
            }
        } else {
            if (ovl02_D_80185824.scalable_mode == 1) {
                ovl02_D_80186c94 = &ovl02_D_80185824;
            }

            for (comp = 0; comp < ovl02_D_80185768; comp++) {
                ovl02_8017ede4(comp);
            }

            dc_dct_pred[0] = dc_dct_pred[1] = dc_dct_pred[2] = 0;

            if (ovl02_D_8018576c == 2) {
                PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
            }

            if (ovl02_D_801857a0 == 3) {
                motion_type = 2;
            } else {
                motion_type = 1;
                motion_vertical_field_select[0][0] = motion_vertical_field_select[0][1] = (ovl02_D_801857a0 == 2);
            }

            cbp = 0;
            stwtype = (ovl02_D_8018576c == 1) ? 8 : 0;
            macroblock_type &= ~1;
        }

        snr_cbp = 0;

        if (ovl02_D_80185810 && ovl02_D_8018625c.scalable_mode == 3) {
            ovl02_D_80186c94 = &ovl02_D_8018625c;

            if (snr_MBAinc == 0) {
                if (!ovl02_8017bbb0(23)) {
                    ovl02_8017d214();
                    code = ovl02_8017bbb0(32);
                    if (code < 0x101 || code > 0x1AF) {
                        return;
                    }
                    ovl02_8017bd8c();
                    slice_vert_pos_ext = ovl02_8017d524();
                    snr_MBAinc = ovl02_8017f870();
                    snr_MBA = ((slice_vert_pos_ext << 7) + (code & 255) - 1) * ovl02_D_8018574c + snr_MBAinc - 1;
                    snr_MBAinc = 1;
                } else {
                    if (snr_MBA >= MBAmax) {
                        return;
                    }
                    snr_MBAinc = ovl02_8017f870();
                }
            }

            if (snr_MBA != MBA) {
                return;
            }

            if (snr_MBAinc == 1) {
                ovl02_8017ebb8(&snr_macroblock_type, &dummy, &dummy,
                               &dummy, &dummy, &dummy, &dummy, &dummy,
                               &snr_dct_type);

                if (snr_macroblock_type & 2) {
                    dct_type = snr_dct_type;
                }

                if (snr_macroblock_type & 0x10) {
                    quantizer_scale_code = ovl02_8017bec8(5);
                    ovl02_D_80186c94->quantizer_scale = ovl02_D_80186c94->q_scale_type ? ovl02_D_80185560[quantizer_scale_code] : (quantizer_scale_code << 1);
                }

                if (snr_macroblock_type & 2) {
                    snr_cbp = ovl02_8017f7dc();
                    if (ovl02_D_8018575c == 2) {
                        snr_cbp = (snr_cbp << 2) | ovl02_8017bec8(2);
                    } else if (ovl02_D_8018575c == 3) {
                        snr_cbp = (snr_cbp << 6) | ovl02_8017bec8(6);
                    }
                } else {
                    snr_cbp = 0;
                }

                for (comp = 0; comp < ovl02_D_80185768; comp++) {
                    ovl02_8017ede4(comp);
                    if (snr_cbp & (1 << (ovl02_D_80185768 - 1 - comp))) {
                        ovl02_8017cc94(comp);
                    }
                }
            } else {
                for (comp = 0; comp < ovl02_D_80185768; comp++) {
                    ovl02_8017ede4(comp);
                }
            }

            ovl02_D_80186c94 = &ovl02_D_80185824;
        }

        bx = 16 * (MBA % ovl02_D_8018574c);
        by = 16 * (MBA / ovl02_D_8018574c);

        if (!(macroblock_type & 1)) {
            ovl02_801818a0(bx, by, macroblock_type, motion_type, PMV,
                           motion_vertical_field_select, dmvector, stwtype);
        }

        if (ovl02_D_80185824.scalable_mode == 1) {
            ovl02_D_80186c94 = &ovl02_D_80185824;
        }

        comp = 0;
        while (comp < ovl02_D_80185768) {
            if (((cbp | snr_cbp) >> (ovl02_D_80185768 - 1 - comp)) & 1) {
                if (ovl02_D_80185810 && ovl02_D_8018625c.scalable_mode == 3 && ((snr_cbp >> (ovl02_D_80185768 - 1 - comp)) & 1)) {
                    ovl02_8017ee88(comp);
                }
                ovl02_8017ff78(ovl02_D_80186c94->block[comp]);
                ovl02_8017eed4(comp, bx, by, dct_type, (macroblock_type & 1) == 0);
            }
            comp++;
        }

        MBA++;
        MBAinc--;

        if (ovl02_D_80185810 && ovl02_D_8018625c.scalable_mode == 3) {
            snr_MBA++;
            snr_MBAinc--;
        }
    }
}
