/* Merged Pure-C TU: ovl02/ovl02_mod_04 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct { u8 *p; } PtrBox;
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
typedef struct {
    u8 pad00[0x438];
    s16 block[12][64];
} LayerData_u2;
typedef struct {
    u8 pad0[0x438];
    s16 block[12][64];
} LayerData_u4;

extern u8 *ovl02_D_8018571c[3];
extern u8 *ovl02_D_80185728[3];
extern s32 ovl02_D_80185754;
extern s32 ovl02_D_80185760;
extern s32 ovl02_D_8018576c;
extern s32 ovl02_D_801857a0;
extern s32 ovl02_D_801857bc;
extern s32 ovl02_D_80185820;
extern u8 ovl02_D_80185560[];
extern s32 ovl02_D_8018574c;
extern s32 ovl02_D_80185750;
extern s32 ovl02_D_8018575c;
extern s32 ovl02_D_80185768;
extern s32 ovl02_D_80185770;
extern s32 ovl02_D_80185774;
extern s32 ovl02_D_80185778;
extern s32 ovl02_D_8018577c;
extern s32 ovl02_D_80185780;
extern s32 ovl02_D_8018578c;
extern s32 ovl02_D_80185790;
extern s32 ovl02_D_80185794;
extern s32 ovl02_D_80185798;
extern s32 ovl02_D_801857ac;
extern s32 ovl02_D_80185810;
extern LayerData ovl02_D_80185824;
extern LayerData ovl02_D_8018625c;
extern u8 ovl02_D_80184b50[3][4];
extern u8 ovl02_D_80184b5c[9];
extern s32 ovl02_D_801857a8;
extern s32 ovl02_D_801857c0;
extern s32 ovl02_D_80185c5c;
extern s32 ovl02_D_80186694;
extern u8 *ovl02_D_80185740;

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
extern s32 ovl02_8017f7dc(void);
extern s32 ovl02_8017f870(void);
extern void ovl02_8017ff78(s16 *);
extern void ovl02_80180150(s32 (*)[2][2], s32 *, s32 (*)[2], s32, s32, s32, s32, s32, s32, s32);
extern void ovl02_801802a8(s32 *, s32 *, s32, s32, s32, s32, s32);
extern void ovl02_801818a0(s32, s32, s32, s32, s32 (*)[2][2], s32 (*)[2], s32 *, s32);
extern s32 ovl02_8017f260(void);
void ovl02_8017df6c(s32 arg0);
void ovl02_8017ebb8(s32 *pmacroblock_type, s32 *pstype, s32 *pstwtype,
                    s32 *pmotion_type, s32 *pmotion_vector_count,
                    s32 *pmv_format, s32 *pdmv, s32 *pmvscale, s32 *pdct_type);
void ovl02_8017ede4(s32 comp);
void ovl02_8017ee88(s32 arg0);
void ovl02_8017eed4(s32 comp, s32 bx, s32 by, s32 dct_type, s32 addflag);

void ovl02_8017ddb0(s32 arg0) {
    extern PtrBox ovl02_D_80185734[3];

    extern void ovl02_8017b5e8(u8 **);
    extern u8 *ovl02_D_80185710[3];

    s32 cc;
    u8 *tmp;

    if (ovl02_D_801857a0 == 3 && ovl02_D_801857bc) {
        ovl02_D_801857bc = 0;
    }

    for (cc = 0; cc < 3; cc++) {
        if (ovl02_D_8018576c == 3) {
            ovl02_D_80185734[cc].p = ovl02_D_80185728[cc];
        } else {
            if (!ovl02_D_801857bc) {
                tmp = ovl02_D_8018571c[cc];
                ovl02_D_8018571c[cc] = ovl02_D_80185710[cc];
                ovl02_D_80185710[cc] = tmp;
            }
            ovl02_D_80185734[cc].p = ovl02_D_80185710[cc];
        }
        if (ovl02_D_801857a0 == 2) {
            PtrBox *b = &ovl02_D_80185734[cc]; u8 *v = b->p; if (cc == 0) v += ovl02_D_80185754; else v += ovl02_D_80185760; b->p = v;
        }
    }

    ovl02_8017df6c(arg0);

    if (arg0 != 0) {
        if ((ovl02_D_801857a0 == 3 || ovl02_D_801857bc) && !ovl02_D_80185820) {
            if (ovl02_D_8018576c == 3) {
                ovl02_8017b5e8(ovl02_D_80185728);
            } else {
                ovl02_8017b5e8(ovl02_D_8018571c);
            }
        }
    }

    if (ovl02_D_801857a0 != 3) {
        ovl02_D_801857bc = !ovl02_D_801857bc;
    }
}

void ovl02_8017df4c(void) {
    extern s32 ovl02_8017b5e8();
    extern s32 ovl02_D_80185710;

    ovl02_8017b5e8(((s32)&ovl02_D_80185710));
}

void ovl02_8017df6c(s32 arg0) {
    extern LayerData *ovl02_D_80186c94;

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

void ovl02_8017ebb8(s32 *pmacroblock_type, s32 *pstype, s32 *pstwtype,
                    s32 *pmotion_type, s32 *pmotion_vector_count,
                    s32 *pmv_format, s32 *pdmv, s32 *pmvscale, s32 *pdct_type) {
    s32 macroblock_type;
    s32 stwtype, stwcode, stwclass;
    s32 motion_type, motion_vector_count, mv_format, dmv, mvscale;
    s32 dct_type;

    macroblock_type = ovl02_8017f260();

    if (ovl02_D_80185780)
        return;

    if (macroblock_type & 0x20) {
        if (ovl02_D_801857c0 != 0) {
            stwcode = ovl02_8017bec8(2);
            stwtype = ovl02_D_80184b50[ovl02_D_801857c0 - 1][stwcode];
        } else {
            stwtype = 4;
        }
    } else {
        stwtype = (macroblock_type & 0x40) ? 8 : 0;
    }

    stwclass = ovl02_D_80184b5c[stwtype];

    if (macroblock_type & (0x08 | 0x04)) {
        if (ovl02_D_801857a0 == 3) {
            motion_type = ovl02_D_801857a8 ? 2 : ovl02_8017bec8(2);
        } else {
            motion_type = ovl02_8017bec8(2);
        }
    } else if ((macroblock_type & 0x01) && ovl02_D_801857ac) {
        motion_type = (ovl02_D_801857a0 == 3) ? 2 : 1;
    }

    if (ovl02_D_801857a0 == 3) {
        motion_vector_count = (motion_type == 1 && stwclass < 2) ? 2 : 1;
        mv_format = (motion_type == 2) ? 1 : 0;
    } else {
        motion_vector_count = (motion_type == 2) ? 2 : 1;
        mv_format = 0;
    }

    dmv = (motion_type == 3);
    mvscale = ((mv_format == 0) && (ovl02_D_801857a0 == 3));

    if ((ovl02_D_801857a0 == 3) && (!ovl02_D_801857a8) && (macroblock_type & (0x01 | 0x02))) {
        dct_type = ovl02_8017bec8(1);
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

void ovl02_8017ede4(s32 comp) {
    extern LayerData_u2 *ovl02_D_80186c94;

    s64 *p = (s64 *)ovl02_D_80186c94->block[comp];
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

void ovl02_8017ee88(s32 arg0) {
    s32 temp_a0;
    s32 var_a2;
    u16 *var_a0;
    u16 *var_a1;
    u16 temp_v0;

    temp_a0 = arg0 << 7;
    var_a1 = temp_a0 + ((s32)&ovl02_D_80185c5c);
    var_a0 = temp_a0 + ((s32)&ovl02_D_80186694);
    var_a2 = 0;
    do {
        temp_v0 = *var_a0;
        var_a0 += 1;
        var_a2 += 1;
        *var_a1 += temp_v0;
        var_a1 += 1;
    } while (var_a2 < 0x40);
}

void ovl02_8017eed4(s32 comp, s32 bx, s32 by, s32 dct_type, s32 addflag) {
    extern u8 *ovl02_D_80185734[3];

    extern LayerData_u4 *ovl02_D_80186c94;

    s32 cc, i, iincr;
    u8 *rfp;
    s16 *bp;
    u8 *clp;

    clp = ovl02_D_80185740 + (addflag ? 0 : 128);

    cc = (comp < 4) ? 0 : (comp & 1) + 1;

    if (cc == 0) {
        if (ovl02_D_801857a0 == 3) {
            if (dct_type) {
                rfp = ovl02_D_80185734[0] + ovl02_D_80185754 * (by + ((comp & 2) >> 1)) + bx + ((comp & 1) << 3);
                iincr = ovl02_D_80185754 << 1;
            } else {
                rfp = ovl02_D_80185734[0] + ovl02_D_80185754 * (by + ((comp & 2) << 2)) + bx + ((comp & 1) << 3);
                iincr = ovl02_D_80185754;
            }
        } else {
            rfp = ovl02_D_80185734[0] + (ovl02_D_80185754 << 1) * (by + ((comp & 2) << 2)) + bx + ((comp & 1) << 3);
            iincr = ovl02_D_80185754 << 1;
        }
    } else {
        if (ovl02_D_8018575c != 3) {
            bx >>= 1;
        }
        if (ovl02_D_8018575c == 1) {
            by >>= 1;
        }
        if (ovl02_D_801857a0 == 3) {
            if (dct_type && (ovl02_D_8018575c != 1)) {
                rfp = ovl02_D_80185734[cc] + ovl02_D_80185760 * (by + ((comp & 2) >> 1)) + bx + (comp & 8);
                iincr = ovl02_D_80185760 << 1;
            } else {
                rfp = ovl02_D_80185734[cc] + ovl02_D_80185760 * (by + ((comp & 2) << 2)) + bx + (comp & 8);
                iincr = ovl02_D_80185760;
            }
        } else {
            rfp = ovl02_D_80185734[cc] + (ovl02_D_80185760 << 1) * (by + ((comp & 2) << 2)) + bx + (comp & 8);
            iincr = ovl02_D_80185760 << 1;
        }
    }

    bp = ovl02_D_80186c94->block[comp];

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
