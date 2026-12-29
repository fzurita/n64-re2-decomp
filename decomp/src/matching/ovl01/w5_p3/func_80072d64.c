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
    u8 pad[0x2C];
    u8 *f2c;
} S72d64Inner;

typedef struct {
    u8 pad0[0x1827C];
    S72d64Inner *f1827c;
    u8 pad1[0x215FC - 0x18280];
    s16 f215fc;
} S72d64G;

typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} S72d64Arg;

extern S72d64G D_800c76b0;

s32 func_80072d64(S72d64Arg *arg0) {
    u8 *p = arg0->f1c;
    u8 *dst = D_800c76b0.f1827c->f2c + D_800c76b0.f215fc * 0x28 + (p[1] * 3 + 4);

    dst[0] = p[2];
    dst[1] = p[3];
    dst[2] = p[4];
    arg0->f1c = p + 6;
    return 1;
}
