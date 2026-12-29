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
} Cmd;

typedef struct {
    u8 pad0[2];
    s8 f2;
    u8 pad1[1];
    u8 f4[4];
    u8 f8[4];
    u8 pad2[0x10];
    Cmd *f1C;
    u8 pad3[0xA0];
    s32 fC0[4][8];
    s32 *f140;
} Arg0;

s32 func_8006e388(Arg0 *arg0) {
    s32 idx = arg0->f2;
    Cmd *cmd = arg0->f1C;
    u32 val = cmd->f1;
    u32 v2 = cmd->f2;
    s32 v4 = cmd->f4;

    arg0->f4[idx] = val;
    arg0->f140 = &arg0->fC0[idx][val + 1];
    arg0->f8[idx] = v2;
    arg0->f1C = (Cmd *)((u8 *)cmd + v4);
    return 1;
}
