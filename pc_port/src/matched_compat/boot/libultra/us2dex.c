/* LP64-safe compat overlay for boot/libultra/us2dex.c (guS2DInitBg).
 * Upstream PR/gs2dex.h declares u64 *imagePtr (8 B on LP64 instead of 4 B),
 * shifting imageLoad/imageFmt/imageSiz/tmemW/tmemH by +4 bytes! */
#include <stdint.h>

#define G_BGLT_LOADBLOCK 0x0033u
#define G_IM_FMT_CI      2u
#define GS_CALC_DXT(line) (((1u << 11) + (line) - 1u) / (line))

typedef struct {
    uint16_t imageX, imageW;
    int16_t  frameX;
    uint16_t frameW;
    uint16_t imageY, imageH;
    int16_t  frameY;
    uint16_t frameH;
    uint32_t imagePtr;
    uint16_t imageLoad;
    uint8_t  imageFmt;
    uint8_t  imageSiz;
    uint16_t imagePal;
    uint16_t imageFlip;
    uint16_t tmemW;
    uint16_t tmemH;
    uint16_t tmemLoadSH;
    uint16_t tmemLoadTH;
    uint16_t tmemSizeW;
    uint16_t tmemSize;
} GuestObjBg;
_Static_assert(sizeof(GuestObjBg) == 40, "GuestObjBg must be 40 bytes");

void guS2DInitBg(void *bg_in)
{
    GuestObjBg *b = (GuestObjBg *)bg_in;
    uint16_t tmemUse = (b->imageFmt == G_IM_FMT_CI) ? 256u : 512u;
    uint16_t shift = (uint16_t)(6u - b->imageSiz);

    if (b->imageLoad == G_BGLT_LOADBLOCK) {
        b->tmemW = (uint16_t)(b->imageW >> shift);
        b->tmemH = (uint16_t)((tmemUse / b->tmemW) << 2);
        b->tmemSizeW = (uint16_t)(b->tmemW << 1);
        b->tmemSize = (uint16_t)(b->tmemH * b->tmemSizeW);
        b->tmemLoadSH = (uint16_t)((b->tmemSize >> 1) - 1u);
        b->tmemLoadTH = (uint16_t)GS_CALC_DXT(b->tmemW);
    } else {
        b->tmemW = (uint16_t)((b->frameW >> shift) + 1u);
        b->tmemH = (uint16_t)((tmemUse / b->tmemW) << 2);
        b->tmemSizeW = (uint16_t)((b->imageW >> shift) * 2u);
        b->tmemSize = (uint16_t)(b->tmemH * b->tmemSizeW);
        b->tmemLoadSH = (uint16_t)((b->tmemW << 4) - 1u);
        b->tmemLoadTH = (uint16_t)(b->tmemH - 1u);
    }
}
