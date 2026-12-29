#include "common.h"

extern s32 (*ovl03_D_80160b70[])(void);
extern u8 ovl03_D_80160c1d;

s32 ovl03_8015d8c0(void) {
    return ovl03_D_80160b70[ovl03_D_80160c1d]();
}
