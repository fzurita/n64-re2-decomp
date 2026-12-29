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
    u8 pad[0x19A5C];
    u32 f19A5C;
    u32 f19A60;
} S_800c76b0;

typedef struct {
    u8 pad0[0x10];
    s8 f10;
    u8 pad1[0x3579];
    u8 f358A;
} S_8012bf98;

typedef struct {
    u8 f0;
    u8 pad[0x43];
    u32 f44;
} S_80131780;

typedef struct {
    u8 pad[0x1C];
    u8 *f1C;
} Arg73448;

extern S_800c76b0 D_800c76b0;
extern S_8012bf98 D_8012bf98;
extern S_80131780 D_80131780;

s32 func_80073448(Arg73448 *arg0) {
    D_8012bf98.f10 = 4;
    D_80131780.f0 = 1;
    D_80131780.f44 = D_800c76b0.f19A60;
    D_800c76b0.f19A5C |= 0x8000;
    D_8012bf98.f358A = arg0->f1C[1];
    arg0->f1C += 2;
    return 1;
}
