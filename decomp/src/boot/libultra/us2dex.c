#define _LANGUAGE_C
#define _MIPS_SZLONG 32
#define _FINALROM
#include <ultra64.h>
#include <PR/gs2dex.h>

void guS2DInitBg(uObjBg *bg) {
    u16 tmemUse;
    u16 shift;

    tmemUse = (bg->b.imageFmt == G_IM_FMT_CI) ? 256 : 512;
    shift = 6 - bg->b.imageSiz;

    if (bg->b.imageLoad == G_BGLT_LOADBLOCK) {
        bg->b.tmemW = bg->b.imageW >> shift;
        bg->b.tmemH = (tmemUse / bg->b.tmemW) << 2;
        bg->b.tmemSizeW = bg->b.tmemW << 1;
        bg->b.tmemSize = bg->b.tmemH * bg->b.tmemSizeW;
        bg->b.tmemLoadSH = (bg->b.tmemSize >> 1) - 1;
        bg->b.tmemLoadTH = GS_CALC_DXT(bg->b.tmemW);
    } else {
        bg->b.tmemW = (bg->b.frameW >> shift) + 1;
        bg->b.tmemH = (tmemUse / bg->b.tmemW) << 2;
        bg->b.tmemSizeW = (bg->b.imageW >> shift) * 2;
        bg->b.tmemSize = bg->b.tmemH * bg->b.tmemSizeW;
        bg->b.tmemLoadSH = (bg->b.tmemW << 4) - 1;
        bg->b.tmemLoadTH = bg->b.tmemH - 1;
    }
    return;
}
