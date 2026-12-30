/* fmv/getblk.c (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "mpeg2dec.h"

/* MPEG-1/2 DCT Huffman VLC 16-bit lookahead table thresholds */
#define MPEG_VLC_THRESH_NEXT    16384
#define MPEG_VLC_THRESH_TAB0    1024
#define MPEG_VLC_THRESH_TAB1    512
#define MPEG_VLC_THRESH_TAB2    256
#define MPEG_VLC_THRESH_TAB3    128
#define MPEG_VLC_THRESH_TAB4    64
#define MPEG_VLC_THRESH_TAB5    32
#define MPEG_VLC_THRESH_TAB6    16

/* Bitstream buffer refill and read-buffer bounds */
#define MPEG_BFR_REFILL_BITS    24
#define MPEG_RDBFR_SIZE         2048
#define MPEG_RDBFR_FAST_LIMIT   2044

/* DCT run-length special sentinel codes */
#define MPEG_DCT_RUN_EOB        64
#define MPEG_DCT_RUN_ESCAPE     65

/* MPEG-1/2 escape signed level decode parameters */
#define MPEG1_ESC_LEVEL_HALF    128
#define MPEG1_ESC_LEVEL_RANGE   256
#define MPEG2_ESC_LEVEL_BITS    12
#define MPEG2_ESC_LEVEL_MASK    2047
#define MPEG2_ESC_LEVEL_SIGN    2048
#define MPEG2_ESC_LEVEL_RANGE   4096

/* MPEG-2 data partitioning AC coefficient breakpoint thresholds */
#define MPEG2_DP_AC_BP_BASE     64
#define MPEG2_DP_AC_BP_BIAS     63


extern DCTtab k_mpeg_dct_tab_next[];
extern DCTtab k_mpeg_dct_tab0[];
extern DCTtab k_mpeg_dct_tab1[];
extern DCTtab k_mpeg_dct_tab2[];
extern DCTtab k_mpeg_dct_tab3[];
extern DCTtab k_mpeg_dct_tab4[];
extern DCTtab k_mpeg_dct_tab5[];
extern DCTtab k_mpeg_dct_tab6[];
extern u8 k_mpeg_zigzag_scan[];
extern s32 g_mpeg_fault_flag;
extern s32 g_mpeg_system_stream_flag;
extern DCTtab k_mpeg_dct_tab_first[];
extern DCTtab k_mpeg_dct_tab0a[];
extern DCTtab k_mpeg_dct_tab1a[];
extern u8 k_mpeg_alternate_scan[];
extern s32 g_mpeg_chroma_format;
extern s32 g_mpeg_intra_dc_precision;
extern s32 g_mpeg_intra_vlc_format;
extern struct layer_data g_mpeg_base_layer;
extern struct layer_data g_mpeg_enhan_layer;
extern RE2_PTR_CELL(struct layer_data) g_mpeg_cur_layer;

extern void Fill_Buffer(void);
extern s32 Get_Byte(void);
extern void Next_Packet(void);
extern s32 Get_Bits(s32);
extern s32 Get_Luma_DC_dct_diff(void);
extern s32 Get_Chroma_DC_dct_diff(void);

void Decode_MPEG1_Intra_Block(s32 comp, s32 dc_dct_pred[]) {
    s32 val, i, j, sign;
    u32 code;
    DCTtab *tab;
    s16 *bp;
    s32 Incnt;
    u32 Bfr;

    bp = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->block[comp];

    if (comp < 4) {
        bp[0] = (dc_dct_pred[0] += Get_Luma_DC_dct_diff()) << 3;
    } else if (comp == 4) {
        bp[0] = (dc_dct_pred[1] += Get_Chroma_DC_dct_diff()) << 3;
    } else {
        bp[0] = (dc_dct_pred[2] += Get_Chroma_DC_dct_diff()) << 3;
    }

    if (g_mpeg_fault_flag) {
        return;
    }

    Incnt = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Incnt;
    Bfr = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr;

    for (i = 1; ; i++) {
        code = Bfr >> 16;

        if (code >= MPEG_VLC_THRESH_NEXT) {
            tab = &k_mpeg_dct_tab_next[code >> 12];
        } else if (code >= MPEG_VLC_THRESH_TAB0) {
            tab = &k_mpeg_dct_tab0[code >> 8];
        } else if (code >= MPEG_VLC_THRESH_TAB1) {
            tab = &k_mpeg_dct_tab1[code >> 6];
        } else if (code >= MPEG_VLC_THRESH_TAB2) {
            tab = &k_mpeg_dct_tab2[code >> 4];
        } else if (code >= MPEG_VLC_THRESH_TAB3) {
            tab = &k_mpeg_dct_tab3[code >> 3];
        } else if (code >= MPEG_VLC_THRESH_TAB4) {
            tab = &k_mpeg_dct_tab4[code >> 2];
        } else if (code >= MPEG_VLC_THRESH_TAB5) {
            tab = &k_mpeg_dct_tab5[code >> 1];
        } else if (code >= MPEG_VLC_THRESH_TAB6) {
            tab = &k_mpeg_dct_tab6[code];
        } else {
            g_mpeg_fault_flag = 1;
            return;
        }

        Bfr <<= tab->len;
        Incnt -= tab->len;
        if (Incnt <= MPEG_BFR_REFILL_BITS) {
            if (g_mpeg_system_stream_flag && (RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) >= RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdmax, u8) - 4)) {
                do {
                    if (RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) >= RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdmax, u8)) {
                        Next_Packet();
                    }
                    Bfr |= Get_Byte() << (MPEG_BFR_REFILL_BITS - Incnt);
                    Incnt += 8;
                } while (Incnt <= MPEG_BFR_REFILL_BITS);
            } else if (RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) < RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8) + MPEG_RDBFR_FAST_LIMIT) {
                do {
                    Bfr |= *RE2_PTR_POSTINC(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) << (MPEG_BFR_REFILL_BITS - Incnt);
                    Incnt += 8;
                } while (Incnt <= MPEG_BFR_REFILL_BITS);
            } else {
                do {
                    if (RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) >= RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8) + MPEG_RDBFR_SIZE) {
                        Fill_Buffer();
                    }
                    Bfr |= *RE2_PTR_POSTINC(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) << (MPEG_BFR_REFILL_BITS - Incnt);
                    Incnt += 8;
                } while (Incnt <= MPEG_BFR_REFILL_BITS);
            }
        }

        if (tab->run == MPEG_DCT_RUN_EOB) {
            RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Incnt = Incnt;
            RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr = Bfr;
            return;
        }

        if (tab->run == MPEG_DCT_RUN_ESCAPE) {
            RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Incnt = Incnt;
            RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr = Bfr;

            i += Get_Bits(6);

            val = Get_Bits(8);
            if (val == 0) {
                val = Get_Bits(8);
            } else if (val == MPEG1_ESC_LEVEL_HALF) {
                val = Get_Bits(8) - MPEG1_ESC_LEVEL_RANGE;
            } else if (val > MPEG1_ESC_LEVEL_HALF) {
                val -= MPEG1_ESC_LEVEL_RANGE;
            }

            if ((sign = (val < 0))) {
                val = -val;
            }

            Incnt = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Incnt;
            Bfr = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr;
        } else {
            i += tab->run;
            val = tab->level;
            sign = Bfr >> 31;
            Bfr <<= 1;
            Incnt -= 1;
        }

        j = k_mpeg_zigzag_scan[i];
        val = (val * RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->quantizer_scale * RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->intra_quantizer_matrix[j]) >> 3;
        val = (val - 1) | 1;
        bp[j] = sign ? -val : val;
    }
}

void Decode_MPEG1_Non_Intra_Block(s32 comp) {
    s32 val, i, j, sign;
    u32 code;
    DCTtab *tab;
    s16 *bp;
    s32 Incnt;
    u32 Bfr;
    u8 *Rdptr;

    bp = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->block[comp];
    Incnt = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Incnt;
    Bfr = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr;
    Rdptr = RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8);

    for (i = 0; ; i++) {
        code = Bfr >> 16;

        if (code >= MPEG_VLC_THRESH_NEXT) {
            if (i == 0) {
                tab = &k_mpeg_dct_tab_first[code >> 12];
            } else {
                tab = &k_mpeg_dct_tab_next[code >> 12];
            }
        } else if (code >= MPEG_VLC_THRESH_TAB0) {
            tab = &k_mpeg_dct_tab0[code >> 8];
        } else if (code >= MPEG_VLC_THRESH_TAB1) {
            tab = &k_mpeg_dct_tab1[code >> 6];
        } else if (code >= MPEG_VLC_THRESH_TAB2) {
            tab = &k_mpeg_dct_tab2[code >> 4];
        } else if (code >= MPEG_VLC_THRESH_TAB3) {
            tab = &k_mpeg_dct_tab3[code >> 3];
        } else if (code >= MPEG_VLC_THRESH_TAB4) {
            tab = &k_mpeg_dct_tab4[code >> 2];
        } else if (code >= MPEG_VLC_THRESH_TAB5) {
            tab = &k_mpeg_dct_tab5[code >> 1];
        } else if (code >= MPEG_VLC_THRESH_TAB6) {
            tab = &k_mpeg_dct_tab6[code];
        } else {
            g_mpeg_fault_flag = 1;
            return;
        }

        Bfr <<= tab->len;
        Incnt -= tab->len;
        if (Incnt <= MPEG_BFR_REFILL_BITS) {
            if (g_mpeg_system_stream_flag && (Rdptr >= RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdmax, u8) - 4)) {
                RE2_PTR_SET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8, Rdptr);
                do {
                    if (RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) >= RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdmax, u8)) {
                        Next_Packet();
                    }
                    Bfr |= Get_Byte() << (MPEG_BFR_REFILL_BITS - Incnt);
                    Incnt += 8;
                } while (Incnt <= MPEG_BFR_REFILL_BITS);
                Rdptr = RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8);
            } else if (Rdptr < RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8) + MPEG_RDBFR_FAST_LIMIT) {
                do {
                    Bfr |= *Rdptr++ << (MPEG_BFR_REFILL_BITS - Incnt);
                    Incnt += 8;
                } while (Incnt <= MPEG_BFR_REFILL_BITS);
            } else {
                do {
                    if (Rdptr >= RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8) + MPEG_RDBFR_SIZE) {
                        Fill_Buffer();
                        Rdptr = RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8);
                    }
                    Bfr |= *Rdptr++ << (MPEG_BFR_REFILL_BITS - Incnt);
                    Incnt += 8;
                } while (Incnt <= MPEG_BFR_REFILL_BITS);
            }
        }

        if (tab->run == MPEG_DCT_RUN_EOB) {
            RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Incnt = Incnt;
            RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr = Bfr;
            RE2_PTR_SET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8, Rdptr);
            return;
        }

        if (tab->run == MPEG_DCT_RUN_ESCAPE) {
            RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Incnt = Incnt;
            RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr = Bfr;
            RE2_PTR_SET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8, Rdptr);

            i += Get_Bits(6);

            val = Get_Bits(8);
            if (val == 0) {
                val = Get_Bits(8);
            } else if (val == MPEG1_ESC_LEVEL_HALF) {
                val = Get_Bits(8) - MPEG1_ESC_LEVEL_RANGE;
            } else if (val > MPEG1_ESC_LEVEL_HALF) {
                val -= MPEG1_ESC_LEVEL_RANGE;
            }

            if ((sign = (val < 0))) {
                val = -val;
            }

            Incnt = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Incnt;
            Bfr = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr;
            Rdptr = RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8);
        } else {
            i += tab->run;
            val = tab->level;
            sign = Bfr >> 31;
            Bfr <<= 1;
            Incnt -= 1;
        }

        j = k_mpeg_zigzag_scan[i];
        val = (((val << 1) + 1) * RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->quantizer_scale * RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->non_intra_quantizer_matrix[j]) >> 4;
        val = (val - 1) | 1;
        bp[j] = sign ? -val : val;
    }
}

void Decode_MPEG2_Intra_Block(s32 comp, s32 dc_dct_pred[]) {
    s32 val, i, j, sign, ncoeff, run;
    u32 code;
    DCTtab *tab;
    s16 *bp;
    s32 *qmat;
    struct layer_data *ld1;
    s32 Incnt;
    u32 Bfr;

    ld1 = (RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->scalable_mode == 1) ? &g_mpeg_base_layer : RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data);
    bp = ld1->block[comp];

    if (g_mpeg_base_layer.scalable_mode == 1) {
        if (g_mpeg_base_layer.priority_breakpoint < MPEG2_DP_AC_BP_BASE) {
            RE2_PTR_SET(g_mpeg_cur_layer, struct layer_data, &g_mpeg_enhan_layer);
        } else {
            RE2_PTR_SET(g_mpeg_cur_layer, struct layer_data, &g_mpeg_base_layer);
        }
    }

    qmat = (comp < 4 || g_mpeg_chroma_format == 1) ? ld1->intra_quantizer_matrix : ld1->chroma_intra_quantizer_matrix;

    if (comp < 4) {
        val = (dc_dct_pred[0] += Get_Luma_DC_dct_diff());
    } else if ((comp & 1) == 0) {
        val = (dc_dct_pred[1] += Get_Chroma_DC_dct_diff());
    } else {
        val = (dc_dct_pred[2] += Get_Chroma_DC_dct_diff());
    }

    if (g_mpeg_fault_flag) {
        return;
    }

    bp[0] = val << (3 - g_mpeg_intra_dc_precision);

    ncoeff = 0;
    Incnt = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Incnt;
    Bfr = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr;

    for (i = 1; ; i++) {
        code = Bfr >> 16;

        if (code >= MPEG_VLC_THRESH_NEXT && !g_mpeg_intra_vlc_format) {
            tab = &k_mpeg_dct_tab_next[code >> 12];
        } else if (code >= MPEG_VLC_THRESH_TAB0) {
            if (g_mpeg_intra_vlc_format) {
                tab = &k_mpeg_dct_tab0a[code >> 8];
            } else {
                tab = &k_mpeg_dct_tab0[code >> 8];
            }
        } else if (code >= MPEG_VLC_THRESH_TAB1) {
            if (g_mpeg_intra_vlc_format) {
                tab = &k_mpeg_dct_tab1a[(code >> 6) - 8];
            } else {
                tab = &k_mpeg_dct_tab1[code >> 6];
            }
        } else if (code >= MPEG_VLC_THRESH_TAB2) {
            tab = &k_mpeg_dct_tab2[code >> 4];
        } else if (code >= MPEG_VLC_THRESH_TAB3) {
            tab = &k_mpeg_dct_tab3[code >> 3];
        } else if (code >= MPEG_VLC_THRESH_TAB4) {
            tab = &k_mpeg_dct_tab4[code >> 2];
        } else if (code >= MPEG_VLC_THRESH_TAB5) {
            tab = &k_mpeg_dct_tab5[code >> 1];
        } else if (code >= MPEG_VLC_THRESH_TAB6) {
            tab = &k_mpeg_dct_tab6[code];
        } else {
            g_mpeg_fault_flag = 1;
            return;
        }

        Bfr <<= tab->len;
        Incnt -= tab->len;
        if (Incnt <= MPEG_BFR_REFILL_BITS) {
            if (RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) < RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8) + MPEG_RDBFR_FAST_LIMIT) {
                do {
                    Bfr |= *RE2_PTR_POSTINC(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) << (MPEG_BFR_REFILL_BITS - Incnt);
                    Incnt += 8;
                } while (Incnt <= MPEG_BFR_REFILL_BITS);
            } else {
                do {
                    if (RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) >= RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8) + MPEG_RDBFR_SIZE) {
                        Fill_Buffer();
                    }
                    Bfr |= *RE2_PTR_POSTINC(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) << (MPEG_BFR_REFILL_BITS - Incnt);
                    Incnt += 8;
                } while (Incnt <= MPEG_BFR_REFILL_BITS);
            }
        }

        if (tab->run == MPEG_DCT_RUN_EOB) {
            RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Incnt = Incnt;
            RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr = Bfr;
            return;
        }

        if (tab->run == MPEG_DCT_RUN_ESCAPE) {
            RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Incnt = Incnt;
            RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr = Bfr;

            i += Get_Bits(6);

            val = Get_Bits(MPEG2_ESC_LEVEL_BITS);
            if ((val & MPEG2_ESC_LEVEL_MASK) == 0) {
                g_mpeg_fault_flag = 1;
                return;
            }
            if ((sign = (val >= MPEG2_ESC_LEVEL_SIGN))) {
                val = MPEG2_ESC_LEVEL_RANGE - val;
            }

            Incnt = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Incnt;
            Bfr = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr;
        } else {
            i += tab->run;
            val = tab->level;
            sign = Bfr >> 31;
            Bfr <<= 1;
            Incnt -= 1;
        }

        j = (ld1->alternate_scan ? k_mpeg_alternate_scan : k_mpeg_zigzag_scan)[i];
        val = (val * ld1->quantizer_scale * qmat[j]) >> 4;
        bp[j] = sign ? -val : val;
        ncoeff++;

        if (g_mpeg_base_layer.scalable_mode == 1 && ncoeff == g_mpeg_base_layer.priority_breakpoint - MPEG2_DP_AC_BP_BIAS) {
            struct layer_data *tmp = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data);
            RE2_PTR_SET(g_mpeg_cur_layer, struct layer_data, &g_mpeg_enhan_layer);
            tmp->Incnt = Incnt;
            tmp->Bfr = Bfr;
            Incnt = g_mpeg_enhan_layer.Incnt;
            Bfr = g_mpeg_enhan_layer.Bfr;
        }
    }
}

void Decode_MPEG2_Non_Intra_Block(s32 comp) {
    s32 val, i, j, sign, ncoeff, run;
    u32 code;
    DCTtab *tab;
    s16 *bp;
    s32 *qmat;
    struct layer_data *ld1;
    s32 Incnt;
    u32 Bfr;

    ld1 = (RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->scalable_mode == 1) ? &g_mpeg_base_layer : RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data);
    bp = ld1->block[comp];

    if (g_mpeg_base_layer.scalable_mode == 1) {
        if (g_mpeg_base_layer.priority_breakpoint < MPEG2_DP_AC_BP_BASE) {
            RE2_PTR_SET(g_mpeg_cur_layer, struct layer_data, &g_mpeg_enhan_layer);
        } else {
            RE2_PTR_SET(g_mpeg_cur_layer, struct layer_data, &g_mpeg_base_layer);
        }
    }

    qmat = (comp < 4 || g_mpeg_chroma_format == 1) ? ld1->non_intra_quantizer_matrix : ld1->chroma_non_intra_quantizer_matrix;

    ncoeff = 0;
    Incnt = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Incnt;
    Bfr = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr;

    for (i = 0; ; i++) {
        code = Bfr >> 16;

        if (code >= MPEG_VLC_THRESH_NEXT) {
            if (i == 0) {
                tab = &k_mpeg_dct_tab_first[code >> 12];
            } else {
                tab = &k_mpeg_dct_tab_next[code >> 12];
            }
        } else if (code >= MPEG_VLC_THRESH_TAB0) {
            tab = &k_mpeg_dct_tab0[code >> 8];
        } else if (code >= MPEG_VLC_THRESH_TAB1) {
            tab = &k_mpeg_dct_tab1[code >> 6];
        } else if (code >= MPEG_VLC_THRESH_TAB2) {
            tab = &k_mpeg_dct_tab2[code >> 4];
        } else if (code >= MPEG_VLC_THRESH_TAB3) {
            tab = &k_mpeg_dct_tab3[code >> 3];
        } else if (code >= MPEG_VLC_THRESH_TAB4) {
            tab = &k_mpeg_dct_tab4[code >> 2];
        } else if (code >= MPEG_VLC_THRESH_TAB5) {
            tab = &k_mpeg_dct_tab5[code >> 1];
        } else if (code >= MPEG_VLC_THRESH_TAB6) {
            tab = &k_mpeg_dct_tab6[code];
        } else {
            g_mpeg_fault_flag = 1;
            return;
        }

        Bfr <<= tab->len;
        Incnt -= tab->len;
        if (Incnt <= MPEG_BFR_REFILL_BITS) {
            if (RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) < RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8) + MPEG_RDBFR_FAST_LIMIT) {
                do {
                    Bfr |= *RE2_PTR_POSTINC(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) << (MPEG_BFR_REFILL_BITS - Incnt);
                    Incnt += 8;
                } while (Incnt <= MPEG_BFR_REFILL_BITS);
            } else {
                do {
                    if (RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) >= RE2_PTR_GET(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdbfr, u8) + MPEG_RDBFR_SIZE) {
                        Fill_Buffer();
                    }
                    Bfr |= *RE2_PTR_POSTINC(RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Rdptr, u8) << (MPEG_BFR_REFILL_BITS - Incnt);
                    Incnt += 8;
                } while (Incnt <= MPEG_BFR_REFILL_BITS);
            }
        }

        if (tab->run == MPEG_DCT_RUN_EOB) {
            RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Incnt = Incnt;
            RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr = Bfr;
            return;
        }

        if (tab->run == MPEG_DCT_RUN_ESCAPE) {
            RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Incnt = Incnt;
            RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr = Bfr;

            i += Get_Bits(6);

            val = Get_Bits(MPEG2_ESC_LEVEL_BITS);
            if ((val & MPEG2_ESC_LEVEL_MASK) == 0) {
                g_mpeg_fault_flag = 1;
                return;
            }
            if ((sign = (val >= MPEG2_ESC_LEVEL_SIGN))) {
                val = MPEG2_ESC_LEVEL_RANGE - val;
            }

            Incnt = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Incnt;
            Bfr = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data)->Bfr;
        } else {
            i += tab->run;
            val = tab->level;
            sign = Bfr >> 31;
            Bfr <<= 1;
            Incnt -= 1;
        }

        j = (ld1->alternate_scan ? k_mpeg_alternate_scan : k_mpeg_zigzag_scan)[i];
        val = (((val << 1) + 1) * ld1->quantizer_scale * qmat[j]) >> 5;
        bp[j] = sign ? -val : val;
        ncoeff++;

        if (g_mpeg_base_layer.scalable_mode == 1 && ncoeff == g_mpeg_base_layer.priority_breakpoint - MPEG2_DP_AC_BP_BIAS) {
            struct layer_data *tmp = RE2_PTR_GET(g_mpeg_cur_layer, struct layer_data);
            RE2_PTR_SET(g_mpeg_cur_layer, struct layer_data, &g_mpeg_enhan_layer);
            tmp->Incnt = Incnt;
            tmp->Bfr = Bfr;
            Incnt = g_mpeg_enhan_layer.Incnt;
            Bfr = g_mpeg_enhan_layer.Bfr;
        }
    }
}
