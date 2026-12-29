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
    s16 f4;
} Cmd6e79c;

typedef struct {
    u8 pad[0x1C];
    Cmd6e79c *f1C;
} Arg6e79c;

extern void func_8006e838(s32, u16 *, s32);
extern u16 D_800e8c78[];

s32 func_8006e79c(Arg6e79c *arg0) {
    Cmd6e79c *cmd = arg0->f1C;
    s32 a = cmd->f2;
    s32 b = cmd->f3;
    s32 c = cmd->f4;
    arg0->f1C = cmd + 1;
    func_8006e838(a, &D_800e8c78[b], c);
    return 1;
}
