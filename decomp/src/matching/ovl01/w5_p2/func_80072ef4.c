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
    u8 pad0[0x1C];
    u8 *f1c;
} S72ef4Arg;

typedef struct {
    u8 pad0[0x2C];
    u8 *f2c;
} S72ef4Sub;

typedef struct {
    u8 pad0[0x1827C];
    S72ef4Sub *f1827c;
} S72ef4Glob;

extern S72ef4Glob D_800c76b0;

s32 func_80072ef4(S72ef4Arg *arg0) {
    u8 *cmd = arg0->f1c;
    u8 *dst = D_800c76b0.f1827c->f2c + cmd[1] * 0x28 + (cmd[2] * 3 + 4);

    dst[0] = cmd[3];
    dst[1] = cmd[4];
    dst[2] = cmd[5];
    arg0->f1c = cmd + 6;
    return 1;
}
