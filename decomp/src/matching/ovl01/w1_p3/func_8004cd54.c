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
    volatile u16 f0;
    u8 pad[0x1B6];
    s32 f1b8;
    u8 pad2[0xC];
} S_4cd54;
extern S_4cd54 D_8010b328[];
S_4cd54 *func_8004cd54(s32 arg0, s32 arg1) {
    D_8010b328[arg0].f1b8 = arg1;
    D_8010b328[arg0].f0 = 2;
    return &D_8010b328[arg0];
}
