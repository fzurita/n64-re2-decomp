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
    u16 x;
    u16 y;
    u16 z;
} S7148cVec;

typedef struct {
    u16 f00;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    u16 f0a;
    u16 f0c;
    u16 f0e;
    u16 f10;
    u16 f12;
    s16 f14;
} S7148cCmd;

typedef struct {
    u8 pad[0x1C];
    S7148cCmd *f1c;
} S7148cObj;

extern void func_80037c50(u32, s32, s32, S7148cVec *, S7148cVec *);
extern s32 func_800717a0(s32, s32);

s32 func_8007148c(S7148cObj *arg0) {
    S7148cCmd *cmd = arg0->f1c;
    u32 f02 = cmd->f02;
    s32 f04 = cmd->f04;
    s32 res;
    u32 id;
    S7148cVec v1;
    S7148cVec v2;

    f04 <<= 16;
    res = func_800717a0(f04 >> 24, (f04 << 8) >> 24);
    id = ((f02 >> 8) << 24) | ((f02 & 0xFF) << 16) | cmd->f06;
    v1.x = cmd->f08;
    v1.y = cmd->f0a;
    v1.z = cmd->f0c;
    v2.x = cmd->f0e;
    v2.y = cmd->f10;
    v2.z = cmd->f12;
    func_80037c50(id, cmd->f14, res, &v1, &v2);
    arg0->f1c = cmd + 1;
    return 1;
}
