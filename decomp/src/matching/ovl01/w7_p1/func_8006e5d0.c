typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x1C];
    u8 *f1C;
} Arg6e5d0;

extern u32 *D_80115090[];

s32 func_8006e5d0(Arg6e5d0 *arg0) {
    u8 *p = arg0->f1C;
    s32 a = p[1];
    s32 b = p[2];
    s32 c = p[3];
    u32 *dst;
    s32 bit;
    u32 mask = 0x80000000U;

    arg0->f1C = p + 4;
    dst = &D_80115090[a][b >> 5];
    bit = b & 0x1F;
    switch (c) {
    case 0:
        *dst &= ~(mask >> bit);
        return 1;
    case 1:
        *dst |= mask >> bit;
        return 1;
    case 7:
        *dst ^= mask >> bit;
        return 1;
    }
    return 1;
}
