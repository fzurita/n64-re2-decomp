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
    u8 pad0[0x120];
    s32 f120;
    s32 f124;
    s32 f128;
} S_arg0;

typedef struct {
    s16 f0;
    s16 f2;
    u16 f4;
} S_arg2;

extern s32 func_80040bb4(s32);

s32 func_80069090(S_arg0 *arg0, s32 arg1, S_arg2 *arg2) {
    u32 half = arg2->f4 >> 1;
    s32 dx = arg0->f120 - (arg2->f0 + half);
    s32 dz = arg0->f128 - (arg2->f2 + half);
    s32 rad = half + arg1;
    s32 dist = func_80040bb4(dx * dx + dz * dz);

    rad -= dist;
    if (rad <= 0) {
        return 0;
    }
    arg0->f120 += ((dx + 8) * rad) / dist;
    arg0->f128 += ((dz + 8) * rad) / dist;
    return 1;
}
