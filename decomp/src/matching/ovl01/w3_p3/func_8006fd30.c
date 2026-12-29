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
    u8 unk0;
    u8 unk1;
    u16 unk2;
} Cmd;

typedef struct {
    u8 pad0[0x1C];
    Cmd *unk1C;
    u8 pad20[0x138];
    u16 unk158[256];
} S_arg0;

s32 func_8006fd30(S_arg0 *arg0) {
    Cmd *p = arg0->unk1C;
    u32 idx = p->unk1;
    u16 val = p->unk2;
    arg0->unk1C = p + 1;
    *(u16 *)((u32)(idx * 2) + (u32)arg0 + 0x158) = val;
    return 1;
}
