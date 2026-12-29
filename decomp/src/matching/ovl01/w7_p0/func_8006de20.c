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
    u8 pad0[2]; s8 idx; u8 pad3;
    u8 f4[4]; s8 f8[4]; u8 fC[4][4];
    u8 *f1C; u8 *f20[4][4]; u8 *f60[4][4]; u16 fA0[4][4];
} Script_6de20;
typedef struct { u8 f0, f1; s16 f2; s16 f4; } Cmd_6de20;
s32 func_8006de20(Script_6de20 *arg0) {
    Cmd_6de20 *cmd = (Cmd_6de20 *)arg0->f1C;
    s32 idx = arg0->idx;
    s32 off;
    if (cmd->f4 != 0) {
        s8 sp;
        u16 cnt;
        arg0->f8[idx]++;
        sp = arg0->f8[idx];
        off = cmd->f2;
        cnt = cmd->f4;
        cmd++;
        arg0->fA0[idx][sp] = cnt;
        arg0->f1C = (u8 *)cmd;
        arg0->f60[idx][sp] = (u8 *)cmd + off;
        arg0->f20[idx][sp] = (u8 *)cmd;
        arg0->fC[idx][sp] = arg0->f4[idx];
    } else {
        off = cmd->f2;
        arg0->f1C = (u8 *)cmd + off + 6;
    }
    return 1;
}