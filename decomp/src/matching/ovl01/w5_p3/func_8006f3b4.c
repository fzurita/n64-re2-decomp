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
    u8 pad[0x184B0];
    u8 *f184b0[256];
} S6f3b4G;

typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} S6f3b4Arg;

extern S6f3b4G D_800c76b0;
extern s32 (*D_80115290[])(u8 *, u8 *);
extern u8 *D_801152cc;

s32 func_8006f3b4(S6f3b4Arg *arg0) {
    u8 *p = D_800c76b0.f184b0[arg0->f1c[1]];
    u8 *a0;

    D_801152cc = p;
    if (p[1] & 0x80) {
        a0 = p + 0x14;
    } else {
        a0 = p + 0xC;
    }
    D_80115290[p[0]](a0, p);
    arg0->f1c += 2;
    return 1;
}
