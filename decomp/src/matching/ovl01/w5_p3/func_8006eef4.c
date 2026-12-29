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
    u8 pad0[0x184B0];
    void *f184b0[256];
    u8 pad1[0x20F54 - 0x184B0 - 256 * 4];
    u8 f20f54;
} S6eef4;

typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} S6eef4Arg;

extern S6eef4 D_800c76b0;

s32 func_8006eef4(S6eef4Arg *arg0) {
    u8 idx = arg0->f1c[1];
    if (D_800c76b0.f184b0[idx] == NULL) {
        D_800c76b0.f20f54 += 1;
    }
    D_800c76b0.f184b0[idx] = arg0->f1c + 2;
    arg0->f1c[3] |= 0x80;
    arg0->f1c += 0x1C;
    return 1;
}
