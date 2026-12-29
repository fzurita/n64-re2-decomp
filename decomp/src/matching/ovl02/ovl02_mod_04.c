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
} LayerData_u1;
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
} LayerData_u2;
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
} LayerData_u3;

extern DCTtab ovl02_D_80184f64[];
extern DCTtab ovl02_D_80184f88[];
extern DCTtab ovl02_D_80185324[];
extern DCTtab ovl02_D_8018533c[];
extern DCTtab ovl02_D_8018536c[];
extern DCTtab ovl02_D_8018539c[];
extern DCTtab ovl02_D_801853cc[];
extern DCTtab ovl02_D_801853fc[];
extern u8 ovl02_D_801854a0[];
extern s32 ovl02_D_80185780;
extern s32 ovl02_D_8018581c;
extern DCTtab ovl02_D_80184f40[];
extern DCTtab ovl02_D_8018503c[];
extern DCTtab ovl02_D_80185354[];
extern u8 ovl02_D_801854e0[];
extern s32 ovl02_D_8018575c;
extern s32 ovl02_D_8018579c;
extern s32 ovl02_D_801857b0;

extern void ovl02_8017b7e8(void);
extern s32 ovl02_8017b8f4(void);
extern void ovl02_8017b9ec(void);
extern s32 ovl02_8017bec8(s32);
extern s32 ovl02_8017f94c(void);
extern s32 ovl02_8017f9ec(void);

void ovl02_8017bf30(s32 comp, s32 dc_dct_pred[]) {
    extern LayerData *ovl02_D_80186c94;

    s32 val, i, j, sign;
    u32 code;
    DCTtab *tab;
    s16 *bp;
    s32 Incnt;
    u32 Bfr;

    bp = ovl02_D_80186c94->block[comp];

    if (comp < 4) {
        bp[0] = (dc_dct_pred[0] += ovl02_8017f94c()) << 3;
    } else if (comp == 4) {
        bp[0] = (dc_dct_pred[1] += ovl02_8017f9ec()) << 3;
    } else {
        bp[0] = (dc_dct_pred[2] += ovl02_8017f9ec()) << 3;
    }

    if (ovl02_D_80185780) {
        return;
    }

    Incnt = ovl02_D_80186c94->Incnt;
    Bfr = ovl02_D_80186c94->Bfr;

    for (i = 1; ; i++) {
        code = Bfr >> 16;

        if (code >= 16384) {
            tab = &ovl02_D_80184f64[code >> 12];
        } else if (code >= 1024) {
            tab = &ovl02_D_80184f88[code >> 8];
        } else if (code >= 512) {
            tab = &ovl02_D_80185324[code >> 6];
        } else if (code >= 256) {
            tab = &ovl02_D_8018533c[code >> 4];
        } else if (code >= 128) {
            tab = &ovl02_D_8018536c[code >> 3];
        } else if (code >= 64) {
            tab = &ovl02_D_8018539c[code >> 2];
        } else if (code >= 32) {
            tab = &ovl02_D_801853cc[code >> 1];
        } else if (code >= 16) {
            tab = &ovl02_D_801853fc[code];
        } else {
            ovl02_D_80185780 = 1;
            return;
        }

        Bfr <<= tab->len;
        Incnt -= tab->len;
        if (Incnt <= 24) {
            if (ovl02_D_8018581c && (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdmax - 4)) {
                do {
                    if (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdmax) {
                        ovl02_8017b9ec();
                    }
                    Bfr |= ovl02_8017b8f4() << (24 - Incnt);
                    Incnt += 8;
                } while (Incnt <= 24);
            } else if (ovl02_D_80186c94->Rdptr < ovl02_D_80186c94->Rdbfr + 2044) {
                do {
                    Bfr |= *ovl02_D_80186c94->Rdptr++ << (24 - Incnt);
                    Incnt += 8;
                } while (Incnt <= 24);
            } else {
                do {
                    if (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdbfr + 2048) {
                        ovl02_8017b7e8();
                    }
                    Bfr |= *ovl02_D_80186c94->Rdptr++ << (24 - Incnt);
                    Incnt += 8;
                } while (Incnt <= 24);
            }
        }

        if (tab->run == 64) {
            ovl02_D_80186c94->Incnt = Incnt;
            ovl02_D_80186c94->Bfr = Bfr;
            return;
        }

        if (tab->run == 65) {
            ovl02_D_80186c94->Incnt = Incnt;
            ovl02_D_80186c94->Bfr = Bfr;

            i += ovl02_8017bec8(6);

            val = ovl02_8017bec8(8);
            if (val == 0) {
                val = ovl02_8017bec8(8);
            } else if (val == 128) {
                val = ovl02_8017bec8(8) - 256;
            } else if (val > 128) {
                val -= 256;
            }

            if ((sign = (val < 0))) {
                val = -val;
            }

            Incnt = ovl02_D_80186c94->Incnt;
            Bfr = ovl02_D_80186c94->Bfr;
        } else {
            i += tab->run;
            val = tab->level;
            sign = Bfr >> 31;
            Bfr <<= 1;
            Incnt -= 1;
        }

        j = ovl02_D_801854a0[i];
        val = (val * ovl02_D_80186c94->quantizer_scale * ovl02_D_80186c94->intra_quantizer_matrix[j]) >> 3;
        val = (val - 1) | 1;
        bp[j] = sign ? -val : val;
    }
}

void ovl02_8017c38c(s32 comp) {
    extern LayerData_u1 *ovl02_D_80186c94;

    s32 val, i, j, sign;
    u32 code;
    DCTtab *tab;
    s16 *bp;
    s32 Incnt;
    u32 Bfr;
    u8 *Rdptr;

    bp = ovl02_D_80186c94->block[comp];
    Incnt = ovl02_D_80186c94->Incnt;
    Bfr = ovl02_D_80186c94->Bfr;
    Rdptr = ovl02_D_80186c94->Rdptr;

    for (i = 0; ; i++) {
        code = Bfr >> 16;

        if (code >= 16384) {
            if (i == 0) {
                tab = &ovl02_D_80184f40[code >> 12];
            } else {
                tab = &ovl02_D_80184f64[code >> 12];
            }
        } else if (code >= 1024) {
            tab = &ovl02_D_80184f88[code >> 8];
        } else if (code >= 512) {
            tab = &ovl02_D_80185324[code >> 6];
        } else if (code >= 256) {
            tab = &ovl02_D_8018533c[code >> 4];
        } else if (code >= 128) {
            tab = &ovl02_D_8018536c[code >> 3];
        } else if (code >= 64) {
            tab = &ovl02_D_8018539c[code >> 2];
        } else if (code >= 32) {
            tab = &ovl02_D_801853cc[code >> 1];
        } else if (code >= 16) {
            tab = &ovl02_D_801853fc[code];
        } else {
            ovl02_D_80185780 = 1;
            return;
        }

        Bfr <<= tab->len;
        Incnt -= tab->len;
        if (Incnt <= 24) {
            if (ovl02_D_8018581c && (Rdptr >= ovl02_D_80186c94->Rdmax - 4)) {
                ovl02_D_80186c94->Rdptr = Rdptr;
                do {
                    if (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdmax) {
                        ovl02_8017b9ec();
                    }
                    Bfr |= ovl02_8017b8f4() << (24 - Incnt);
                    Incnt += 8;
                } while (Incnt <= 24);
                Rdptr = ovl02_D_80186c94->Rdptr;
            } else if (Rdptr < ovl02_D_80186c94->Rdbfr + 2044) {
                do {
                    Bfr |= *Rdptr++ << (24 - Incnt);
                    Incnt += 8;
                } while (Incnt <= 24);
            } else {
                do {
                    if (Rdptr >= ovl02_D_80186c94->Rdbfr + 2048) {
                        ovl02_8017b7e8();
                        Rdptr = ovl02_D_80186c94->Rdptr;
                    }
                    Bfr |= *Rdptr++ << (24 - Incnt);
                    Incnt += 8;
                } while (Incnt <= 24);
            }
        }

        if (tab->run == 64) {
            ovl02_D_80186c94->Incnt = Incnt;
            ovl02_D_80186c94->Bfr = Bfr;
            ovl02_D_80186c94->Rdptr = Rdptr;
            return;
        }

        if (tab->run == 65) {
            ovl02_D_80186c94->Incnt = Incnt;
            ovl02_D_80186c94->Bfr = Bfr;
            ovl02_D_80186c94->Rdptr = Rdptr;

            i += ovl02_8017bec8(6);

            val = ovl02_8017bec8(8);
            if (val == 0) {
                val = ovl02_8017bec8(8);
            } else if (val == 128) {
                val = ovl02_8017bec8(8) - 256;
            } else if (val > 128) {
                val -= 256;
            }

            if ((sign = (val < 0))) {
                val = -val;
            }

            Incnt = ovl02_D_80186c94->Incnt;
            Bfr = ovl02_D_80186c94->Bfr;
            Rdptr = ovl02_D_80186c94->Rdptr;
        } else {
            i += tab->run;
            val = tab->level;
            sign = Bfr >> 31;
            Bfr <<= 1;
            Incnt -= 1;
        }

        j = ovl02_D_801854a0[i];
        val = (((val << 1) + 1) * ovl02_D_80186c94->quantizer_scale * ovl02_D_80186c94->non_intra_quantizer_matrix[j]) >> 4;
        val = (val - 1) | 1;
        bp[j] = sign ? -val : val;
    }
}

void ovl02_8017c788(s32 comp, s32 dc_dct_pred[]) {
    extern LayerData_u2 ovl02_D_80185824;
    extern LayerData_u2 ovl02_D_8018625c;
    extern LayerData_u2 *ovl02_D_80186c94;

    s32 val, i, j, sign, ncoeff, run;
    u32 code;
    DCTtab *tab;
    s16 *bp;
    s32 *qmat;
    LayerData_u2 *ld1;
    s32 Incnt;
    u32 Bfr;

    ld1 = (ovl02_D_80186c94->scalable_mode == 1) ? &ovl02_D_80185824 : ovl02_D_80186c94;
    bp = ld1->block[comp];

    if (ovl02_D_80185824.scalable_mode == 1) {
        if (ovl02_D_80185824.priority_breakpoint < 64) {
            ovl02_D_80186c94 = &ovl02_D_8018625c;
        } else {
            ovl02_D_80186c94 = &ovl02_D_80185824;
        }
    }

    qmat = (comp < 4 || ovl02_D_8018575c == 1) ? ld1->intra_quantizer_matrix : ld1->chroma_intra_quantizer_matrix;

    if (comp < 4) {
        val = (dc_dct_pred[0] += ovl02_8017f94c());
    } else if ((comp & 1) == 0) {
        val = (dc_dct_pred[1] += ovl02_8017f9ec());
    } else {
        val = (dc_dct_pred[2] += ovl02_8017f9ec());
    }

    if (ovl02_D_80185780) {
        return;
    }

    bp[0] = val << (3 - ovl02_D_8018579c);

    ncoeff = 0;
    Incnt = ovl02_D_80186c94->Incnt;
    Bfr = ovl02_D_80186c94->Bfr;

    for (i = 1; ; i++) {
        code = Bfr >> 16;

        if (code >= 16384 && !ovl02_D_801857b0) {
            tab = &ovl02_D_80184f64[code >> 12];
        } else if (code >= 1024) {
            if (ovl02_D_801857b0) {
                tab = &ovl02_D_8018503c[code >> 8];
            } else {
                tab = &ovl02_D_80184f88[code >> 8];
            }
        } else if (code >= 512) {
            if (ovl02_D_801857b0) {
                tab = &ovl02_D_80185354[(code >> 6) - 8];
            } else {
                tab = &ovl02_D_80185324[code >> 6];
            }
        } else if (code >= 256) {
            tab = &ovl02_D_8018533c[code >> 4];
        } else if (code >= 128) {
            tab = &ovl02_D_8018536c[code >> 3];
        } else if (code >= 64) {
            tab = &ovl02_D_8018539c[code >> 2];
        } else if (code >= 32) {
            tab = &ovl02_D_801853cc[code >> 1];
        } else if (code >= 16) {
            tab = &ovl02_D_801853fc[code];
        } else {
            ovl02_D_80185780 = 1;
            return;
        }

        Bfr <<= tab->len;
        Incnt -= tab->len;
        if (Incnt <= 24) {
            if (ovl02_D_80186c94->Rdptr < ovl02_D_80186c94->Rdbfr + 2044) {
                do {
                    Bfr |= *ovl02_D_80186c94->Rdptr++ << (24 - Incnt);
                    Incnt += 8;
                } while (Incnt <= 24);
            } else {
                do {
                    if (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdbfr + 2048) {
                        ovl02_8017b7e8();
                    }
                    Bfr |= *ovl02_D_80186c94->Rdptr++ << (24 - Incnt);
                    Incnt += 8;
                } while (Incnt <= 24);
            }
        }

        if (tab->run == 64) {
            ovl02_D_80186c94->Incnt = Incnt;
            ovl02_D_80186c94->Bfr = Bfr;
            return;
        }

        if (tab->run == 65) {
            ovl02_D_80186c94->Incnt = Incnt;
            ovl02_D_80186c94->Bfr = Bfr;

            i += ovl02_8017bec8(6);

            val = ovl02_8017bec8(12);
            if ((val & 2047) == 0) {
                ovl02_D_80185780 = 1;
                return;
            }
            if ((sign = (val >= 2048))) {
                val = 4096 - val;
            }

            Incnt = ovl02_D_80186c94->Incnt;
            Bfr = ovl02_D_80186c94->Bfr;
        } else {
            i += tab->run;
            val = tab->level;
            sign = Bfr >> 31;
            Bfr <<= 1;
            Incnt -= 1;
        }

        j = (ld1->alternate_scan ? ovl02_D_801854e0 : ovl02_D_801854a0)[i];
        val = (val * ld1->quantizer_scale * qmat[j]) >> 4;
        bp[j] = sign ? -val : val;
        ncoeff++;

        if (ovl02_D_80185824.scalable_mode == 1 && ncoeff == ovl02_D_80185824.priority_breakpoint - 63) {
            LayerData_u2 *tmp = ovl02_D_80186c94;
            ovl02_D_80186c94 = &ovl02_D_8018625c;
            tmp->Incnt = Incnt;
            tmp->Bfr = Bfr;
            Incnt = ovl02_D_8018625c.Incnt;
            Bfr = ovl02_D_8018625c.Bfr;
        }
    }
}

void ovl02_8017cc94(s32 comp) {
    extern LayerData_u3 ovl02_D_80185824;
    extern LayerData_u3 ovl02_D_8018625c;
    extern LayerData_u3 *ovl02_D_80186c94;

    s32 val, i, j, sign, ncoeff, run;
    u32 code;
    DCTtab *tab;
    s16 *bp;
    s32 *qmat;
    LayerData_u3 *ld1;
    s32 Incnt;
    u32 Bfr;

    ld1 = (ovl02_D_80186c94->scalable_mode == 1) ? &ovl02_D_80185824 : ovl02_D_80186c94;
    bp = ld1->block[comp];

    if (ovl02_D_80185824.scalable_mode == 1) {
        if (ovl02_D_80185824.priority_breakpoint < 64) {
            ovl02_D_80186c94 = &ovl02_D_8018625c;
        } else {
            ovl02_D_80186c94 = &ovl02_D_80185824;
        }
    }

    qmat = (comp < 4 || ovl02_D_8018575c == 1) ? ld1->non_intra_quantizer_matrix : ld1->chroma_non_intra_quantizer_matrix;

    ncoeff = 0;
    Incnt = ovl02_D_80186c94->Incnt;
    Bfr = ovl02_D_80186c94->Bfr;

    for (i = 0; ; i++) {
        code = Bfr >> 16;

        if (code >= 16384) {
            if (i == 0) {
                tab = &ovl02_D_80184f40[code >> 12];
            } else {
                tab = &ovl02_D_80184f64[code >> 12];
            }
        } else if (code >= 1024) {
            tab = &ovl02_D_80184f88[code >> 8];
        } else if (code >= 512) {
            tab = &ovl02_D_80185324[code >> 6];
        } else if (code >= 256) {
            tab = &ovl02_D_8018533c[code >> 4];
        } else if (code >= 128) {
            tab = &ovl02_D_8018536c[code >> 3];
        } else if (code >= 64) {
            tab = &ovl02_D_8018539c[code >> 2];
        } else if (code >= 32) {
            tab = &ovl02_D_801853cc[code >> 1];
        } else if (code >= 16) {
            tab = &ovl02_D_801853fc[code];
        } else {
            ovl02_D_80185780 = 1;
            return;
        }

        Bfr <<= tab->len;
        Incnt -= tab->len;
        if (Incnt <= 24) {
            if (ovl02_D_80186c94->Rdptr < ovl02_D_80186c94->Rdbfr + 2044) {
                do {
                    Bfr |= *ovl02_D_80186c94->Rdptr++ << (24 - Incnt);
                    Incnt += 8;
                } while (Incnt <= 24);
            } else {
                do {
                    if (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdbfr + 2048) {
                        ovl02_8017b7e8();
                    }
                    Bfr |= *ovl02_D_80186c94->Rdptr++ << (24 - Incnt);
                    Incnt += 8;
                } while (Incnt <= 24);
            }
        }

        if (tab->run == 64) {
            ovl02_D_80186c94->Incnt = Incnt;
            ovl02_D_80186c94->Bfr = Bfr;
            return;
        }

        if (tab->run == 65) {
            ovl02_D_80186c94->Incnt = Incnt;
            ovl02_D_80186c94->Bfr = Bfr;

            i += ovl02_8017bec8(6);

            val = ovl02_8017bec8(12);
            if ((val & 2047) == 0) {
                ovl02_D_80185780 = 1;
                return;
            }
            if ((sign = (val >= 2048))) {
                val = 4096 - val;
            }

            Incnt = ovl02_D_80186c94->Incnt;
            Bfr = ovl02_D_80186c94->Bfr;
        } else {
            i += tab->run;
            val = tab->level;
            sign = Bfr >> 31;
            Bfr <<= 1;
            Incnt -= 1;
        }

        j = (ld1->alternate_scan ? ovl02_D_801854e0 : ovl02_D_801854a0)[i];
        val = (((val << 1) + 1) * ld1->quantizer_scale * qmat[j]) >> 5;
        bp[j] = sign ? -val : val;
        ncoeff++;

        if (ovl02_D_80185824.scalable_mode == 1 && ncoeff == ovl02_D_80185824.priority_breakpoint - 63) {
            LayerData_u3 *tmp = ovl02_D_80186c94;
            ovl02_D_80186c94 = &ovl02_D_8018625c;
            tmp->Incnt = Incnt;
            tmp->Bfr = Bfr;
            Incnt = ovl02_D_8018625c.Incnt;
            Bfr = ovl02_D_8018625c.Bfr;
        }
    }
}
