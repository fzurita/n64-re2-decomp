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

extern s32 func_8006e1bc(void *, void *, u8);
typedef struct {
    u8 pad0[2]; s8 idx; u8 pad3;
    u8 f4[4]; s8 f8[4]; u8 fC[4][4];
    u8 *f1C; u8 *f20[4][4]; u8 *f60[4][4]; u16 fA0[4][4];
} Script_6dfe4;
typedef struct { u8 f0; u8 f1; s16 f2; } Cmd_6dfe4;
s32 func_8006dfe4(Script_6dfe4 *arg0) {
    s32 idx = arg0->idx;
    Cmd_6dfe4 *cmd = (Cmd_6dfe4 *)arg0->f1C;
    s8 sp;
    s32 off;
    u8 *next;
    arg0->f8[idx]++;
    sp = arg0->f8[idx];
    off = cmd->f2;
    arg0->f20[idx][sp] = (u8 *)cmd;
    next = (u8 *)cmd + 4;
    arg0->f1C = next;
    arg0->f60[idx][sp] = next + off;
    arg0->fC[idx][sp] = arg0->f4[idx];
    if (func_8006e1bc(arg0, next, next[-3]) != 0) {
        return 1;
    }
    arg0->f1C = arg0->f60[idx][sp];
    arg0->f8[idx]--;
    return 1;
}
