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
    u8 pad[0x1C];
    u8 *f1C;
} Arg0;

extern u16 D_800e8c78[];

s32 func_8006e760(Arg0 *arg0) {
    u8 *p = arg0->f1C;
    s32 dst = p[1];
    s32 src = p[2];

    arg0->f1C = p + 3;
    D_800e8c78[dst] = D_800e8c78[src];
    return 1;
}
