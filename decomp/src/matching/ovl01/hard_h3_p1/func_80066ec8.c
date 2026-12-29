typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x120];
    s32 f120;
    s32 f124;
    s32 f128;
    u16 f12C;
    u16 f12E;
    u8 pad130[0x1B4 - 0x130];
    s16 f1B4;
    s16 f1B6;
} Obj66ec8;

typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
} Box66ec8;

extern s32 func_80066e28(Obj66ec8 *, s32, Box66ec8 *);

s32 func_80066ec8(Obj66ec8 *arg0, s32 arg1, Box66ec8 *arg2) {
    u32 w = arg0->f12C * 2 + arg2->w;
    u32 h = arg0->f12E * 2 + arg2->h;
    u32 dx;
    u32 dz;
    u32 flg;
    s32 d;

    dx = (arg0->f1B4 + arg0->f12C) - arg2->x;
    flg = (dx >= w) << 1;
    dz = (arg0->f1B6 + arg0->f12E) - arg2->z;
    flg |= (dz >= h);
    if (dx == (u32)-1 || dx == w + 1) {
        flg = 2;
    }
    if (dz == (u32)-1 || dz == (arg2->h + arg0->f12E * 2 + 1)) {
        flg = 1;
    }
    if (flg == 0) {
        return func_80066e28(arg0, arg1, arg2);
    }
    if (flg & 2) {
        s32 c;
        d = arg0->f120 - arg0->f1B4;
        w = arg0->f12C + (arg2->w >> 1) + 1;
        c = arg2->x + (arg2->w >> 1);
        arg0->f120 = (d >= 0) ? (c - (s32)w) : (c + (s32)w);
    }
    if (flg & 1) {
        s32 c;
        d = arg0->f128 - arg0->f1B6;
        h = arg0->f12E + (arg2->h >> 1) + 1;
        c = arg2->z + (arg2->h >> 1);
        arg0->f128 = (d >= 0) ? (c - (s32)h) : (c + (s32)h);
    }
    return 1;
}
