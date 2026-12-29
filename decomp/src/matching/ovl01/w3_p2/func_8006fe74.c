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
    u16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
} Cmd6fe74;

typedef struct {
    u8 pad[0x64];
    s16 f64;
    s16 f66;
    s16 f68;
} Dst6fe74;

typedef struct {
    u8 pad0[0x1C];
    Cmd6fe74 *f1C;
    u8 pad20[0x134];
    Dst6fe74 *f154;
} Arg6fe74;

s32 func_8006fe74(Arg6fe74 *arg0) {
    Cmd6fe74 *cmd = arg0->f1C;
    Dst6fe74 *dst = arg0->f154;
    s32 x = cmd->f2;
    s32 y = cmd->f4;
    s32 z = cmd->f6;
    dst->f64 = x;
    dst->f66 = y;
    dst->f68 = z;
    arg0->f1C = cmd + 1;
    return 1;
}
