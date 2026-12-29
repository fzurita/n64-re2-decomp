typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

void ovl02_80182c28(u8 *s, u8 *d, s32 lx, s32 h) {
    s32 j;
    u32 a, b;
    u8 *p0 = s;
    u8 *p1 = d;

    for (j = 0; j < h; j++) {
        a = p0[0]; b = p0[1]; p1[0] = (u32)(a + b + 1) >> 1;
        a = p0[2]; p1[1] = (u32)(b + a + 1) >> 1;
        b = p0[3]; p1[2] = (u32)(a + b + 1) >> 1;
        a = p0[4]; p1[3] = (u32)(b + a + 1) >> 1;
        b = p0[5]; p1[4] = (u32)(a + b + 1) >> 1;
        a = p0[6]; p1[5] = (u32)(b + a + 1) >> 1;
        b = p0[7]; p1[6] = (u32)(a + b + 1) >> 1;
        p1[7] = (u32)(b + p0[8] + 1) >> 1;
        p0 += lx;
        p1 += lx;
    }
}
