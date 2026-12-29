/* Merged Pure-C TU: ovl02/ovl02_mod_04 (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 run;
    u8 level;
    u8 len;
} DCTtab;
typedef struct {
    u8 *Rdbfr;
    u8 pad04[4];
    u8 *Rdptr;
    u32 Bfr;
    s32 Incnt;
    u8 pad14[4];
    u8 *Rdmax;
    s32 intra_quantizer_matrix[64];
    u8 pad11C[0x318];
    s32 quantizer_scale;
    s16 block[12][64];
} LayerData;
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
    u8 pad21C[0x218];
    s32 quantizer_scale;
    s16 block[12][64];
} Mpeg1NonIntraLayer;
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
    u8 pad41C[4];
    s32 scalable_mode;
    s32 q_scale_type;
    s32 alternate_scan;
    s32 intra_vlc_format;
    s32 priority_breakpoint;
    s32 quantizer_scale;
    s16 block[12][64];
} Mpeg2IntraLayer;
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
    u8 pad41C[4];
    s32 scalable_mode;
    s32 q_scale_type;
    s32 alternate_scan;
    s32 intra_vlc_format;
    s32 priority_breakpoint;
    s32 quantizer_scale;
    s16 block[12][64];
} Mpeg2NonIntraLayer;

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

extern void mpeg_fill_buffer(void);
extern s32 mpeg_get_byte(void);
extern void mpeg_next_packet(void);
extern s32 mpeg_get_bits(s32);
extern s32 mpeg_get_luma_dc_diff(void);
extern s32 mpeg_get_chroma_dc_diff(void);

void mpeg_decode_mpeg1_intra_block(s32 comp, s32 dc_dct_pred[]) {
    extern LayerData *g_mpeg_cur_layer;

    s32 val, i, j, sign;
    u32 code;
    DCTtab *tab;
    s16 *bp;
    s32 Incnt;
    u32 Bfr;

    bp = g_mpeg_cur_layer->block[comp];

    if (comp < 4) {
        bp[0] = (dc_dct_pred[0] += mpeg_get_luma_dc_diff()) << 3;
    } else if (comp == 4) {
        bp[0] = (dc_dct_pred[1] += mpeg_get_chroma_dc_diff()) << 3;
    } else {
        bp[0] = (dc_dct_pred[2] += mpeg_get_chroma_dc_diff()) << 3;
    }

    if (g_mpeg_fault_flag) {
        return;
    }

    Incnt = g_mpeg_cur_layer->Incnt;
    Bfr = g_mpeg_cur_layer->Bfr;

    for (i = 1; ; i++) {
        code = Bfr >> 16;

        if (code >= 16384) {
            tab = &k_mpeg_dct_tab_next[code >> 12];
        } else if (code >= 1024) {
            tab = &k_mpeg_dct_tab0[code >> 8];
        } else if (code >= 512) {
            tab = &k_mpeg_dct_tab1[code >> 6];
        } else if (code >= 256) {
            tab = &k_mpeg_dct_tab2[code >> 4];
        } else if (code >= 128) {
            tab = &k_mpeg_dct_tab3[code >> 3];
        } else if (code >= 64) {
            tab = &k_mpeg_dct_tab4[code >> 2];
        } else if (code >= 32) {
            tab = &k_mpeg_dct_tab5[code >> 1];
        } else if (code >= 16) {
            tab = &k_mpeg_dct_tab6[code];
        } else {
            g_mpeg_fault_flag = 1;
            return;
        }

        Bfr <<= tab->len;
        Incnt -= tab->len;
        if (Incnt <= 24) {
            if (g_mpeg_system_stream_flag && (g_mpeg_cur_layer->Rdptr >= g_mpeg_cur_layer->Rdmax - 4)) {
                do {
                    if (g_mpeg_cur_layer->Rdptr >= g_mpeg_cur_layer->Rdmax) {
                        mpeg_next_packet();
                    }
                    Bfr |= mpeg_get_byte() << (24 - Incnt);
                    Incnt += 8;
                } while (Incnt <= 24);
            } else if (g_mpeg_cur_layer->Rdptr < g_mpeg_cur_layer->Rdbfr + 2044) {
                do {
                    Bfr |= *g_mpeg_cur_layer->Rdptr++ << (24 - Incnt);
                    Incnt += 8;
                } while (Incnt <= 24);
            } else {
                do {
                    if (g_mpeg_cur_layer->Rdptr >= g_mpeg_cur_layer->Rdbfr + 2048) {
                        mpeg_fill_buffer();
                    }
                    Bfr |= *g_mpeg_cur_layer->Rdptr++ << (24 - Incnt);
                    Incnt += 8;
                } while (Incnt <= 24);
            }
        }

        if (tab->run == 64) {
            g_mpeg_cur_layer->Incnt = Incnt;
            g_mpeg_cur_layer->Bfr = Bfr;
            return;
        }

        if (tab->run == 65) {
            g_mpeg_cur_layer->Incnt = Incnt;
            g_mpeg_cur_layer->Bfr = Bfr;

            i += mpeg_get_bits(6);

            val = mpeg_get_bits(8);
            if (val == 0) {
                val = mpeg_get_bits(8);
            } else if (val == 128) {
                val = mpeg_get_bits(8) - 256;
            } else if (val > 128) {
                val -= 256;
            }

            if ((sign = (val < 0))) {
                val = -val;
            }

            Incnt = g_mpeg_cur_layer->Incnt;
            Bfr = g_mpeg_cur_layer->Bfr;
        } else {
            i += tab->run;
            val = tab->level;
            sign = Bfr >> 31;
            Bfr <<= 1;
            Incnt -= 1;
        }

        j = k_mpeg_zigzag_scan[i];
        val = (val * g_mpeg_cur_layer->quantizer_scale * g_mpeg_cur_layer->intra_quantizer_matrix[j]) >> 3;
        val = (val - 1) | 1;
        bp[j] = sign ? -val : val;
    }
}

void mpeg_decode_mpeg1_non_intra_block(s32 comp) {
    extern Mpeg1NonIntraLayer *g_mpeg_cur_layer;

    s32 val, i, j, sign;
    u32 code;
    DCTtab *tab;
    s16 *bp;
    s32 Incnt;
    u32 Bfr;
    u8 *Rdptr;

    bp = g_mpeg_cur_layer->block[comp];
    Incnt = g_mpeg_cur_layer->Incnt;
    Bfr = g_mpeg_cur_layer->Bfr;
    Rdptr = g_mpeg_cur_layer->Rdptr;

    for (i = 0; ; i++) {
        code = Bfr >> 16;

        if (code >= 16384) {
            if (i == 0) {
                tab = &k_mpeg_dct_tab_first[code >> 12];
            } else {
                tab = &k_mpeg_dct_tab_next[code >> 12];
            }
        } else if (code >= 1024) {
            tab = &k_mpeg_dct_tab0[code >> 8];
        } else if (code >= 512) {
            tab = &k_mpeg_dct_tab1[code >> 6];
        } else if (code >= 256) {
            tab = &k_mpeg_dct_tab2[code >> 4];
        } else if (code >= 128) {
            tab = &k_mpeg_dct_tab3[code >> 3];
        } else if (code >= 64) {
            tab = &k_mpeg_dct_tab4[code >> 2];
        } else if (code >= 32) {
            tab = &k_mpeg_dct_tab5[code >> 1];
        } else if (code >= 16) {
            tab = &k_mpeg_dct_tab6[code];
        } else {
            g_mpeg_fault_flag = 1;
            return;
        }

        Bfr <<= tab->len;
        Incnt -= tab->len;
        if (Incnt <= 24) {
            if (g_mpeg_system_stream_flag && (Rdptr >= g_mpeg_cur_layer->Rdmax - 4)) {
                g_mpeg_cur_layer->Rdptr = Rdptr;
                do {
                    if (g_mpeg_cur_layer->Rdptr >= g_mpeg_cur_layer->Rdmax) {
                        mpeg_next_packet();
                    }
                    Bfr |= mpeg_get_byte() << (24 - Incnt);
                    Incnt += 8;
                } while (Incnt <= 24);
                Rdptr = g_mpeg_cur_layer->Rdptr;
            } else if (Rdptr < g_mpeg_cur_layer->Rdbfr + 2044) {
                do {
                    Bfr |= *Rdptr++ << (24 - Incnt);
                    Incnt += 8;
                } while (Incnt <= 24);
            } else {
                do {
                    if (Rdptr >= g_mpeg_cur_layer->Rdbfr + 2048) {
                        mpeg_fill_buffer();
                        Rdptr = g_mpeg_cur_layer->Rdptr;
                    }
                    Bfr |= *Rdptr++ << (24 - Incnt);
                    Incnt += 8;
                } while (Incnt <= 24);
            }
        }

        if (tab->run == 64) {
            g_mpeg_cur_layer->Incnt = Incnt;
            g_mpeg_cur_layer->Bfr = Bfr;
            g_mpeg_cur_layer->Rdptr = Rdptr;
            return;
        }

        if (tab->run == 65) {
            g_mpeg_cur_layer->Incnt = Incnt;
            g_mpeg_cur_layer->Bfr = Bfr;
            g_mpeg_cur_layer->Rdptr = Rdptr;

            i += mpeg_get_bits(6);

            val = mpeg_get_bits(8);
            if (val == 0) {
                val = mpeg_get_bits(8);
            } else if (val == 128) {
                val = mpeg_get_bits(8) - 256;
            } else if (val > 128) {
                val -= 256;
            }

            if ((sign = (val < 0))) {
                val = -val;
            }

            Incnt = g_mpeg_cur_layer->Incnt;
            Bfr = g_mpeg_cur_layer->Bfr;
            Rdptr = g_mpeg_cur_layer->Rdptr;
        } else {
            i += tab->run;
            val = tab->level;
            sign = Bfr >> 31;
            Bfr <<= 1;
            Incnt -= 1;
        }

        j = k_mpeg_zigzag_scan[i];
        val = (((val << 1) + 1) * g_mpeg_cur_layer->quantizer_scale * g_mpeg_cur_layer->non_intra_quantizer_matrix[j]) >> 4;
        val = (val - 1) | 1;
        bp[j] = sign ? -val : val;
    }
}

void mpeg_decode_mpeg2_intra_block(s32 comp, s32 dc_dct_pred[]) {
    extern Mpeg2IntraLayer g_mpeg_base_layer;
    extern Mpeg2IntraLayer g_mpeg_enhan_layer;
    extern Mpeg2IntraLayer *g_mpeg_cur_layer;

    s32 val, i, j, sign, ncoeff, run;
    u32 code;
    DCTtab *tab;
    s16 *bp;
    s32 *qmat;
    Mpeg2IntraLayer *ld1;
    s32 Incnt;
    u32 Bfr;

    ld1 = (g_mpeg_cur_layer->scalable_mode == 1) ? &g_mpeg_base_layer : g_mpeg_cur_layer;
    bp = ld1->block[comp];

    if (g_mpeg_base_layer.scalable_mode == 1) {
        if (g_mpeg_base_layer.priority_breakpoint < 64) {
            g_mpeg_cur_layer = &g_mpeg_enhan_layer;
        } else {
            g_mpeg_cur_layer = &g_mpeg_base_layer;
        }
    }

    qmat = (comp < 4 || g_mpeg_chroma_format == 1) ? ld1->intra_quantizer_matrix : ld1->chroma_intra_quantizer_matrix;

    if (comp < 4) {
        val = (dc_dct_pred[0] += mpeg_get_luma_dc_diff());
    } else if ((comp & 1) == 0) {
        val = (dc_dct_pred[1] += mpeg_get_chroma_dc_diff());
    } else {
        val = (dc_dct_pred[2] += mpeg_get_chroma_dc_diff());
    }

    if (g_mpeg_fault_flag) {
        return;
    }

    bp[0] = val << (3 - g_mpeg_intra_dc_precision);

    ncoeff = 0;
    Incnt = g_mpeg_cur_layer->Incnt;
    Bfr = g_mpeg_cur_layer->Bfr;

    for (i = 1; ; i++) {
        code = Bfr >> 16;

        if (code >= 16384 && !g_mpeg_intra_vlc_format) {
            tab = &k_mpeg_dct_tab_next[code >> 12];
        } else if (code >= 1024) {
            if (g_mpeg_intra_vlc_format) {
                tab = &k_mpeg_dct_tab0a[code >> 8];
            } else {
                tab = &k_mpeg_dct_tab0[code >> 8];
            }
        } else if (code >= 512) {
            if (g_mpeg_intra_vlc_format) {
                tab = &k_mpeg_dct_tab1a[(code >> 6) - 8];
            } else {
                tab = &k_mpeg_dct_tab1[code >> 6];
            }
        } else if (code >= 256) {
            tab = &k_mpeg_dct_tab2[code >> 4];
        } else if (code >= 128) {
            tab = &k_mpeg_dct_tab3[code >> 3];
        } else if (code >= 64) {
            tab = &k_mpeg_dct_tab4[code >> 2];
        } else if (code >= 32) {
            tab = &k_mpeg_dct_tab5[code >> 1];
        } else if (code >= 16) {
            tab = &k_mpeg_dct_tab6[code];
        } else {
            g_mpeg_fault_flag = 1;
            return;
        }

        Bfr <<= tab->len;
        Incnt -= tab->len;
        if (Incnt <= 24) {
            if (g_mpeg_cur_layer->Rdptr < g_mpeg_cur_layer->Rdbfr + 2044) {
                do {
                    Bfr |= *g_mpeg_cur_layer->Rdptr++ << (24 - Incnt);
                    Incnt += 8;
                } while (Incnt <= 24);
            } else {
                do {
                    if (g_mpeg_cur_layer->Rdptr >= g_mpeg_cur_layer->Rdbfr + 2048) {
                        mpeg_fill_buffer();
                    }
                    Bfr |= *g_mpeg_cur_layer->Rdptr++ << (24 - Incnt);
                    Incnt += 8;
                } while (Incnt <= 24);
            }
        }

        if (tab->run == 64) {
            g_mpeg_cur_layer->Incnt = Incnt;
            g_mpeg_cur_layer->Bfr = Bfr;
            return;
        }

        if (tab->run == 65) {
            g_mpeg_cur_layer->Incnt = Incnt;
            g_mpeg_cur_layer->Bfr = Bfr;

            i += mpeg_get_bits(6);

            val = mpeg_get_bits(12);
            if ((val & 2047) == 0) {
                g_mpeg_fault_flag = 1;
                return;
            }
            if ((sign = (val >= 2048))) {
                val = 4096 - val;
            }

            Incnt = g_mpeg_cur_layer->Incnt;
            Bfr = g_mpeg_cur_layer->Bfr;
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

        if (g_mpeg_base_layer.scalable_mode == 1 && ncoeff == g_mpeg_base_layer.priority_breakpoint - 63) {
            Mpeg2IntraLayer *tmp = g_mpeg_cur_layer;
            g_mpeg_cur_layer = &g_mpeg_enhan_layer;
            tmp->Incnt = Incnt;
            tmp->Bfr = Bfr;
            Incnt = g_mpeg_enhan_layer.Incnt;
            Bfr = g_mpeg_enhan_layer.Bfr;
        }
    }
}

void mpeg_decode_mpeg2_non_intra_block(s32 comp) {
    extern Mpeg2NonIntraLayer g_mpeg_base_layer;
    extern Mpeg2NonIntraLayer g_mpeg_enhan_layer;
    extern Mpeg2NonIntraLayer *g_mpeg_cur_layer;

    s32 val, i, j, sign, ncoeff, run;
    u32 code;
    DCTtab *tab;
    s16 *bp;
    s32 *qmat;
    Mpeg2NonIntraLayer *ld1;
    s32 Incnt;
    u32 Bfr;

    ld1 = (g_mpeg_cur_layer->scalable_mode == 1) ? &g_mpeg_base_layer : g_mpeg_cur_layer;
    bp = ld1->block[comp];

    if (g_mpeg_base_layer.scalable_mode == 1) {
        if (g_mpeg_base_layer.priority_breakpoint < 64) {
            g_mpeg_cur_layer = &g_mpeg_enhan_layer;
        } else {
            g_mpeg_cur_layer = &g_mpeg_base_layer;
        }
    }

    qmat = (comp < 4 || g_mpeg_chroma_format == 1) ? ld1->non_intra_quantizer_matrix : ld1->chroma_non_intra_quantizer_matrix;

    ncoeff = 0;
    Incnt = g_mpeg_cur_layer->Incnt;
    Bfr = g_mpeg_cur_layer->Bfr;

    for (i = 0; ; i++) {
        code = Bfr >> 16;

        if (code >= 16384) {
            if (i == 0) {
                tab = &k_mpeg_dct_tab_first[code >> 12];
            } else {
                tab = &k_mpeg_dct_tab_next[code >> 12];
            }
        } else if (code >= 1024) {
            tab = &k_mpeg_dct_tab0[code >> 8];
        } else if (code >= 512) {
            tab = &k_mpeg_dct_tab1[code >> 6];
        } else if (code >= 256) {
            tab = &k_mpeg_dct_tab2[code >> 4];
        } else if (code >= 128) {
            tab = &k_mpeg_dct_tab3[code >> 3];
        } else if (code >= 64) {
            tab = &k_mpeg_dct_tab4[code >> 2];
        } else if (code >= 32) {
            tab = &k_mpeg_dct_tab5[code >> 1];
        } else if (code >= 16) {
            tab = &k_mpeg_dct_tab6[code];
        } else {
            g_mpeg_fault_flag = 1;
            return;
        }

        Bfr <<= tab->len;
        Incnt -= tab->len;
        if (Incnt <= 24) {
            if (g_mpeg_cur_layer->Rdptr < g_mpeg_cur_layer->Rdbfr + 2044) {
                do {
                    Bfr |= *g_mpeg_cur_layer->Rdptr++ << (24 - Incnt);
                    Incnt += 8;
                } while (Incnt <= 24);
            } else {
                do {
                    if (g_mpeg_cur_layer->Rdptr >= g_mpeg_cur_layer->Rdbfr + 2048) {
                        mpeg_fill_buffer();
                    }
                    Bfr |= *g_mpeg_cur_layer->Rdptr++ << (24 - Incnt);
                    Incnt += 8;
                } while (Incnt <= 24);
            }
        }

        if (tab->run == 64) {
            g_mpeg_cur_layer->Incnt = Incnt;
            g_mpeg_cur_layer->Bfr = Bfr;
            return;
        }

        if (tab->run == 65) {
            g_mpeg_cur_layer->Incnt = Incnt;
            g_mpeg_cur_layer->Bfr = Bfr;

            i += mpeg_get_bits(6);

            val = mpeg_get_bits(12);
            if ((val & 2047) == 0) {
                g_mpeg_fault_flag = 1;
                return;
            }
            if ((sign = (val >= 2048))) {
                val = 4096 - val;
            }

            Incnt = g_mpeg_cur_layer->Incnt;
            Bfr = g_mpeg_cur_layer->Bfr;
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

        if (g_mpeg_base_layer.scalable_mode == 1 && ncoeff == g_mpeg_base_layer.priority_breakpoint - 63) {
            Mpeg2NonIntraLayer *tmp = g_mpeg_cur_layer;
            g_mpeg_cur_layer = &g_mpeg_enhan_layer;
            tmp->Incnt = Incnt;
            tmp->Bfr = Bfr;
            Incnt = g_mpeg_enhan_layer.Incnt;
            Bfr = g_mpeg_enhan_layer.Bfr;
        }
    }
}
