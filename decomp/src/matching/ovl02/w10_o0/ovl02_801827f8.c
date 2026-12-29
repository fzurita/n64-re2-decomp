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

void ovl02_801827f8(u8 *s, u8 *d, s32 lx, s32 h) {
    s32 j;

    for (j = 0; j < h; j++) {
        d[0] = (u32)(d[0] + s[0] + 1) >> 1;
        d[1] = (u32)(d[1] + s[1] + 1) >> 1;
        d[2] = (u32)(d[2] + s[2] + 1) >> 1;
        d[3] = (u32)(d[3] + s[3] + 1) >> 1;
        d[4] = (u32)(d[4] + s[4] + 1) >> 1;
        d[5] = (u32)(d[5] + s[5] + 1) >> 1;
        d[6] = (u32)(d[6] + s[6] + 1) >> 1;
        d[7] = (u32)(d[7] + s[7] + 1) >> 1;
        d[8] = (u32)(d[8] + s[8] + 1) >> 1;
        d[9] = (u32)(d[9] + s[9] + 1) >> 1;
        d[10] = (u32)(d[10] + s[10] + 1) >> 1;
        d[11] = (u32)(d[11] + s[11] + 1) >> 1;
        d[12] = (u32)(d[12] + s[12] + 1) >> 1;
        d[13] = (u32)(d[13] + s[13] + 1) >> 1;
        d[14] = (u32)(d[14] + s[14] + 1) >> 1;
        d[15] = (u32)(d[15] + s[15] + 1) >> 1;
        s += lx;
        d += lx;
    }
}
