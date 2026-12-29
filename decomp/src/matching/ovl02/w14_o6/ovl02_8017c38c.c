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
    u8 pad21C[0x218];
    s32 quantizer_scale;
    s16 block[12][64];
} LayerData;

extern void ovl02_8017b7e8(void);
extern s32 ovl02_8017b8f4(void);
extern void ovl02_8017b9ec(void);
extern s32 ovl02_8017bec8(s32);

extern DCTtab ovl02_D_80184f40[];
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
extern LayerData *ovl02_D_80186c94;

void ovl02_8017c38c(s32 comp) {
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
