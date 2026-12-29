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
} LayerData;

extern void ovl02_8017b7e8(void);
extern s32 ovl02_8017bec8(s32);
extern s32 ovl02_8017f94c(void);
extern s32 ovl02_8017f9ec(void);

extern DCTtab ovl02_D_80184f64[];
extern DCTtab ovl02_D_80184f88[];
extern DCTtab ovl02_D_8018503c[];
extern DCTtab ovl02_D_80185324[];
extern DCTtab ovl02_D_8018533c[];
extern DCTtab ovl02_D_80185354[];
extern DCTtab ovl02_D_8018536c[];
extern DCTtab ovl02_D_8018539c[];
extern DCTtab ovl02_D_801853cc[];
extern DCTtab ovl02_D_801853fc[];
extern u8 ovl02_D_801854a0[];
extern u8 ovl02_D_801854e0[];
extern s32 ovl02_D_8018575c;
extern s32 ovl02_D_80185780;
extern s32 ovl02_D_8018579c;
extern s32 ovl02_D_801857b0;
extern LayerData ovl02_D_80185824;
extern LayerData ovl02_D_8018625c;
extern LayerData *ovl02_D_80186c94;

void ovl02_8017c788(s32 comp, s32 dc_dct_pred[]) {
    s32 val, i, j, sign, ncoeff, run;
    u32 code;
    DCTtab *tab;
    s16 *bp;
    s32 *qmat;
    LayerData *ld1;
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
            LayerData *tmp = ovl02_D_80186c94;
            ovl02_D_80186c94 = &ovl02_D_8018625c;
            tmp->Incnt = Incnt;
            tmp->Bfr = Bfr;
            Incnt = ovl02_D_8018625c.Incnt;
            Bfr = ovl02_D_8018625c.Bfr;
        }
    }
}
