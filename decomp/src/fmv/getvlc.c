/* fmv/getvlc.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

#define MPEG_SCALABLE_SNR            3
#define MPEG_MB_INTRA                1
#define MPEG_MB_INTRA_QUANT          0x11
#define MPEG_VLC_SPPMB_TAB0_THRESH   0x10
#define MPEG_VLC_SPBMB_TAB0_THRESH   0x40
#define MPEG_VLC_SPBMB_TAB1_THRESH   0x10
#define MPEG_VLC_MV_TAB0_THRESH      0x40
#define MPEG_VLC_MV_TAB1_THRESH      0x18
#define MPEG_VLC_MV_TAB2_BASE        0xC
#define MPEG_VLC_CBP_TAB0_THRESH     0x80
#define MPEG_VLC_MBA_PEEK_BITS       11
#define MPEG_VLC_MBA_MIN_CODE        24
#define MPEG_VLC_MBA_STUFFING        15
#define MPEG_VLC_MBA_ESCAPE          8
#define MPEG_VLC_MBA_ESCAPE_INC      33
#define MPEG_VLC_MBA_ONE_THRESH      1024
#define MPEG_VLC_MBA_TAB1_THRESH     128
#define MPEG_VLC_DC_LUM_EXT_BASE     0x1F0
#define MPEG_VLC_DC_CHROM_EXT_BITS   10
#define MPEG_VLC_DC_CHROM_EXT_BASE   0x3E0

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
extern F5_PTR_CELL(MpegLayerState) g_mpeg_cur_layer;
extern s32 g_mpeg_fault_flag;
extern VLCtab k_mpeg_vlc_pmb_tab0[];
extern VLCtab k_mpeg_vlc_pmb_tab1[];
extern VLCtab k_mpeg_vlc_bmb_tab0[];
extern VLCtab k_mpeg_vlc_bmb_tab1[];
extern Pair k_mpeg_vlc_spimb_tab[];
extern VLCtab k_mpeg_vlc_sppmb_tab0[];
extern VLCtab k_mpeg_vlc_sppmb_tab1[];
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

extern s32 Get_Bits1(void);
extern s32 Get_Bits(s32);
extern s32 Show_Bits(s32);
extern void Flush_Buffer(s32);
s32 Get_I_macroblock_type(void);
s32 Get_P_macroblock_type(void);
s32 Get_B_macroblock_type(void);
s32 Get_D_macroblock_type(void);
s32 Get_I_Spatial_macroblock_type(void);
s32 Get_P_Spatial_macroblock_type(void);
s32 Get_B_Spatial_macroblock_type(void);
s32 Get_SNR_macroblock_type(void);

s32 Get_macroblock_type(void) {
    s32 ret;

    if (F5_PTR_GET(g_mpeg_cur_layer, MpegLayerState)->scalable_mode == MPEG_SCALABLE_SNR) {
        ret = Get_SNR_macroblock_type();
    } else {
        switch (g_mpeg_picture_coding_type) {
        case MPEG_PIC_TYPE_I:
            if (F5_PTR_GET(g_mpeg_cur_layer, MpegLayerState)->spatial_scalable_ext != 0) {
                ret = Get_I_Spatial_macroblock_type();
            } else {
                ret = Get_I_macroblock_type();
            }
            break;
        case MPEG_PIC_TYPE_P:
            if (F5_PTR_GET(g_mpeg_cur_layer, MpegLayerState)->spatial_scalable_ext != 0) {
                ret = Get_P_Spatial_macroblock_type();
            } else {
                ret = Get_P_macroblock_type();
            }
            break;
        case MPEG_PIC_TYPE_B:
            if (F5_PTR_GET(g_mpeg_cur_layer, MpegLayerState)->spatial_scalable_ext != 0) {
                ret = Get_B_Spatial_macroblock_type();
            } else {
                ret = Get_B_macroblock_type();
            }
            break;
        case MPEG_PIC_TYPE_D:
            ret = Get_D_macroblock_type();
            break;
        }
    }
    return ret;
}

s32 Get_I_macroblock_type(void) {
    if (Get_Bits1() != 0) {
        return MPEG_MB_INTRA;
    }
    if (Get_Bits1() != 0) {
        return MPEG_MB_INTRA_QUANT;
    }
    g_mpeg_fault_flag = 1;
    return MPEG_MB_INTRA_QUANT;
}

s32 Get_P_macroblock_type(void) {
    s32 code;
    s32 tbl;
    VLCtab *entry;

    code = Show_Bits(6);
    if (code >= 8) {
        code = code >> 3;
        tbl = (s32)F5_PTR_ADDR(k_mpeg_vlc_pmb_tab0);
        goto decode_pmb_vlc;
    }
    if (code != 0) {
        tbl = (s32)F5_PTR_ADDR(k_mpeg_vlc_pmb_tab1);
decode_pmb_vlc:
        entry = F5_PTR(VLCtab, (code * 2) + tbl);
        Flush_Buffer(entry->len);
        return entry->val;
    }
    g_mpeg_fault_flag = 1;
    return 0;
}

s32 Get_B_macroblock_type(void) {
    s32 code;
    s32 tbl;
    VLCtab *entry;

    code = Show_Bits(6);
    if (code >= 8) {
        code = code >> 2;
        tbl = (s32)F5_PTR_ADDR(k_mpeg_vlc_bmb_tab0);
        goto decode_bmb_vlc;
    }
    if (code != 0) {
        tbl = (s32)F5_PTR_ADDR(k_mpeg_vlc_bmb_tab1);
decode_bmb_vlc:
        entry = F5_PTR(VLCtab, (code * 2) + tbl);
        Flush_Buffer(entry->len);
        return entry->val;
    }
    g_mpeg_fault_flag = 1;
    return 0;
}

s32 Get_D_macroblock_type(void) {
    if (Get_Bits1() == 0) {
        *(s32 *)&g_mpeg_fault_flag = 1;
    }
    return 1;
}

s32 Get_I_Spatial_macroblock_type(void) {
    s32 idx;
    s32 ret;
    idx = Show_Bits(4);
    if (idx != 0) {
        Flush_Buffer(k_mpeg_vlc_spimb_tab[idx].b);
        ret = k_mpeg_vlc_spimb_tab[idx].a;
    } else {
        g_mpeg_fault_flag = 1;
        ret = 0;
    }
    return ret;
}

s32 Get_P_Spatial_macroblock_type(void) {
    s32 code;
    s32 tbl;
    VLCtab *entry;

    code = Show_Bits(7);
    if (code < 2) {
        g_mpeg_fault_flag = 1;
        return 0;
    }
    if (code < MPEG_VLC_SPPMB_TAB0_THRESH) {
        tbl = (s32)F5_PTR_ADDR(k_mpeg_vlc_sppmb_tab1);
    } else {
        code = code >> 3;
        tbl = (s32)F5_PTR_ADDR(k_mpeg_vlc_sppmb_tab0);
    }
    entry = F5_PTR(VLCtab, (code * 2) + tbl);
    Flush_Buffer(entry->len);
    return entry->val;
}

s32 Get_B_Spatial_macroblock_type(void) {
    s32 v;
    Pair *p;

    v = Show_Bits(9);
    if (v >= MPEG_VLC_SPBMB_TAB0_THRESH) {
        p = &k_mpeg_vlc_spbmb_tab0[v >> 5];
    } else if (v >= MPEG_VLC_SPBMB_TAB1_THRESH) {
        p = &k_mpeg_vlc_spbmb_tab1[v >> 2];
    } else if (v < 8) {
        g_mpeg_fault_flag = 1;
        return 0;
    } else {
        p = &k_mpeg_vlc_spbmb_tab2[v];
    }
    Flush_Buffer(p->b);
    return p->a;
}

s32 Get_SNR_macroblock_type(void) {
    s32 v;
    if ((v = Show_Bits(3)) == 0) {
        g_mpeg_fault_flag = 1;
        return 0;
    }
    Flush_Buffer(k_mpeg_vlc_snrmb_tab[v].b);
    return k_mpeg_vlc_snrmb_tab[v].a;
}

s32 Get_motion_code(void) {
    s32 v;
    s32 tbl;
    Pair *p;

    if (Get_Bits1() != 0) {
        return 0;
    }
    v = Show_Bits(9);
    if (v >= MPEG_VLC_MV_TAB0_THRESH) {
        v >>= 6;
        tbl = (s32)F5_PTR_ADDR(k_mpeg_vlc_mv_tab0);
    common:
        v <<= 1;
        p = F5_PTR(Pair, v + tbl);
        Flush_Buffer(p->b);
        if (Get_Bits1() != 0) {
            goto neg;
        }
        goto pos;
    }
    if (v >= MPEG_VLC_MV_TAB1_THRESH) {
        v >>= 3;
        tbl = (s32)F5_PTR_ADDR(k_mpeg_vlc_mv_tab1);
        goto common;
    }
    v -= MPEG_VLC_MV_TAB2_BASE;
    if (v < 0) {
        g_mpeg_fault_flag = 1;
        return 0;
    }
    tbl = (s32)F5_PTR_ADDR(k_mpeg_vlc_mv_tab2);
    v <<= 1;
    p = F5_PTR(Pair, v + tbl);
    Flush_Buffer(p->b);
    if (Get_Bits1() != 0) {
    neg:
        return -p->a;
    }
pos:
    return p->a;
}

s32 Get_dmvector(void) {
    if (Get_Bits(1) == 0) {
        return 0;
    }
    return Get_Bits(1) ? -1 : 1;
}

s8 Get_coded_block_pattern(void) {
    s32 v = Show_Bits(9);
    Pair2 *tbl;
    Pair2 *p;

    if (v >= MPEG_VLC_CBP_TAB0_THRESH) {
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
    p = F5_PTR(Pair2, (u32)(v * 2) + F5_PTR_ADDR(tbl));
    Flush_Buffer(p->b);
    return p->a;
err:
    g_mpeg_fault_flag = 1;
    return 0;
}

s32 Get_macroblock_address_increment(void) {
    s32 code;
    s32 val;

    val = 0;
    while ((code = Show_Bits(MPEG_VLC_MBA_PEEK_BITS)) < MPEG_VLC_MBA_MIN_CODE) {
        if (code != MPEG_VLC_MBA_STUFFING) {
            if (code == MPEG_VLC_MBA_ESCAPE) {
                val += MPEG_VLC_MBA_ESCAPE_INC;
            } else {
                g_mpeg_fault_flag = 1;
                return 1;
            }
        }
        Flush_Buffer(MPEG_VLC_MBA_PEEK_BITS);
    }

    if (code >= MPEG_VLC_MBA_ONE_THRESH) {
        Flush_Buffer(1);
        return val + 1;
    }

    if (code >= MPEG_VLC_MBA_TAB1_THRESH) {
        code >>= 6;
        Flush_Buffer(k_mpeg_vlc_mba_tab1[code].len);
        return val + k_mpeg_vlc_mba_tab1[code].val;
    } else {
        code -= MPEG_VLC_MBA_MIN_CODE;
        Flush_Buffer(k_mpeg_vlc_mba_tab2[code].len);
        return val + k_mpeg_vlc_mba_tab2[code].val;
    }
}

s32 Get_Luma_DC_dct_diff(void) {
    s32 code, size, dct_diff;

    code = Show_Bits(5);
    if (code < BIT_MASK_5) {
        size = k_mpeg_vlc_dc_lum_tab0[code].val;
        Flush_Buffer(k_mpeg_vlc_dc_lum_tab0[code].len);
    } else {
        code = Show_Bits(9) - MPEG_VLC_DC_LUM_EXT_BASE;
        size = k_mpeg_vlc_dc_lum_tab1[code].val;
        Flush_Buffer(k_mpeg_vlc_dc_lum_tab1[code].len);
    }
    if (size == 0) {
        dct_diff = 0;
    } else {
        dct_diff = Get_Bits(size);
        if (!((dct_diff >> (size - 1)) & 1)) {
            dct_diff += 1;
            dct_diff -= (1 << size);
        }
    }
    return dct_diff;
}

s32 Get_Chroma_DC_dct_diff(void) {
    s32 code, size, dct_diff;

    code = Show_Bits(5);
    if (code < BIT_MASK_5) {
        size = k_mpeg_vlc_dc_chrom_tab0[code].val;
        Flush_Buffer(k_mpeg_vlc_dc_chrom_tab0[code].len);
    } else {
        code = Show_Bits(MPEG_VLC_DC_CHROM_EXT_BITS) - MPEG_VLC_DC_CHROM_EXT_BASE;
        size = k_mpeg_vlc_dc_chrom_tab1[code].val;
        Flush_Buffer(k_mpeg_vlc_dc_chrom_tab1[code].len);
    }
    if (size == 0) {
        dct_diff = 0;
    } else {
        dct_diff = Get_Bits(size);
        if (!((dct_diff >> (size - 1)) & 1)) {
            dct_diff += 1;
            dct_diff -= (1 << size);
        }
    }
    return dct_diff;
}
