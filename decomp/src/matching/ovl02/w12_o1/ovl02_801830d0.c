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

void ovl02_801830d0(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h) {
    s32 j;
    u8 *s2 = s + lx2;
    u8 *p0 = s;
    u8 *p1 = d;

    for (j = 0; j < h; j++) {
        p1[0] = (u32)(p0[0] + s2[0] + 1) >> 1;
        p1[1] = (u32)(p0[1] + s2[1] + 1) >> 1;
        p1[2] = (u32)(p0[2] + s2[2] + 1) >> 1;
        p1[3] = (u32)(p0[3] + s2[3] + 1) >> 1;
        p1[4] = (u32)(p0[4] + s2[4] + 1) >> 1;
        p1[5] = (u32)(p0[5] + s2[5] + 1) >> 1;
        p1[6] = (u32)(p0[6] + s2[6] + 1) >> 1;
        p1[7] = (u32)(p0[7] + s2[7] + 1) >> 1;
        p1[8] = (u32)(p0[8] + s2[8] + 1) >> 1;
        p1[9] = (u32)(p0[9] + s2[9] + 1) >> 1;
        p1[10] = (u32)(p0[10] + s2[10] + 1) >> 1;
        p1[11] = (u32)(p0[11] + s2[11] + 1) >> 1;
        p1[12] = (u32)(p0[12] + s2[12] + 1) >> 1;
        p1[13] = (u32)(p0[13] + s2[13] + 1) >> 1;
        p1[14] = (u32)(p0[14] + s2[14] + 1) >> 1;
        p1[15] = (u32)(p0[15] + s2[15] + 1) >> 1;
        p0 += lx;
        s2 += lx;
        p1 += lx;
    }
}
