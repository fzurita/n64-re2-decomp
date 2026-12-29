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

extern s32 ovl02_D_801857a0;
extern s32 ovl02_D_801857a4;

void ovl02_8018046c(s32 DMV[][2], s32 *dmvector, s32 mvx, s32 mvy) {
    if (ovl02_D_801857a0 == 3) {
        if (ovl02_D_801857a4) {
            DMV[0][0] = (mvx > 0 ? (mvx + 1) >> 1 : mvx >> 1) + dmvector[0];
            DMV[0][1] = (mvy > 0 ? (mvy + 1) >> 1 : mvy >> 1) + dmvector[1] - 1;
            DMV[1][0] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[1][1] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        } else {
            DMV[0][0] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[0][1] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            DMV[1][0] = (mvx > 0 ? (mvx + 1) >> 1 : mvx >> 1) + dmvector[0];
            DMV[1][1] = (mvy > 0 ? (mvy + 1) >> 1 : mvy >> 1) + dmvector[1] + 1;
        }
    } else {
        s32 y;
        DMV[0][0] = (mvx > 0 ? (mvx + 1) >> 1 : mvx >> 1) + dmvector[0];
        y = (mvy > 0 ? (mvy + 1) >> 1 : mvy >> 1) + dmvector[1];
        DMV[0][1] = y;
        if (ovl02_D_801857a0 == 1) {
            DMV[0][1] = y - 1;
        } else {
            DMV[0][1] = y + 1;
        }
    }
}
