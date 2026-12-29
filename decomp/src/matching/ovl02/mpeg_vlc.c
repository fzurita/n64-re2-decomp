/* Merged Pure-C TU: ovl02/ovl02_mod_05 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct { s8 a; s8 b; } Pair;
typedef struct {
    s8 a;
    s8 b;
} Pair2;
typedef struct {
    s8 val;
    s8 len;
} VLCtab;

extern s32 ovl02_D_8018576c;
extern s8 *ovl02_D_80186c94;
extern s32 ovl02_D_80185780;
extern s32 ovl02_D_80184b70;
extern s32 ovl02_D_80184b80;
extern s32 ovl02_D_80184b90;
extern s32 ovl02_D_80184bb0;
extern Pair ovl02_D_80184bc0[];
extern s32 ovl02_D_80184be0;
extern s32 ovl02_D_80184c00;
extern Pair ovl02_D_80184c1c[];
extern Pair ovl02_D_80184c34[];
extern Pair ovl02_D_80184c44[];
extern Pair ovl02_D_80184c64[];
extern Pair ovl02_D_80184c74[];
extern Pair ovl02_D_80184c84[];
extern Pair ovl02_D_80184c94[];
extern Pair2 ovl02_D_80184cac[];
extern Pair2 ovl02_D_80184cec[];
extern Pair2 ovl02_D_80184d6c[];
extern VLCtab ovl02_D_80184d7c[];
extern VLCtab ovl02_D_80184d9c[];
extern VLCtab ovl02_D_80184e6c[];
extern VLCtab ovl02_D_80184eac[];
extern VLCtab ovl02_D_80184ecc[];
extern VLCtab ovl02_D_80184f0c[];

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

    if (*(s32 *)(ovl02_D_80186c94 + 0x420) == 3) {
        ret = mpeg_get_snr_mb_type();
    } else {
        switch (ovl02_D_8018576c) {
        case 1:
            if (*(s32 *)(ovl02_D_80186c94 + 0x42C) != 0) {
                ret = mpeg_get_i_spatial_mb_type();
            } else {
                ret = mpeg_get_i_macroblock_type();
            }
            break;
        case 2:
            if (*(s32 *)(ovl02_D_80186c94 + 0x42C) != 0) {
                ret = mpeg_get_p_spatial_mb_type();
            } else {
                ret = mpeg_get_p_macroblock_type();
            }
            break;
        case 3:
            if (*(s32 *)(ovl02_D_80186c94 + 0x42C) != 0) {
                ret = mpeg_get_b_spatial_mb_type();
            } else {
                ret = mpeg_get_b_macroblock_type();
            }
            break;
        case 4:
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
    ovl02_D_80185780 = 1;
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
        var_v0 = ((s32)&ovl02_D_80184b70);
        goto block_4;
    }
    if (var_s0 != 0) {
        var_v0 = ((s32)&ovl02_D_80184b80);
block_4:
        temp_s0 = (var_s0 * 2) + var_v0;
        mpeg_flush_buffer((*(s8 *)((s8 *)(temp_s0) + (1))));
        return (*(s8 *)(temp_s0));
    }
    *(s32 *)((s32)&ovl02_D_80185780) = 1;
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
        var_v0 = ((s32)&ovl02_D_80184b90);
        goto block_4;
    }
    if (var_s0 != 0) {
        var_v0 = ((s32)&ovl02_D_80184bb0);
block_4:
        temp_s0 = (var_s0 * 2) + var_v0;
        mpeg_flush_buffer((*(s8 *)((s8 *)(temp_s0) + (1))));
        return (*(s8 *)(temp_s0));
    }
    *(s32 *)((s32)&ovl02_D_80185780) = 1;
    return 0;
}

s32 mpeg_get_d_macroblock_type(void) {
    if (mpeg_get_bits1() == 0) {
        *(s32 *)((s32)&ovl02_D_80185780) = 1;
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
        mpeg_flush_buffer(ovl02_D_80184bc0[idx].b);
        ret = ovl02_D_80184bc0[idx].a;
    } else {
        ovl02_D_80185780 = 1;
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
        *(s32 *)((s32)&ovl02_D_80185780) = 1;
        return 0;
    }
    if (var_s0 < 0x10) {
        var_v0 = ((s32)&ovl02_D_80184c00);
    } else {
        var_s0 = var_s0 >> 3;
        var_v0 = ((s32)&ovl02_D_80184be0);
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
        p = &ovl02_D_80184c1c[v >> 5];
    } else if (v >= 0x10) {
        p = &ovl02_D_80184c34[v >> 2];
    } else if (v < 8) {
        ovl02_D_80185780 = 1;
        return 0;
    } else {
        p = &ovl02_D_80184c44[v];
    }
    mpeg_flush_buffer(p->b);
    return p->a;
}

s32 mpeg_get_snr_mb_type(void) {
    extern s32 mpeg_show_bits();
    extern s32 mpeg_flush_buffer();

    s32 v;
    if ((v = mpeg_show_bits(3)) == 0) {
        ovl02_D_80185780 = 1;
        return 0;
    }
    mpeg_flush_buffer(ovl02_D_80184c64[v].b);
    return ovl02_D_80184c64[v].a;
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
        tbl = (s32)ovl02_D_80184c74;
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
        tbl = (s32)ovl02_D_80184c84;
        goto common;
    }
    v -= 0xC;
    if (v < 0) {
        ovl02_D_80185780 = 1;
        return 0;
    }
    tbl = (s32)ovl02_D_80184c94;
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
        tbl = ovl02_D_80184cac;
    } else if (v >= 8) {
        v >>= 1;
        tbl = ovl02_D_80184cec;
    } else if (v <= 0) {
        goto err;
    } else {
        tbl = ovl02_D_80184d6c;
    }
    p = (Pair2 *)((u32)(v * 2) + (u32)tbl);
    mpeg_flush_buffer(p->b);
    return p->a;
err:
    ovl02_D_80185780 = 1;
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
                ovl02_D_80185780 = 1;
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
        mpeg_flush_buffer(ovl02_D_80184d7c[code].len);
        return val + ovl02_D_80184d7c[code].val;
    } else {
        code -= 24;
        mpeg_flush_buffer(ovl02_D_80184d9c[code].len);
        return val + ovl02_D_80184d9c[code].val;
    }
}

s32 mpeg_get_luma_dc_diff(void) {
    extern s32 mpeg_show_bits();
    extern void mpeg_flush_buffer();

    s32 code, size, dct_diff;

    code = mpeg_show_bits(5);
    if (code < 0x1F) {
        size = ovl02_D_80184e6c[code].val;
        mpeg_flush_buffer(ovl02_D_80184e6c[code].len);
    } else {
        code = mpeg_show_bits(9) - 0x1F0;
        size = ovl02_D_80184eac[code].val;
        mpeg_flush_buffer(ovl02_D_80184eac[code].len);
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
        size = ovl02_D_80184ecc[code].val;
        mpeg_flush_buffer(ovl02_D_80184ecc[code].len);
    } else {
        code = mpeg_show_bits(0xA) - 0x3E0;
        size = ovl02_D_80184f0c[code].val;
        mpeg_flush_buffer(ovl02_D_80184f0c[code].len);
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
