typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

void ovl02_80183a40(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h) {
    s32 j;
    u8 *s2 = s + lx2;
    u8 *p0 = s;
    u8 *p1 = d;
    u32 a0, a1, b0, b1;

    for (j = 0; j < h; j++) {
        a0 = p0[0]; b0 = s2[0];
        a1 = p0[1]; b1 = s2[1];
        p1[0] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[2]; b0 = s2[2];
        p1[1] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[3]; b1 = s2[3];
        p1[2] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[4]; b0 = s2[4];
        p1[3] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[5]; b1 = s2[5];
        p1[4] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[6]; b0 = s2[6];
        p1[5] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[7]; b1 = s2[7];
        p1[6] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        p1[7] = (u32)(a1 + p0[8] + b1 + s2[8] + 2) >> 2;
        p0 += lx;
        s2 += lx;
        p1 += lx;
    }
}
