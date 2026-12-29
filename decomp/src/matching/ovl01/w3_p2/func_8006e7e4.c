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
} Cmd6e7e4;

typedef struct {
    u8 pad[0x1C];
    Cmd6e7e4 *f1C;
} Arg6e7e4;

extern void func_8006e838(s32, s16 *, s32);
extern s16 D_800e8c78[];

s32 func_8006e7e4(Arg6e7e4 *arg0) {
    Cmd6e7e4 *cmd = arg0->f1C;
    s32 val = D_800e8c78[cmd->f3];
    s32 a = cmd->f1;
    s16 *p = &D_800e8c78[cmd->f2];
    arg0->f1C = cmd + 1;
    func_8006e838(a, p, val);
    return 1;
}
