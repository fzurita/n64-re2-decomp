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

typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2c;
    s32 f30;
    u8 pad1[0x64 - 0x34];
    u16 f64;
    u16 f66;
    u16 f68;
} S6fd58Sub;

typedef struct {
    u8 pad0[0x1C];
    s32 f1c;
    u8 pad1[0x154 - 0x20];
    S6fd58Sub *f154;
    s16 f158;
    s16 f15a;
    s16 f15c;
    s16 f15e;
    s16 f160;
    s16 f162;
} S6fd58Arg;

s32 func_8006fd58(S6fd58Arg *arg0) {
    s32 dx = arg0->f158;
    S6fd58Sub *sub = arg0->f154;
    s32 dy = arg0->f15a;
    s32 dz = arg0->f15c;
    s32 rx, ry, rz;

    sub->f28 += dx;
    sub->f2c += dy;
    sub->f30 += dz;
    rx = arg0->f15e;
    ry = arg0->f160;
    rz = arg0->f162;
    sub->f64 += rx;
    sub->f66 += ry;
    sub->f68 += rz;
    arg0->f1c++;
    return 1;
}
