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

extern s32 ovl02_8017bec8(s32);
extern s32 ovl02_8017f260(void);
extern u8 ovl02_D_80184b50[3][4];
extern u8 ovl02_D_80184b5c[9];
extern s32 ovl02_D_80185780;
extern s32 ovl02_D_801857a0;
extern s32 ovl02_D_801857a8;
extern s32 ovl02_D_801857ac;
extern s32 ovl02_D_801857c0;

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
