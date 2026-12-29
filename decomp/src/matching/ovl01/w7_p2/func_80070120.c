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
    u16 f00;
    u16 f02;
    s16 f04;
} S70120Cmd;

typedef struct {
    u8 pad0[0x1C];
    S70120Cmd *f1c;
    u8 pad1[0x154 - 0x20];
    s32 f154;
} S70120Obj;

extern s32 func_800701d8(s32, u32);

s32 func_80070120(S70120Obj *arg0) {
    S70120Cmd *cmd = arg0->f1c;
    u32 op = cmd->f02;
    s32 val = cmd->f04;
    s32 lhs;

    arg0->f1c = cmd + 1;
    lhs = func_800701d8(arg0->f154, op >> 8);
    switch (op & 0xFF) {
    case 0:
        return lhs == val;
    case 1:
        return lhs > val;
    case 2:
        return lhs >= val;
    case 3:
        return lhs < val;
    case 4:
        return lhs <= val;
    case 5:
        return lhs != val;
    case 6:
        return (lhs & val) != 0;
    }
}
