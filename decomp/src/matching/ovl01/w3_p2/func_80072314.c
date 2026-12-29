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
    u8 pad[0x18268];
    u32 f18268;
} S_800c76b0;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
} Cmd72314;

typedef struct {
    u8 pad[0x1C];
    Cmd72314 *f1C;
} Arg72314;

extern S_800c76b0 D_800c76b0;

s32 func_80072314(Arg72314 *arg0) {
    Cmd72314 *cmd = arg0->f1C;
    u32 a2 = cmd->f1;
    u32 mask = cmd->f2;
    arg0->f1C = cmd + 1;
    if (D_800c76b0.f18268 & mask) {
        return a2;
    }
    return a2 ^ 1;
}
