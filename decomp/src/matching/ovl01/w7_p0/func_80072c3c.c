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
    u8 pad0[0x2C];
    u8 *f2C;
} Sub_72c3c;
typedef struct {
    u8 pad0[0x1827C];
    Sub_72c3c *f1827C;
    u8 pad1[0x937C];
    s16 f215FC;
} S_800c76b0;
typedef struct {
    u8 pad0[0x1C];
    u8 *f1C;
} Obj_72c3c;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
} Cmd_72c3c;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
} Entry6;
typedef struct {
    u8 pad0[0x10];
    Entry6 e[4];
} Room28;
extern S_800c76b0 D_800c76b0;
s32 func_80072c3c(Obj_72c3c *arg0) {
    Cmd_72c3c *cmd = (Cmd_72c3c *)arg0->f1C;
    Room28 *r = (Room28 *)D_800c76b0.f1827C->f2C;
    Entry6 *dst = &r[D_800c76b0.f215FC].e[cmd->f2];
    switch (cmd->f3) {
    case 11:
        dst->f0 = cmd->f4;
        break;
    case 12:
        dst->f2 = cmd->f4;
        break;
    case 13:
        dst->f4 = cmd->f4;
        break;
    }
    arg0->f1C = (u8 *)cmd + 6;
    return 1;
}
