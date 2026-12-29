typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 f0[0x20];
} Slot;

typedef struct {
    u8 pad0[2];
    s8 f2;
    u8 pad3;
    s8 f4[4];
    s8 f8[4];
    u8 padC[0x10];
    u8 *f1C;
    u8 pad20[0xA0];
    Slot fC0[4];
    Slot *f140;
    u8 *f144[4];
} Arg;

extern u8 *D_80114f2c[1];

s32 func_8006e3d4(Arg *arg0) {
    u8 *p;
    s32 idx;
    s32 b1;
    u32 off;

    p = arg0->f1C;
    idx = arg0->f2;
    b1 = p[1];
    p += 2;
    arg0->f144[idx] = p;
    idx++;
    arg0->f4[idx] = -1;
    arg0->f8[idx] = -1;
    arg0->f140 = &arg0->fC0[idx];
    p = D_80114f2c[0];
    off = ((u16 *)p)[b1];
    arg0->f2 = idx;
    arg0->f1C = p + off;
    return 1;
}
