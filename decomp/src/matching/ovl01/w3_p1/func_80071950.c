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
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} S71950A;

typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 pad8[0x1E0];
    u8 f1e8;
    s8 f1e9;
    u8 pad1ea[0x7E];
    s16 f268;
    u8 pad26a[6];
    s16 f270;
    s16 f272;
} S71950B;

typedef struct {
    u8 pad0[0x1C];
    S71950A *f1c;
    u8 pad20[0x134];
    S71950B *f154;
} S71950Arg;

s32 func_80071950(S71950Arg *arg0) {
    S71950A *a = arg0->f1c;
    S71950B *b = arg0->f154;
    s32 b2 = a->f2;
    s32 b3 = a->f3;
    s32 b1 = a->f1;

    b->f1e9 = 0;
    b->f270 = 0;
    b->f272 = 0;
    b->f04 = (b1 << 0x10) | 0x04000000;
    b->f1e8 = b2;
    b->f268 = b3;
    arg0->f1c += 1;
    return 1;
}
