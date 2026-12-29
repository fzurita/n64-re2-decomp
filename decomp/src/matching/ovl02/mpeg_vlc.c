/* Merged Pure-C TU: ovl02/ovl02_mod_05 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef enum MpegPictureCodingType {
    MPEG_PIC_TYPE_I = 1,
    MPEG_PIC_TYPE_P = 2,
    MPEG_PIC_TYPE_B = 3,
    MPEG_PIC_TYPE_D = 4
} MpegPictureCodingType;

typedef struct { s8 a; s8 b; } Pair;
typedef struct {
    s8 a;
    s8 b;
} Pair2;
typedef struct {
    s8 val;
    s8 len;
} VLCtab;
typedef struct {
    u8 reserved_a[0x420];
    s32 scalable_mode;
    u8 reserved_b[8];
    s32 spatial_scalable_ext;
} MpegLayerState;

extern s32 g_mpeg_picture_coding_type;
extern MpegLayerState *g_mpeg_cur_layer;
extern s32 g_mpeg_fault_flag;
extern s32 k_mpeg_vlc_pmb_tab0;
extern s32 k_mpeg_vlc_pmb_tab1;
extern s32 k_mpeg_vlc_bmb_tab0;
extern s32 k_mpeg_vlc_bmb_tab1;
extern Pair k_mpeg_vlc_spimb_tab[];
extern s32 k_mpeg_vlc_sppmb_tab0;
extern s32 k_mpeg_vlc_sppmb_tab1;
extern Pair k_mpeg_vlc_spbmb_tab0[];
extern Pair k_mpeg_vlc_spbmb_tab1[];
extern Pair k_mpeg_vlc_spbmb_tab2[];
extern Pair k_mpeg_vlc_snrmb_tab[];
extern Pair k_mpeg_vlc_mv_tab0[];
extern Pair k_mpeg_vlc_mv_tab1[];
extern Pair k_mpeg_vlc_mv_tab2[];
extern Pair2 k_mpeg_vlc_cbp_tab0[];
extern Pair2 k_mpeg_vlc_cbp_tab1[];
extern Pair2 k_mpeg_vlc_cbp_tab2[];
extern VLCtab k_mpeg_vlc_mba_tab1[];
extern VLCtab k_mpeg_vlc_mba_tab2[];
extern VLCtab k_mpeg_vlc_dc_lum_tab0[];
extern VLCtab k_mpeg_vlc_dc_lum_tab1[];
extern VLCtab k_mpeg_vlc_dc_chrom_tab0[];
extern VLCtab k_mpeg_vlc_dc_chrom_tab1[];

extern s32 mpeg_get_bits1();
extern s32 mpeg_get_bits();
s32 mpeg_get_i_macroblock_type(void);
s32 mpeg_get_p_macroblock_type(void);
s32 mpeg_get_b_macroblock_type(void);
s32 mpeg_get_d_macroblock_type(void);
s32 mpeg_get_i_spatial_mb_type(void);
s32 mpeg_get_p_spatial_mb_type(void);
s32 mpeg_get_b_spatial_mb_type(void);
s32 mpeg_get_snr_mb_type(void);

s32 mpeg_get_macroblock_type(void) {
    s32 ret;

    if (g_mpeg_cur_layer->scalable_mode == 3) {
        ret = mpeg_get_snr_mb_type();
    } else {
        switch (g_mpeg_picture_coding_type) {
        case MPEG_PIC_TYPE_I:
            if (g_mpeg_cur_layer->spatial_scalable_ext != 0) {
                ret = mpeg_get_i_spatial_mb_type();
            } else {
                ret = mpeg_get_i_macroblock_type();
            }
            break;
        case MPEG_PIC_TYPE_P:
            if (g_mpeg_cur_layer->spatial_scalable_ext != 0) {
                ret = mpeg_get_p_spatial_mb_type();
            } else {
                ret = mpeg_get_p_macroblock_type();
            }
            break;
        case MPEG_PIC_TYPE_B:
            if (g_mpeg_cur_layer->spatial_scalable_ext != 0) {
                ret = mpeg_get_b_spatial_mb_type();
            } else {
                ret = mpeg_get_b_macroblock_type();
            }
            break;
        case MPEG_PIC_TYPE_D:
            ret = mpeg_get_d_macroblock_type();
            break;
        }
    }
    return ret;
}

s32 mpeg_get_i_macroblock_type(void) {
    if (mpeg_get_bits1() != 0) {
        return 1;
    }
    if (mpeg_get_bits1() != 0) {
        return 0x11;
    }
    g_mpeg_fault_flag = 1;
    return 0x11;
}

s32 mpeg_get_p_macroblock_type(void) {
    extern s32 mpeg_show_bits();
    extern s32 mpeg_flush_buffer();

    s32 var_s0;
    s32 var_v0;
    void *temp_s0;

    var_s0 = mpeg_show_bits(6);
    if (var_s0 >= 8) {
        var_s0 = var_s0 >> 3;
        var_v0 = ((s32)&k_mpeg_vlc_pmb_tab0);
        goto decode_pmb_vlc;
    }
    if (var_s0 != 0) {
        var_v0 = ((s32)&k_mpeg_vlc_pmb_tab1);
decode_pmb_vlc:
        temp_s0 = (var_s0 * 2) + var_v0;
        mpeg_flush_buffer((*(s8 *)((s8 *)(temp_s0) + (1))));
        return (*(s8 *)(temp_s0));
    }
    *(s32 *)((s32)&g_mpeg_fault_flag) = 1;
    return 0;
}

s32 mpeg_get_b_macroblock_type(void) {
    extern s32 mpeg_show_bits();
    extern s32 mpeg_flush_buffer();

    s32 var_s0;
    s32 var_v0;
    void *temp_s0;

    var_s0 = mpeg_show_bits(6);
    if (var_s0 >= 8) {
        var_s0 = var_s0 >> 2;
        var_v0 = ((s32)&k_mpeg_vlc_bmb_tab0);
        goto decode_bmb_vlc;
    }
    if (var_s0 != 0) {
        var_v0 = ((s32)&k_mpeg_vlc_bmb_tab1);
decode_bmb_vlc:
        temp_s0 = (var_s0 * 2) + var_v0;
        mpeg_flush_buffer((*(s8 *)((s8 *)(temp_s0) + (1))));
        return (*(s8 *)(temp_s0));
    }
    *(s32 *)((s32)&g_mpeg_fault_flag) = 1;
    return 0;
}

s32 mpeg_get_d_macroblock_type(void) {
    if (mpeg_get_bits1() == 0) {
        *(s32 *)((s32)&g_mpeg_fault_flag) = 1;
    }
    return 1;
}

s32 mpeg_get_i_spatial_mb_type(void) {
    extern s32 mpeg_show_bits();
    extern s32 mpeg_flush_buffer();

    s32 idx;
    s32 ret;
    idx = mpeg_show_bits(4);
    if (idx != 0) {
        mpeg_flush_buffer(k_mpeg_vlc_spimb_tab[idx].b);
        ret = k_mpeg_vlc_spimb_tab[idx].a;
    } else {
        g_mpeg_fault_flag = 1;
        ret = 0;
    }
    return ret;
}

s32 mpeg_get_p_spatial_mb_type(void) {
    extern s32 mpeg_show_bits();
    extern s32 mpeg_flush_buffer();

    s32 var_s0;
    s32 var_v0;
    void *temp_s0;

    var_s0 = mpeg_show_bits(7);
    if (var_s0 < 2) {
        *(s32 *)((s32)&g_mpeg_fault_flag) = 1;
        return 0;
    }
    if (var_s0 < 0x10) {
        var_v0 = ((s32)&k_mpeg_vlc_sppmb_tab1);
    } else {
        var_s0 = var_s0 >> 3;
        var_v0 = ((s32)&k_mpeg_vlc_sppmb_tab0);
    }
    temp_s0 = (var_s0 * 2) + var_v0;
    mpeg_flush_buffer((*(s8 *)((s8 *)(temp_s0) + (1))));
    return (*(s8 *)(temp_s0));
}

s32 mpeg_get_b_spatial_mb_type(void) {
    extern s32 mpeg_show_bits();
    extern s32 mpeg_flush_buffer();

    s32 v;
    Pair *p;

    v = mpeg_show_bits(9);
    if (v >= 0x40) {
        p = &k_mpeg_vlc_spbmb_tab0[v >> 5];
    } else if (v >= 0x10) {
        p = &k_mpeg_vlc_spbmb_tab1[v >> 2];
    } else if (v < 8) {
        g_mpeg_fault_flag = 1;
        return 0;
    } else {
        p = &k_mpeg_vlc_spbmb_tab2[v];
    }
    mpeg_flush_buffer(p->b);
    return p->a;
}

s32 mpeg_get_snr_mb_type(void) {
    extern s32 mpeg_show_bits();
    extern s32 mpeg_flush_buffer();

    s32 v;
    if ((v = mpeg_show_bits(3)) == 0) {
        g_mpeg_fault_flag = 1;
        return 0;
    }
    mpeg_flush_buffer(k_mpeg_vlc_snrmb_tab[v].b);
    return k_mpeg_vlc_snrmb_tab[v].a;
}

s32 mpeg_get_motion_code(void) {
    extern s32 mpeg_show_bits();
    extern s32 mpeg_flush_buffer();

    s32 v;
    s32 tbl;
    Pair *p;

    if (mpeg_get_bits1() != 0) {
        return 0;
    }
    v = mpeg_show_bits(9);
    if (v >= 0x40) {
        v >>= 6;
        tbl = (s32)k_mpeg_vlc_mv_tab0;
    common:
        v <<= 1;
        p = (Pair *)(v + tbl);
        mpeg_flush_buffer(p->b);
        if (mpeg_get_bits1() != 0) {
            goto neg;
        }
        goto pos;
    }
    if (v >= 0x18) {
        v >>= 3;
        tbl = (s32)k_mpeg_vlc_mv_tab1;
        goto common;
    }
    v -= 0xC;
    if (v < 0) {
        g_mpeg_fault_flag = 1;
        return 0;
    }
    tbl = (s32)k_mpeg_vlc_mv_tab2;
    v <<= 1;
    p = (Pair *)(v + tbl);
    mpeg_flush_buffer(p->b);
    if (mpeg_get_bits1() != 0) {
    neg:
        return -p->a;
    }
pos:
    return p->a;
}

s32 mpeg_get_dmvector(void) {
    if (mpeg_get_bits(1) == 0) {
        return 0;
    }
    return mpeg_get_bits(1) ? -1 : 1;
}

s8 mpeg_get_coded_block_pattern(void) {
    extern s32 mpeg_show_bits();
    extern s32 mpeg_flush_buffer();

    s32 v = mpeg_show_bits(9);
    Pair2 *tbl;
    Pair2 *p;

    if (v >= 0x80) {
        v >>= 4;
        tbl = k_mpeg_vlc_cbp_tab0;
    } else if (v >= 8) {
        v >>= 1;
        tbl = k_mpeg_vlc_cbp_tab1;
    } else if (v <= 0) {
        goto err;
    } else {
        tbl = k_mpeg_vlc_cbp_tab2;
    }
    p = (Pair2 *)((u32)(v * 2) + (u32)tbl);
    mpeg_flush_buffer(p->b);
    return p->a;
err:
    g_mpeg_fault_flag = 1;
    return 0;
}

s32 mpeg_get_mb_addr_increment(void) {
    extern s32 mpeg_show_bits(s32);
    extern void mpeg_flush_buffer(s32);

    s32 code;
    s32 val;

    val = 0;
    while ((code = mpeg_show_bits(11)) < 24) {
        if (code != 15) {
            if (code == 8) {
                val += 33;
            } else {
                g_mpeg_fault_flag = 1;
                return 1;
            }
        }
        mpeg_flush_buffer(11);
    }

    if (code >= 1024) {
        mpeg_flush_buffer(1);
        return val + 1;
    }

    if (code >= 128) {
        code >>= 6;
        mpeg_flush_buffer(k_mpeg_vlc_mba_tab1[code].len);
        return val + k_mpeg_vlc_mba_tab1[code].val;
    } else {
        code -= 24;
        mpeg_flush_buffer(k_mpeg_vlc_mba_tab2[code].len);
        return val + k_mpeg_vlc_mba_tab2[code].val;
    }
}

s32 mpeg_get_luma_dc_diff(void) {
    extern s32 mpeg_show_bits();
    extern void mpeg_flush_buffer();

    s32 code, size, dct_diff;

    code = mpeg_show_bits(5);
    if (code < 0x1F) {
        size = k_mpeg_vlc_dc_lum_tab0[code].val;
        mpeg_flush_buffer(k_mpeg_vlc_dc_lum_tab0[code].len);
    } else {
        code = mpeg_show_bits(9) - 0x1F0;
        size = k_mpeg_vlc_dc_lum_tab1[code].val;
        mpeg_flush_buffer(k_mpeg_vlc_dc_lum_tab1[code].len);
    }
    if (size == 0) {
        dct_diff = 0;
    } else {
        dct_diff = mpeg_get_bits(size);
        if (!((dct_diff >> (size - 1)) & 1)) {
            dct_diff += 1;
            dct_diff -= (1 << size);
        }
    }
    return dct_diff;
}

s32 mpeg_get_chroma_dc_diff(void) {
    extern s32 mpeg_show_bits();
    extern void mpeg_flush_buffer();

    s32 code, size, dct_diff;

    code = mpeg_show_bits(5);
    if (code < 0x1F) {
        size = k_mpeg_vlc_dc_chrom_tab0[code].val;
        mpeg_flush_buffer(k_mpeg_vlc_dc_chrom_tab0[code].len);
    } else {
        code = mpeg_show_bits(0xA) - 0x3E0;
        size = k_mpeg_vlc_dc_chrom_tab1[code].val;
        mpeg_flush_buffer(k_mpeg_vlc_dc_chrom_tab1[code].len);
    }
    if (size == 0) {
        dct_diff = 0;
    } else {
        dct_diff = mpeg_get_bits(size);
        if (!((dct_diff >> (size - 1)) & 1)) {
            dct_diff += 1;
            dct_diff -= (1 << size);
        }
    }
    return dct_diff;
}
