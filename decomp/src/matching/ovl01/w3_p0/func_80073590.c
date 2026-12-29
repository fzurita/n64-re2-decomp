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
    u8 pad[0x19D34];
    s16 f19D34;
    s8 f19D36;
} S_800c76b0;

typedef struct {
    u8 pad[0x1C];
    u8 *f1C;
} Arg0;

extern S_800c76b0 D_800c76b0;
extern s32 D_800e1134;

s32 func_80073590(Arg0 *arg0) {
    D_800e1134 = 0x01000000;
    arg0->f1C += 1;
    D_800c76b0.f19D34 = 0;
    D_800c76b0.f19D36 = 0;
    return 1;
}
