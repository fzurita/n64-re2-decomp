typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef int s32;
u32 func_8009c28c(u16 *arg0, s32 arg1) {
    s32 q = arg1;
    s32 z = 0;
    s32 n, rem;
    u32 hi, lo;
    s32 i;
    u32 c1, c2;
    if (arg1 < 0) q = arg1 + 3;
    if (((u32)arg1 << 1) & 1U) z = 1;
    hi = 0;
    do { lo = 0; } while (0);
    q >>= 2;
    n = q * 2;
    rem = arg1 - q * 4;
    i = 0;
    if (z < n) {
        do {
            hi += arg0[i];
            lo += arg0[i + 1];
            i += 2;
        } while (i < n);
    }
    if (rem > 0) {
        hi += ((u8 *)&arg0[n])[0] << 8;
    }
    if (rem >= 2) {
        hi += ((u8 *)&arg0[n])[1];
    }
    if (rem == 3) {
        lo += ((u8 *)&arg0[n])[2] << 8;
    }
    while ((c1 = hi >> 16, c2 = lo >> 16, c1 != 0 || c2 != 0)) {
        hi = (hi & 0xFFFF) + c2;
        lo = (lo & 0xFFFF) + c1;
    }
    return (hi << 16) + lo;
}
