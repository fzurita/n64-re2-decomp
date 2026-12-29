typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;
void ovl02_80183298(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h) {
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
        p0 += lx;
        s2 += lx;
        p1 += lx;
    }
}
