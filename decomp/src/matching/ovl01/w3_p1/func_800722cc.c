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
    u16 f2;
} S722ccCmd;

typedef struct {
    u8 pad[0x1C];
    S722ccCmd *f1c;
} S722ccArg;

typedef struct {
    u8 pad[0x18264];
    s32 f18264;
} S722cc;

extern S722cc D_800c76b0;

s32 func_800722cc(S722ccArg *arg0) {
    S722ccCmd *cmd = arg0->f1c;
    s32 a2 = cmd->f1;
    s32 mask = cmd->f2;

    arg0->f1c = cmd + 1;
    if (D_800c76b0.f18264 & mask) {
        return a2;
    }
    return a2 ^ 1;
}
