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
    u8 pad0[0x18284];
    u32 f18284;
} S_800c76b0;

typedef struct {
    u8 pad[0x1C];
    u8 *f1C;
} Arg72a24;

extern void func_80004cfc(u16, u32, s32, void *);
extern s32 func_8008c8a8(u32, u8, u32);
extern s32 D_800b99cc;
extern S_800c76b0 D_800c76b0;
extern u16 D_8012bec0[];

s32 func_80072a24(Arg72a24 *arg0) {
    u32 a1 = (D_800c76b0.f18284 + 7) & ~7;
    u32 idx = arg0->f1C[1];

    D_800c76b0.f18284 = a1;
    func_80004cfc(D_8012bec0[idx], a1, 0, &D_800b99cc);
    func_8008c8a8(idx, arg0->f1C[2], D_800c76b0.f18284);
    arg0->f1C += 3;
    return 1;
}
