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
    u8 pad[8];
    u16 f8;
    u8 padA[6];
} Elem712e8;

typedef struct {
    u8 pad[0x20];
    Elem712e8 *f20;
} Sub1827C;

typedef struct {
    u8 pad[0x1827C];
    Sub1827C *f1827C;
} S_800c76b0;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
} Cmd712e8;

typedef struct {
    u8 pad[0x1C];
    Cmd712e8 *f1C;
} Arg712e8;

extern S_800c76b0 D_800c76b0;

s32 func_800712e8(Arg712e8 *arg0) {
    Cmd712e8 *cmd = arg0->f1C;
    u32 idx = cmd->f1 + 1;
    Elem712e8 *elem = &D_800c76b0.f1827C->f20[idx];
    elem->f8 = (elem->f8 & 0x7F) | (cmd->f2 & 0xFF80);
    arg0->f1C = cmd + 1;
    return 1;
}
