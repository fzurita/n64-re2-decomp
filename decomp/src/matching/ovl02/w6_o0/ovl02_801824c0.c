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

extern s32 ovl02_801826c0();
extern s32 ovl02_8018277c();
extern s32 ovl02_801827f8();
extern s32 ovl02_801829b4();
extern s32 ovl02_80182ab0();
extern s32 ovl02_80182c28();
extern s32 ovl02_80182d00();
extern s32 ovl02_80182f78();
extern s32 ovl02_801830d0();
extern s32 ovl02_80183298();
extern s32 ovl02_801833a0();
extern s32 ovl02_80183668();
extern s32 ovl02_801837f0();
extern s32 ovl02_80183a40();
extern s32 ovl02_80183b90();
extern s32 ovl02_80183ea4();
void ovl02_801824c0(u8 *src, u8 *dst, s32 lx, s32 lx2, s32 w, s32 h, s32 x, s32 y, s32 dx, s32 dy, s32 average_flag) {
    s32 xint, xh, yint, yh;
    u8 *s, *d;

    xint = dx >> 1;
    xh = dx & 1;
    yint = dy >> 1;
    yh = dy & 1;

    s = src + lx * (y + yint) + x + xint;
    d = dst + lx * y + x;

    if (!xh && !yh) {
        if (average_flag) {
            if (w != 8) {
                ovl02_801827f8(s, d, lx2, h);
            } else {
                ovl02_801829b4(s, d, lx2, h);
            }
        } else {
            if (w != 8) {
                ovl02_801826c0(s, d, lx2, h);
            } else {
                ovl02_8018277c(s, d, lx2, h);
            }
        }
    } else if (!xh && yh) {
        if (average_flag) {
            if (w != 8) {
                ovl02_801833a0(s, d, lx, lx2, h);
            } else {
                ovl02_80183668(s, d, lx, lx2, h);
            }
        } else {
            if (w != 8) {
                ovl02_801830d0(s, d, lx, lx2, h);
            } else {
                ovl02_80183298(s, d, lx, lx2, h);
            }
        }
    } else if (xh && !yh) {
        if (average_flag) {
            if (w != 8) {
                ovl02_80182d00(s, d, lx2, h);
            } else {
                ovl02_80182f78(s, d, lx2, h);
            }
        } else {
            if (w != 8) {
                ovl02_80182ab0(s, d, lx2, h);
            } else {
                ovl02_80182c28(s, d, lx2, h);
            }
        }
    } else {
        if (average_flag) {
            if (w != 8) {
                ovl02_80183b90(s, d, lx, lx2, h);
            } else {
                ovl02_80183ea4(s, d, lx, lx2, h);
            }
        } else {
            if (w != 8) {
                ovl02_801837f0(s, d, lx, lx2, h);
            } else {
                ovl02_80183a40(s, d, lx, lx2, h);
            }
        }
    }
}
