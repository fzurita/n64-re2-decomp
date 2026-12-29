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
    u8 pad[0x19A60];
    u32 f19A60;
} S_800c76b0;

typedef struct {
    u8 pad[0x1C];
    u8 *f1C;
} Arg0;

extern s32 func_8004ac04(s32, s32, s32, u32);
extern S_800c76b0 D_800c76b0;

s32 func_8006ee24(Arg0 *arg0) {
    u8 *p = arg0->f1C;
    s32 a2 = p[2];
    s32 a1 = p[3] | 0x300;
    u32 s0 = *(u16 *)(p + 4) << 16;

    arg0->f1C = p + 6;
    func_8004ac04(0, a1, a2, s0);
    D_800c76b0.f19A60 |= s0;
    return 1;
}
