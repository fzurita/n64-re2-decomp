typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x438];
    s16 block[12][64];
} LayerData;

extern u8 *ovl02_D_80185734[3];
extern u8 *ovl02_D_80185740;
extern s32 ovl02_D_80185754;
extern s32 ovl02_D_8018575c;
extern s32 ovl02_D_80185760;
extern s32 ovl02_D_801857a0;
extern LayerData *ovl02_D_80186c94;

void ovl02_8017eed4(s32 comp, s32 bx, s32 by, s32 dct_type, s32 addflag) {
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
